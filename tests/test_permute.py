import subprocess
import sys
from base64 import b64decode
from pathlib import Path
from types import SimpleNamespace

import pytest

from tools import permute
from tools.functions import R_MIPS_26, R_MIPS_GPREL16, R_MIPS_HI16, R_MIPS_LO16
from tools.permute import (
    PLACEHOLDER,
    loader_function,
    normalize_objdump,
    only_target,
    protect_inline_asm,
    target_asm,
)

SOURCE = """int a(void) { return 1; }

#ifdef NONMATCHING
/* close */
static int f(int x)
{
    return x;
}
#endif

#ifdef NONMATCHING
static void g(void)
{
    __asm__("nop");
}
#else
extern void g(void);
#endif
"""


def test_only_target_switches_on_the_target_and_drops_other_attempts():
    out = only_target(SOURCE, "f")
    assert "static int f(int x)" in out
    assert "__asm__" not in out
    assert "extern void g(void);" in out
    assert "NONMATCHING" not in out


def test_only_target_accepts_comments_on_directive_lines():
    source = (
        "#ifdef NONMATCHING /* 5 diffs: ordering */\n"
        "int h(void) { return 2; }\n"
        "#else /* parked */\n"
        "extern int h(void);\n"
        "#endif /* NONMATCHING */\n"
    )
    out = only_target(source, "h")
    assert out == "int h(void) { return 2; }\n"


def test_only_target_accepts_endif_at_end_of_file():
    # #5293: no newline after the last #endif.
    source = "#ifdef NONMATCHING\nint h(void) { return 2; }\n#endif"
    assert only_target(source, "h") == "int h(void) { return 2; }\n"


def test_only_target_drops_a_directive_comment_spanning_lines():
    # #4823: the comment's later lines must not be left behind as code.
    source = (
        "#ifdef NONMATCHING /* 2 diffs, same word count.\n"
        "   so it is addressed as $sp like the Original */\n"
        "int h(void) { return 2; }\n"
        "#else /* parked,\n"
        "   see above */\n"
        "extern int h(void);\n"
        "#endif\n"
        "int k(void) { return 3; }\n"
    )
    assert only_target(source, "h") == "int h(void) { return 2; }\nint k(void) { return 3; }\n"
    assert only_target(source, "k") == "extern int h(void);\nint k(void) { return 3; }\n"


def test_only_target_keeps_other_code():
    assert only_target(SOURCE, "g").startswith("int a(void) { return 1; }")


def test_target_asm_zeroes_relocated_fields():
    asm = target_asm("f", [0x3C020123, 0x03E00008], {0: 5})
    assert f".reloc ., R_MIPS_HI16, {PLACEHOLDER}\n.word 0x3C020000" in asm
    assert ".word 0x03E00008" in asm


def test_normalize_objdump_hides_symbol_names_and_addends():
    text = (
        " 780:\t3c110000 \tlui\ts1,0x0\n"
        "\t\t\t780: R_MIPS_HI16\tgcGlobalVar\n"
        " 790:\t262402b0 \taddiu\ta0,s1,688\n"
        "\t\t\t790: R_MIPS_LO16\t.data\n"
        " 794:\t10400025 \tbeqz\tv0,82c <f+0xb4>\n"
    )
    out = normalize_objdump(text).splitlines()
    assert out[1].endswith(PLACEHOLDER) and out[3].endswith(PLACEHOLDER)
    assert out[2].endswith("addiu\ta0,s1,0")
    assert out[4] == " 794:\t10400025 \tbeqz\tv0,82c"


def dump_text(start: int, target: int) -> str:
    """A synthetic objdump of f at `start`, with one branch to `target` (relative)."""
    return (
        f"{start:08x} <f>:\n"
        f" {start:x}:\t10400003 \tbeqz\tv0,{start + target:x} <f+0x{target:x}>\n"
        f" {start + 4:x}:\t00000000 \tnop\n"
        f" {start + 8:x}:\t03e00008 \tjr\tra\n"
        f" {start + 12:x}:\t24020001 \tli\tv0,1\n"
    )


def test_normalize_objdump_writes_branch_targets_relative_to_the_function():
    def branch(start: int, target: int) -> str:
        return normalize_objdump(dump_text(start, target)).splitlines()[1].split("\t", 1)[1]

    assert branch(0x40, 0xC) == branch(0, 0xC) == "10400003 \tbeqz\tv0,c"
    assert branch(0, 0x8) != branch(0, 0xC)


def upstream_score(target: str, candidate: str) -> int:
    """The upstream permuter's score for two objdump texts, as `run` sets it up."""
    if not (permute.PERMUTER / "src" / "scorer.py").exists():
        pytest.skip("decomp-permuter not installed")
    sys.path.insert(0, str(permute.PERMUTER))
    import src.objdump as permuter_objdump  # type: ignore[import-not-found]
    import src.scorer as permuter_scorer  # type: ignore[import-not-found]

    def fake_objdump(o_file, arch, *, objdump_command=None, **kwargs):
        text = target if o_file == "target.o" else candidate
        lines = normalize_objdump(text).splitlines()
        return permuter_objdump.simplify_objdump(lines, arch, **kwargs)

    monkey = pytest.MonkeyPatch()
    monkey.setattr(permuter_scorer, "objdump", fake_objdump)
    monkey.setattr(permuter_scorer, "get_arch", lambda o: permuter_objdump.MIPS_SETTINGS)
    try:
        scorer = permuter_scorer.Scorer(
            "target.o",
            stack_differences=False,
            algorithm="levenshtein",
            debug_mode=False,
            ign_branch_targets=False,
            objdump_command=None,
        )
        return scorer.score("cand.o")[0]
    finally:
        monkey.undo()


def test_permuter_score_counts_a_wrong_branch_target():
    assert upstream_score(dump_text(0, 0xC), dump_text(0, 0xC)) == 0
    assert upstream_score(dump_text(0, 0xC), dump_text(0x40, 0xC)) == 0
    assert upstream_score(dump_text(0, 0xC), dump_text(0, 0x8)) > 0


def test_run_scores_branch_targets(monkeypatch):
    seen = {}
    fake_main = SimpleNamespace(
        multiprocess_worker=None, main=lambda: seen.setdefault("argv", list(sys.argv))
    )
    monkeypatch.setitem(sys.modules, "src.main", fake_main)
    monkeypatch.setattr(permute, "install_typedef_printer", lambda: None)
    monkeypatch.setattr(permute, "install_fast_paths", lambda: None)
    monkeypatch.setattr(permute.shutil, "which", lambda *a, **k: str(permute.GIT_BASH))
    monkeypatch.setattr(sys, "argv", sys.argv)
    permute.run(Path("dir"), ["-j4"])
    assert seen["argv"][1:] == ["dir", "--no-ignore-branch-targets", "-j4"]


def test_protect_inline_asm_preserves_multiline_strings_and_constraints():
    asm = '__asm__ __volatile__("load (\nstore )\n" : "=r"(out) : "r"(in) : "memory");'
    out = protect_inline_asm(f"void f(void) {{ {asm} return; }}")
    encoded = out.split("#pragma _permuter b64literal ")[1].splitlines()[0]
    assert b64decode(encoded).decode("utf-8") == asm
    assert "return; }" in out and "__asm__" not in out


def test_protect_inline_asm_ignores_comments_and_quoted_mentions():
    unchanged = '/* asm("(") */ const char *s = "__asm__("; // asm(")")\n'
    assert protect_inline_asm(unchanged) == unchanged
    asm = 'asm /* ) */ volatile ("nop" /* ( */) /* ) */ ;'
    out = protect_inline_asm(unchanged + asm + '\n__asm("nop");')
    assert out.startswith(unchanged)
    assert out.count("#pragma _permuter b64literal") == 2
    encoded = out.split("#pragma _permuter b64literal ")[1].splitlines()[0]
    assert b64decode(encoded).decode("utf-8") == asm


def test_protect_inline_asm_rejects_incomplete_statements():
    with pytest.raises(ValueError, match="unterminated"):
        protect_inline_asm('__asm__("nop"')
    with pytest.raises(ValueError, match="semicolon"):
        protect_inline_asm('__asm__("nop")')


def test_typedef_printer_keeps_mode_and_alignment_attributes(monkeypatch):
    class Generator:
        def _generate_type(self, node):
            return node

        def _generate_attrs(self, attributes):
            return " __attribute__((" + ", ".join(attributes) + "))" if attributes else ""

    monkeypatch.setitem(
        permute.sys.modules,
        "perm_pycparser.c_generator",
        SimpleNamespace(CGenerator=Generator),
    )
    permute.install_typedef_printer()
    generator = Generator()
    for attributes in (["mode(TI)"], ["aligned(16)"], []):
        node = SimpleNamespace(storage=["typedef"], type="int s128", gcc_attributes=attributes)
        assert generator.visit_Typedef(node) == (
            "typedef int s128" + generator._generate_attrs(attributes)
        )


@pytest.mark.parametrize("inherited", [False, True])
def test_permuter_workers_install_typedef_printer(monkeypatch, inherited):
    import sys
    from types import ModuleType

    events = []

    def original(*args):
        events.append(args)

    module = ModuleType("src.main")
    module.multiprocess_worker = permute.permuter_worker if inherited else original
    package = ModuleType("src")
    package.main = module
    monkeypatch.setitem(sys.modules, "src", package)
    monkeypatch.setitem(sys.modules, "src.main", module)
    monkeypatch.setattr(permute, "_original_permuter_worker", original if inherited else None)
    monkeypatch.setattr(permute, "install_typedef_printer", lambda: events.append("install"))
    monkeypatch.setattr(permute, "install_fast_paths", lambda: events.append("fast"))
    permute.permuter_worker("context", "tasks", "results")
    assert events == ["install", "fast", ("context", "tasks", "results")]


@pytest.mark.parametrize(
    "failure", [None, KeyboardInterrupt(), SystemExit(7), RuntimeError("search")]
)
@pytest.mark.parametrize("stubborn", [False, True])
def test_search_workers_reaps_only_new_children(monkeypatch, failure, stubborn):
    events = []

    class Child:
        def __init__(self, name):
            self.name = name
            self.alive = True

        def terminate(self):
            events.append((self.name, "terminate"))
            self.alive = stubborn

        def join(self, timeout):
            events.append((self.name, "join", timeout))

        def is_alive(self):
            return self.alive

        def kill(self):
            events.append((self.name, "kill"))
            self.alive = False

    existing, first, second = (Child(name) for name in ("existing", "first", "second"))
    snapshots = iter([[existing], [existing, first, second]])
    monkeypatch.setattr(permute.multiprocessing, "active_children", lambda: next(snapshots))

    def search():
        with permute.search_workers():
            if failure is not None:
                raise failure

    if failure is None:
        search()
    else:
        with pytest.raises(type(failure)) as raised:
            search()
        assert raised.value is failure

    assert events[:2] == [("first", "terminate"), ("second", "terminate")]
    assert existing.alive and not first.alive and not second.alive
    assert all(event[0] != "existing" for event in events)
    assert [event for event in events if event[1] == "join"] == [
        (name, "join", 2) for name in ("first", "second") for _ in range(2 if stubborn else 1)
    ]
    assert [event[0] for event in events if event[1] == "kill"] == (
        ["first", "second"] if stubborn else []
    )


def test_search_workers_leaves_completed_search_alone(monkeypatch):
    snapshots = iter([[], []])
    monkeypatch.setattr(permute.multiprocessing, "active_children", lambda: next(snapshots))
    with permute.search_workers():
        pass


LOADER_CSV = """address,size,name,class,library,evidence
0x00100000,0x10,f,game,loader,Original name
0x00100010,0x8,g,game,loader,Original name
"""
LOADER_ASM = """glabel f
    /* 0 00100000 1300023C */  lui        $v0, %hi(D_00130000)
    /* 4 00100004 0800E003 */  jr         $ra
    /* 8 00100008 0400428C */   lw        $v0, %lo(D_00130000)($v0)
    /* C 0010000C 00000000 */  nop
glabel g
    /* 10 00100010 0000000C */  jal        f
    /* 14 00100014 F0FF828F */   lw        $v0, %gp_rel(D_00139E04)($gp)
"""


def test_loader_function_reads_words_and_relocation_types():
    words, relocs = loader_function("f", LOADER_CSV, LOADER_ASM)
    assert words == [0x3C020013, 0x03E00008, 0x8C420004]  # padding dropped
    assert relocs == {0: R_MIPS_HI16, 2: R_MIPS_LO16}
    _, relocs = loader_function("g", LOADER_CSV, LOADER_ASM)
    assert relocs == {0: R_MIPS_26, 1: R_MIPS_GPREL16}


def test_loader_function_rejects_unknown_names():
    with pytest.raises(SystemExit):
        loader_function("h", LOADER_CSV, LOADER_ASM)


def test_protect_inline_asm_keeps_register_variable_declarations():
    decl = ' register int x __asm__("$2") = f(a, (b));'
    out = protect_inline_asm(f'void g(void) {{{decl} register int y asm("$3"); y = x; }}')
    encoded = [line.split()[-1] for line in out.splitlines() if "b64literal" in line]
    assert [b64decode(e).decode("utf-8") for e in encoded] == [decl, ' register int y asm("$3");']
    assert "asm" not in out.replace("#pragma _permuter b64literal", "")
    assert out.rstrip().endswith("y = x; }")
    # The hidden variables' types stay known to the randomizer.
    assert out.startswith("\nextern int x;\n\nextern int y;\nvoid g(void)") or out.startswith(
        "\nextern int y;\n\nextern int x;\nvoid g(void)"
    )


def test_protect_inline_asm_declares_register_variables_before_their_function():
    src = 'typedef int T;\nint h(void) { return 0; }\nvoid g(void) { register T *p __asm__("$4"); }'
    out = protect_inline_asm(src)
    assert out.index("extern T *p;") > out.index("return 0; }")
    assert out.index("extern T *p;") < out.index("void g")
    # Multiple declarators are left without a type declaration.
    assert "extern" not in protect_inline_asm('void g(void) { register int a, b __asm__("$4"); }')


def test_protect_inline_asm_keeps_register_function_pointer_declarations():
    """#4996: a function-pointer declarator ends in `)`, not in the name."""
    decl = 'register void (*c)(void) __asm__("$22") = cb;'
    out = protect_inline_asm(f"void g(void (*cb)(void)) {{ {decl} c(); }}")
    encoded = [line.split()[-1] for line in out.splitlines() if "b64literal" in line]
    assert [b64decode(e).decode("utf-8") for e in encoded] == [" " + decl]
    assert out.startswith("\nextern void (*c)(void);\n")
    assert out.rstrip().endswith("c(); }")


def test_protect_inline_asm_keeps_asm_statements_after_parentheses():
    out = protect_inline_asm('void g(int x) { if (x) asm("nop"); }')
    encoded = [line.split()[-1] for line in out.splitlines() if "b64literal" in line]
    assert [b64decode(e).decode("utf-8") for e in encoded] == ['asm("nop");']
    assert "extern" not in out


ROOT = Path(__file__).resolve().parent.parent


@pytest.mark.parametrize("module", ["tools.try_compilers", "tools.ee_cc", "tools.permute"])
def test_permuter_hot_path_does_not_import_elftools(module):
    """The permuter starts the compiler and objdump scripts once per candidate, so
    importing them must stay cheap: elftools alone costs seconds on a cold disk."""
    code = f"import sys, {module}; sys.exit('elftools' in sys.modules)"
    assert subprocess.run([sys.executable, "-c", code], cwd=ROOT, check=False).returncode == 0


class _StopSetup(Exception):
    pass


def test_setup_sizes_the_target_with_per_file_flags(monkeypatch, tmp_path):
    (tmp_path / "config").mkdir()
    (tmp_path / "config/ee_cflags.json").write_text(
        '{"src/xff/KERNEL/snd.c": ["--asm-fill-delay-slots"]}', encoding="utf-8"
    )
    c_file = tmp_path / "src/xff/KERNEL/snd.c"
    c_file.parent.mkdir(parents=True)
    c_file.write_text(SOURCE, encoding="utf-8")
    sizes = []
    monkeypatch.setattr(permute, "ROOT", tmp_path)
    monkeypatch.setattr(
        permute, "compiled_size", lambda base, name, flags=None: sizes.append(flags) or 8
    )

    def stop(module, name, size):
        assert size == 8
        raise _StopSetup

    monkeypatch.setattr(permute, "original_function", stop)
    with pytest.raises(_StopSetup):
        permute.setup(c_file, "f", "KERNEL", tmp_path / "out")
    assert sizes == [["--flag=--asm-fill-delay-slots"]]


def test_compiled_size_passes_flags_to_ee_cc(monkeypatch, tmp_path):
    calls = []

    def run(args, check):
        calls.append(args)
        raise _StopSetup

    monkeypatch.setattr(permute.subprocess, "run", run)
    with pytest.raises(_StopSetup):
        permute.compiled_size(tmp_path / "base.c", "f", ["--flag=--asm-fill-delay-slots"])
    assert calls[0][-1] == "--flag=--asm-fill-delay-slots"
    assert calls[0][-2] == str(tmp_path / "base.o")


def test_protect_inline_asm_keeps_register_variables_inside_perm_macros():
    src = (
        'int f(int a) {\n    PERM_GENERAL(register int x asm("$16") = a;, int x = a;)\n'
        '    PERM_GENERAL(asm("");, (void)0;)\n    return x;\n}\n'
    )
    out = protect_inline_asm(src)
    encoded = [line.split()[-1] for line in out.splitlines() if "b64literal" in line]
    assert [b64decode(e).decode("utf-8") for e in encoded] == [
        'register int x asm("$16") = a;',
        'asm("");',
    ]
    assert "PERM_GENERAL(\n#pragma" in out
    assert ", int x = a;)" in out
    assert out.startswith("\nextern int x;\n")


def test_settings_scores_only_the_target_and_drops_semantic_passes():
    import tomllib

    settings = tomllib.loads(permute.settings_toml("func_00012340", "python"))
    assert settings["func_name"] == "func_00012340"
    assert settings["objdump_command"].endswith(" objdump --function func_00012340")
    assert settings["weight_overrides"] == {p: 0 for p in permute.SEMANTIC_PASSES}


@pytest.mark.parametrize(("function", "expected"), [("f", "--disassemble=f"), (None, "-d")])
def test_objdump_disassembles_only_the_target(monkeypatch, capsys, function, expected):
    calls = []

    def run(args, **kwargs):
        calls.append(args)
        return SimpleNamespace(stdout="")

    monkeypatch.setattr(permute.subprocess, "run", run)
    assert permute.main(["objdump", *(["--function", function] if function else []), "a.o"]) == 0
    assert expected in calls[0]
    assert calls[0][-1] == "a.o"


def test_compile_sh_arguments_reads_setup_scripts_only():
    ours = '#!/bin/bash\nexec "/c/py.exe" "/d/r/tools/ee_cc.py" "$1" "$3" --loader --flag=-x\n'
    assert permute.compile_sh_arguments(ours) == ["--loader", "--flag=-x"]
    assert permute.compile_sh_arguments(ours.replace(" --loader --flag=-x", "")) == []
    assert permute.compile_sh_arguments('#!/bin/bash\nexec gcc "$1" -o "$3"\n') is None
    assert permute.compile_sh_arguments("#!/bin/bash\necho hi\n") is None


@pytest.mark.parametrize(
    ("command", "expected"),
    [
        (["py", "/r/tools/permute.py", "objdump", "--function", "f"], (True, "f")),
        (["py", "/r/tools/permute.py", "objdump"], (True, None)),
        (["mips-linux-gnu-objdump", "-drz"], (False, None)),
        (["py", "/r/other.py", "objdump", "--function", "f"], (False, None)),
        (None, (False, None)),
    ],
)
def test_objdump_function_recognizes_this_scripts_objdump(command, expected):
    assert permute.objdump_function(command) == expected


def test_wsl_exec_server_answers_one_json_line_per_request():
    from tools import wsl_exec_server

    requests = [
        ["python", "-c", "import sys; print('out'); print('err', file=sys.stderr); sys.exit(3)"],
        "not a list",
        [],
    ]
    requests[0][0] = sys.executable
    text = "\n".join(__import__("json").dumps(r) for r in requests) + "\n\n"
    result = subprocess.run(
        [sys.executable, wsl_exec_server.__file__],
        input=text, capture_output=True, text=True, check=True,
    )  # fmt: skip
    answers = [__import__("json").loads(line) for line in result.stdout.splitlines()]
    assert answers[0] == {"returncode": 3, "stdout": "out\n", "stderr": "err\n"}
    assert [a["returncode"] for a in answers[1:]] == [-1, -1]


def test_wsl_exec_server_reports_missing_programs():
    from tools import wsl_exec_server

    answer = wsl_exec_server.handle('["/no/such/program"]')
    assert answer["returncode"] == -1 and answer["stderr"]


def test_wsl_server_falls_back_to_fresh_wsl_when_the_server_dies(monkeypatch):
    from tools import ee_cc

    class Dead:
        def __init__(self, *args, **kwargs):
            self.stdin = SimpleNamespace(write=self._fail, flush=lambda: None, close=lambda: None)
            self.stdout = None

        def _fail(self, text):
            raise BrokenPipeError

        def poll(self):
            return None

        def wait(self, timeout=None):
            return 0

    started = []
    monkeypatch.setattr(permute.subprocess, "Popen", lambda *a, **k: started.append(a) or Dead())
    fresh = []
    monkeypatch.setattr(
        ee_cc, "run_wsl", lambda argv: fresh.append(argv) or subprocess.CompletedProcess(argv, 0)
    )
    server = permute.WslServer()
    assert server(["true"]).returncode == 0
    assert server(["true"]).returncode == 0
    assert len(started) == 1 and fresh == [["true"], ["true"]]


def test_wsl_server_relays_answers(monkeypatch):
    import io as _io

    class Live:
        def __init__(self, *args, **kwargs):
            self.stdin = _io.StringIO()
            self.stdout = _io.StringIO('{"returncode": 1, "stdout": "o", "stderr": "e"}\n')

        def poll(self):
            return None

    monkeypatch.setattr(permute.subprocess, "Popen", lambda *a, **k: Live())
    result = permute.WslServer()(["cc1", "x.c"])
    assert (result.args, result.returncode, result.stdout, result.stderr) == (
        ["cc1", "x.c"], 1, "o", "e",
    )  # fmt: skip
