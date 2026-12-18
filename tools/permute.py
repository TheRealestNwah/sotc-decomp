"""Run decomp-permuter on a function that doesn't match yet.

    python tools/permute.py setup src/xff/GAMECORE/sword.c func_000C29B0
    python tools/permute.py run build/permuter/func_000C29B0 -j8
    python tools/permute.py setup draft.c _putString --module LOADER

decomp-permuter (github.com/simonlindholm/decomp-permuter) randomly rewrites a
C function in ways that keep its meaning, compiles each version and keeps the
ones whose code is closer to the original. It's the standard tool for the
register allocation and scheduling differences that are hard to fix by hand.
It lives outside the repo, at $SOTC_PERMUTER (default
D:/Modding/decomp-tools/decomp-permuter).

`setup` writes build/permuter/<function>/:
- base.c: the C file with only this function's parked (NONMATCHING) attempt
  switched on;
- target.o: the original function's words (from the Game module, or with
  `--module LOADER` from asm/cod/000000.s and config/loader_functions.csv).
  Relocated fields are zeroed and every relocation points at one placeholder
  symbol: the original and the C name statics differently, which says
  nothing about the code;
- compile.sh: compiles with tools/ee_cc.py (ee-gcc 2.96 -O2 -G0 + ee-as;
  -O2 -G8 for the Loader);
- settings.toml: the function name and this script as objdump.

`run` starts the permuter with what it expects on Windows: Git's bash,
ee-gcc 2.96's cpp0 (under WSL) for preprocessing, and the PS2DEV objdump (via `objdump`
below, which applies the same placeholder normalization to candidates).
Better candidates land in build/permuter/<function>/output-*/.
"""

from __future__ import annotations

import argparse
import csv
import io
import multiprocessing
import os
import re
import shutil
import subprocess
import sys
from base64 import b64encode
from collections.abc import Iterator
from contextlib import contextmanager
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from tools.try_compilers import (  # noqa: E402
    DEFAULT_COMPILERS,
    I386_LIBS,
    STAGE_INCLUDE,
    include_dir_for,
    wsl_path,
)

ROOT = Path(__file__).resolve().parent.parent
PERMUTER = Path(os.environ.get("SOTC_PERMUTER", "D:/Modding/decomp-tools/decomp-permuter"))
CROSS = os.environ.get("SOTC_CROSS", "mips64r5900el-ps2-elf-")
GIT_BASH = Path(os.environ.get("SOTC_BASH", "C:/Program Files/Git/bin/bash.exe"))
PLACEHOLDER = "reloc_target"
NUMBER_RE = re.compile(r"(?<![\w$.])-?(?:0x[0-9a-fA-F]+|\d+)(?![\w])")


def original_function(
    module: str, name: str, size: int | None = None
) -> tuple[list[int], dict[int, int]]:
    """The original function's words, without alignment padding, and its
    relocation types (word index -> type). Statics named after their asm label
    start at the label's address and are `size` bytes long."""
    from tools.functions import function, open_module

    try:
        fn = function(open_module(module, ROOT / "iso"), name, size)
    except KeyError as e:
        raise SystemExit(f"{module}: {e.args[0]}") from None
    words = list(fn.words)
    while words and words[-1] == 0:  # alignment padding
        words.pop()
    return words, {i: r.type for i, r in fn.relocs.items() if i < len(words)}


def loader_function(name: str, functions_csv: str, asm: str) -> tuple[list[int], dict[int, int]]:
    """The same for a Loader function, from config/loader_functions.csv and
    the Loader's asm (one `/* offset address word */` line per instruction)."""
    from tools import loader_splice

    row = next((r for r in csv.DictReader(io.StringIO(functions_csv)) if r["name"] == name), None)
    if row is None:
        raise SystemExit(f"LOADER: no function {name} in config/loader_functions.csv")
    start, size = int(row["address"], 16), int(row["size"], 16)
    lines = loader_splice.original_lines(asm)
    words, relocs = [], {}
    for i in range(size // 4):
        if start + 4 * i not in lines:
            raise SystemExit(f"LOADER: no instruction at 0x{start + 4 * i:08X}")
        word, text = lines[start + 4 * i]
        words.append(word)
        target = loader_splice.original_target(text)
        if target is not None:
            relocs[i] = target[0]
    while words and words[-1] == 0:  # alignment padding
        words.pop()
    return words, {i: t for i, t in relocs.items() if i < len(words)}


# Parks often carry a comment on a directive line, such as the diff count
# after `#ifdef NONMATCHING`. A /* comment there can run on over the next lines
# (#4823), so the rest of a directive line takes whole comments with it.
_DIRECTIVE_REST = r"(?:/\*.*?\*/|[^\n])*(?:\n|\Z)"  # \Z: #endif may end the file
NONMATCHING_RE = re.compile(
    rf"^#ifdef NONMATCHING\b{_DIRECTIVE_REST}(.*?)"
    rf"^#(?:else\b{_DIRECTIVE_REST}(.*?)^#)?endif\b{_DIRECTIVE_REST}",
    re.M | re.S,
)


def only_target(source: str, name: str) -> str:
    """The C file with only `name`'s parked (NONMATCHING) attempt switched on.
    The other attempts aren't needed and might not parse: pycparser, which
    the permuter uses, rejects inline asm."""
    definition = re.compile(rf"^\w[^\n;]*\b{re.escape(name)}\(", re.M)

    def choose(m: re.Match) -> str:
        if definition.search(m.group(1)):
            return m.group(1)
        return m.group(2) or ""

    return NONMATCHING_RE.sub(choose, source)


def compiled_size(source: Path, name: str, flags: list[str] | None = None) -> int | None:
    """Size of `name` as the C file compiles now. `flags` are extra tools/ee_cc.py
    arguments, so the size comes from the same compile the permuter will run."""
    from elftools.elf.elffile import ELFFile

    obj = source.with_suffix(".o")
    subprocess.run([sys.executable, str(ROOT / "tools/ee_cc.py"), str(source), str(obj),
                    *(flags or [])], check=True)  # fmt: skip
    with obj.open("rb") as f:
        elf = ELFFile(io.BytesIO(f.read()))
    symbols = elf.get_section_by_name(".symtab").iter_symbols()
    sym = next((s for s in symbols if s.name == name), None)
    return sym["st_size"] if sym is not None else None


def target_asm(name: str, words: list[int], relocs: dict[int, int]) -> str:
    from tools.functions import FIELD_MASKS, RELOC_NAMES

    lines = [".set noreorder", ".set noat", ".text", f".globl {name}", f".ent {name}", f"{name}:"]
    for i, word in enumerate(words):
        if i in relocs:
            word &= ~FIELD_MASKS[relocs[i]] & 0xFFFFFFFF
            lines.append(f".reloc ., {RELOC_NAMES[relocs[i]]}, {PLACEHOLDER}")
        lines.append(f".word 0x{word:08X}")
    lines += [f".end {name}", ""]
    return "\n".join(lines)


# Randomization passes that change what the function does rather than how it
# is written. Their "improvements" have to be thrown away by hand (a made-up
# prototype, a variable replaced by an unrelated one, a deleted statement), so
# they only waste candidates. A directory can re-enable one in its own
# settings.toml.
SEMANTIC_PASSES = (
    "perm_remove_var",  # replaces a variable with another of similar type
    "perm_randomize_function_type",  # changes parameter and return types
    "perm_randomize_external_type",  # changes the types of globals
    "perm_remove_ast",  # deletes statements and casts
)


def settings_toml(name: str, python: str) -> str:
    lines = [
        f'func_name = "{name}"',
        'compiler_type = "gcc"',
        f'objdump_command = "{python} {bash_path(Path(__file__))} objdump --function {name}"',
        "",
        "[weight_overrides]",
        *(f"{p} = 0" for p in SEMANTIC_PASSES),
        "",
    ]
    return "\n".join(lines)


def bash_path(path: Path) -> str:
    return path.resolve().as_posix()


def setup(c_file: Path, name: str, module: str, out: Path) -> None:
    from tools import ee_cc, loader_splice

    out.mkdir(parents=True, exist_ok=True)
    base = out / "base.c"
    base.write_text(only_target(c_file.read_text(encoding="utf-8"), name), encoding="utf-8")
    # Per-file flags from config/ee_cflags.json follow the copy into the permuter,
    # both for the target's size and for compile.sh (--asm-fill-delay-slots changes
    # the compiled size).
    extra = [f"--flag={flag}" for flag in ee_cc.source_cflags(c_file, ROOT)[2:]]
    if module == "LOADER":
        flags = " --loader"
        words, relocs = loader_function(
            name,
            loader_splice.LIST.read_text(encoding="utf-8"),
            loader_splice.ASM.read_text(encoding="latin-1"),
        )
    else:
        flags = ""
        words, relocs = original_function(module, name, compiled_size(base, name, extra))
    for flag in extra:
        flags += f" {flag}"
    asm = out / "target.s"
    asm.write_text(target_asm(name, words, relocs), encoding="utf-8")
    subprocess.run(
        [f"{CROSS}as", "-EL", "-march=r5900", "-mabi=eabi", "-G", "0", "-o",
         str(out / "target.o"), str(asm)],
        check=True,
    )  # fmt: skip
    python = bash_path(Path(sys.executable))
    (out / "compile.sh").write_text(
        f'#!/bin/bash\nexec "{python}" "{bash_path(ROOT / "tools/ee_cc.py")}" "$1" "$3"{flags}\n',
        encoding="utf-8",
        newline="\n",
    )
    (out / "settings.toml").write_text(settings_toml(name, python), encoding="utf-8")
    print(f"{out}: {len(words)} words, {len(relocs)} relocations")


RELOC_LINE_RE = re.compile(r"^(\s+[0-9a-f]+: R_MIPS_\w+\s+)(\S+)")
INSN_LINE_RE = re.compile(r"^\s+[0-9a-f]+:\t[0-9a-f]{8} \t")
FUNCTION_LINE_RE = re.compile(r"^([0-9a-f]+) <[^>]+>:$")
# PC-relative branches whose last operand objdump prints as an address.
BRANCH_MNEMONICS = frozenset(
    "b bal beq bne beqz bnez bgez bgtz blez bltz bgezal bltzal bc1t bc1f "
    "beql bnel beqzl bnezl bgezl bgtzl blezl bltzl bgezall bltzall bc1tl bc1fl".split()
)


def _relative_branch(line: str, start: int) -> str:
    """A branch line with its target written as an offset from the function
    start, so the target counts in the score wherever the function sits."""
    parts = line.split("\t")
    if len(parts) < 4 or parts[2] not in BRANCH_MNEMONICS:
        return line
    args = re.sub(r"\s*<.*?>", "", parts[3]).split(",")
    try:
        args[-1] = f"{int(args[-1], 16) - start:x}"
    except ValueError:
        return line
    parts[3] = ",".join(args)
    return "\t".join(parts)


def normalize_objdump(text: str) -> str:
    """Points every relocation at the placeholder and zeroes the relocated
    instruction's immediates, so only the code itself is compared. Branch
    targets become offsets from the function start (#4677)."""
    lines = text.splitlines()
    insn = None  # index of the last instruction line
    start = 0  # address of the current function
    for i, line in enumerate(lines):
        m = FUNCTION_LINE_RE.match(line)
        if m:
            start = int(m.group(1), 16)
            continue
        if INSN_LINE_RE.match(line):
            insn = i
            lines[i] = _relative_branch(line, start)
            continue
        m = RELOC_LINE_RE.match(line)
        if not m:
            continue
        lines[i] = m.group(1) + PLACEHOLDER
        if insn is not None:
            parts = lines[insn].split("\t")
            if len(parts) >= 4:
                parts[3] = NUMBER_RE.sub("0", re.sub(r"\s*<.*?>", "", parts[3]))
                lines[insn] = "\t".join(parts)
    return "\n".join(lines) + "\n"


C_TOKEN_RE = re.compile(
    r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\''
    r"|\b(?:__asm__|__asm|asm)\b|[()]",
    re.S,
)
DECL_TOKEN_RE = re.compile(
    r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[(){};]',
    re.S,
)


def _is_register_declarator(source: str, start: int) -> bool:
    """Whether the asm at `start` names a register variable's register.

    The declarator usually ends in the variable's name (`register int x
    __asm__("$2")`), but a function pointer's ends in `)` (`register void
    (*c)(void) __asm__("$22")`). A `)` counts only when its declaration starts
    with `register`, so `if (x) asm("");` stays an asm statement.
    """
    before = re.search(r"(\w+)\s*$", source[:start])
    if before is not None:
        return before.group(1) not in {"else", "do", "return"}
    if not re.search(r"\)\s*$", source[:start]):
        return False
    decl_start = max(
        max(source.rfind(c, 0, start) for c in ";{}") + 1,
        _perm_argument_start(source, start),
    )
    return re.match(r"\s*(?:\w+\s+)*register\b", source[decl_start:start]) is not None


def _declaration_end(source: str, pos: int) -> int:
    """The index just past the `;` ending the declaration that continues at `pos`."""
    depth = 0
    for match in DECL_TOKEN_RE.finditer(source, pos):
        text = match.group()
        if text in "({":
            depth += 1
        elif text in ")}":
            depth -= 1
        elif text == ";" and depth == 0:
            return match.end()
    raise ValueError("register variable declaration is missing its semicolon")


def _toplevel_start(source: str, pos: int) -> int:
    """The index where the file-scope item enclosing `pos` begins."""
    depth = 0
    boundary = 0
    for match in DECL_TOKEN_RE.finditer(source, 0, pos):
        text = match.group()
        if text == "{":
            depth += 1
        elif text == "}":
            depth -= 1
            if depth == 0:
                boundary = match.end()
        elif text == ";" and depth == 0:
            boundary = match.end()
    return boundary


PERM_TOKEN_RE = re.compile(
    r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\bPERM_\w+\s*\(|[(),]',
    re.S,
)


def _perm_argument_start(source: str, pos: int) -> int:
    """Where the PERM_ macro argument enclosing `pos` begins, or -1 outside one.

    A register declaration inside `PERM_GENERAL(register int x asm("$16");, ...)`
    starts after the macro's `(` or the argument's `,`, not at the previous `;`.
    """
    stack: list[tuple[bool, int]] = []  # (is a PERM_ macro, argument start)
    for match in PERM_TOKEN_RE.finditer(source, 0, pos):
        text = match.group()
        if text.startswith(("//", "/*", '"', "'")):
            continue
        if text.startswith("PERM_"):
            stack.append((True, match.end()))
        elif text == "(":
            stack.append((False, match.end()))
        elif text == ")":
            if stack:
                stack.pop()
        elif stack and stack[-1][0]:  # a comma between PERM_ arguments
            stack[-1] = (True, match.end())
    if stack and stack[-1][0]:
        return stack[-1][1]
    return -1


def _type_declaration(declarator: str) -> str | None:
    """`extern T x;` for `register T x`, so the permuter's type map knows x."""
    text = re.sub(r"\bregister\b", "", declarator).strip()
    if "," in text or not re.search(r"[\w)]\s*$", text):
        return None
    return f"extern {text};"


def protect_inline_asm(source: str) -> str:
    """Keep inline asm verbatim through the permuter's C parser.

    This is the literal-code pragma produced by PERM_IGNORE. Encoding after
    preprocessing also handles asm hidden in macros and GCC's multiline strings.
    Parentheses in strings and comments are not operand delimiters.
    """
    replacements = []
    externs: set[str] = set()
    start = None
    depth = 0
    skip_until = 0
    for token in C_TOKEN_RE.finditer(source):
        text = token.group()
        if token.start() < skip_until or text.startswith(('"', "'", "//", "/*")):
            continue
        if start is None:
            if text in {"__asm__", "__asm", "asm"}:
                start = token.start()
            continue
        if text == "(":
            depth += 1
        elif text == ")":
            depth -= 1
            if depth == 0 and _is_register_declarator(source, start):
                # `register int x __asm__("$2") = init;`: keep the whole
                # declaration verbatim, since the parser has no asm labels.
                decl_start = max(
                    max(source.rfind(c, 0, start) for c in ";{}") + 1,
                    _perm_argument_start(source, start),
                )
                end = _declaration_end(source, token.end())
                encoded = b64encode(source[decl_start:end].encode("utf-8")).decode("ascii")
                literal = f"\n#pragma _permuter b64literal {encoded}\n"
                replacements.append((decl_start, end, literal))
                # The parser no longer sees the variable, so declare its type
                # at file scope for the randomizer's type map.
                extern = _type_declaration(source[decl_start:start])
                if extern is not None and extern not in externs:
                    externs.add(extern)
                    top = _toplevel_start(source, decl_start)
                    replacements.append((top, top, f"\n{extern}\n"))
                skip_until = end
                start = None
            elif depth == 0:
                suffix = re.match(
                    r"\s*(?:(?:/\*.*?\*/|//[^\n]*\n)\s*)*;", source[token.end() :], re.S
                )
                if suffix is None:
                    raise ValueError("inline asm is missing its terminating semicolon")
                end = token.end() + suffix.end()
                encoded = b64encode(source[start:end].encode("utf-8")).decode("ascii")
                replacements.append((start, end, f"\n#pragma _permuter b64literal {encoded}\n"))
                start = None
    if start is not None:
        raise ValueError("unterminated inline asm")
    for start, end, literal in sorted(replacements, key=lambda r: (r[0], r[1]), reverse=True):
        source = source[:start] + literal + source[end:]
    return source


def dump(obj: str, function: str | None = None) -> str:
    """The normalized disassembly of `function` (the whole object if None).

    Only the target function: the permuter scores everything objdump prints,
    and the other functions of a multi-function C file would each count as
    inserted instructions (100 points apiece in its scorer).
    """
    only = [f"--disassemble={function}"] if function else ["-d"]
    out = subprocess.run(
        [f"{CROSS}objdump", *only, "-rz", "-m", "mips:5900", obj],
        check=True, capture_output=True, text=True,
    ).stdout  # fmt: skip
    return normalize_objdump(out)


def objdump(obj: str, function: str | None = None) -> int:
    sys.stdout.write(dump(obj, function))
    return 0


def attributed_typedef(generator, node) -> str:
    """Keep declaration attributes omitted by perm_pycparser's typedef printer."""
    storage = " ".join(node.storage) + " " if node.storage else ""
    return (
        storage
        + generator._generate_type(node.type)
        + generator._generate_attrs(node.gcc_attributes)
    )


def install_typedef_printer() -> None:
    from perm_pycparser.c_generator import CGenerator

    CGenerator.visit_Typedef = attributed_typedef


def compile_sh_arguments(text: str) -> list[str] | None:
    """The tools/ee_cc.py arguments after source and output in a compile.sh
    written by `setup`, or None for any other script."""
    import shlex

    for line in text.splitlines():
        if line.startswith("exec "):
            words = shlex.split(line[len("exec ") :])
            if len(words) >= 4 and Path(words[1]).name == "ee_cc.py" and words[2:4] == ["$1", "$3"]:
                return words[4:]
    return None


def in_process_compile(self, source: str, *, show_errors: bool = False) -> str | None:
    """Compiler.compile without Git bash and a second Python per candidate.

    Runs tools/ee_cc.py's main in this worker, with the arguments of the
    directory's compile.sh. Other compile scripts take the upstream path.
    """
    import tempfile
    from contextlib import redirect_stderr

    from tools import ee_cc

    try:
        extra = compile_sh_arguments(Path(self.compile_cmd).read_text(encoding="utf-8"))
    except OSError:
        extra = None
    if extra is None or self.debug_mode:
        return _original_compile(self, source, show_errors=show_errors)
    show_errors = show_errors or self.show_errors
    with tempfile.NamedTemporaryFile(
        prefix="permuter", suffix=".c", mode="w", delete=False, encoding="utf-8"
    ) as f:
        c_name = f.name
        f.write(source)
    with tempfile.NamedTemporaryFile(prefix="permuter", suffix=".o", delete=False) as f2:
        o_name = f2.name
    try:
        if show_errors:
            status = ee_cc.main([c_name, o_name, *extra])
        else:
            with redirect_stderr(io.StringIO()):
                status = ee_cc.main([c_name, o_name, *extra])
    finally:
        Path(c_name).unlink(missing_ok=True)
    if status != 0:
        Path(o_name).unlink(missing_ok=True)
        return None
    return o_name


def objdump_function(command: list[str] | None) -> tuple[bool, str | None]:
    """Whether an objdump_command is this script's `objdump`, and its --function."""
    if not command or "objdump" not in command:
        return False, None
    i = command.index("objdump")
    if i == 0 or Path(command[i - 1]).name != Path(__file__).name:
        return False, None
    rest = command[i + 1 :]
    if "--function" in rest and rest.index("--function") + 1 < len(rest):
        return True, rest[rest.index("--function") + 1]
    return True, None


def in_process_objdump(o_filename, arch, *, objdump_command=None, **kwargs):
    """src.objdump.objdump with this script's normalization done in-process,
    saving one Python start per candidate."""
    import src.objdump as permuter_objdump

    ours, function = objdump_function(objdump_command)
    if not ours:
        return permuter_objdump.objdump(o_filename, arch, objdump_command=objdump_command, **kwargs)
    lines = dump(o_filename, function).splitlines()
    return permuter_objdump.simplify_objdump(lines, arch, **kwargs)


class WslServer:
    """One long-lived tools/wsl_exec_server.py, so a compile doesn't start wsl.exe.

    Falls back to a fresh `wsl -e` (and stays there) if the server dies.
    """

    def __init__(self) -> None:
        self._process: subprocess.Popen | None = None
        self._broken = False

    def _start(self) -> subprocess.Popen:
        if self._process is None or self._process.poll() is not None:
            self._process = subprocess.Popen(
                ["wsl", "-e", "python3", wsl_path(ROOT / "tools/wsl_exec_server.py")],
                stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, encoding="utf-8",
            )  # fmt: skip
        return self._process

    def __call__(self, argv: list[str]) -> subprocess.CompletedProcess:
        import json

        from tools import ee_cc

        if not self._broken:
            try:
                process = self._start()
                process.stdin.write(json.dumps(argv) + "\n")
                process.stdin.flush()
                answer = json.loads(process.stdout.readline())
                return subprocess.CompletedProcess(
                    argv, answer["returncode"], answer["stdout"], answer["stderr"]
                )
            except (OSError, ValueError, KeyError):
                self._broken = True
                self.close()
        return ee_cc.run_wsl(argv)

    def close(self) -> None:
        if self._process is not None:
            try:
                self._process.stdin.close()
                self._process.wait(timeout=5)
            except (OSError, subprocess.TimeoutExpired):
                self._process.kill()
            self._process = None


_original_compile = None


def install_fast_paths() -> None:
    """Replace the per-candidate shell-outs with in-process calls."""
    global _original_compile
    import atexit

    import src.compiler as permuter_compiler
    import src.scorer as permuter_scorer

    from tools import ee_cc

    if permuter_compiler.Compiler.compile is not in_process_compile:
        _original_compile = permuter_compiler.Compiler.compile
        permuter_compiler.Compiler.compile = in_process_compile
    permuter_scorer.objdump = in_process_objdump
    if ee_cc.wsl_runner is None and os.environ.get("SOTC_PERMUTER_WSL_SERVER", "1") != "0":
        server = WslServer()
        ee_cc.wsl_runner = server
        atexit.register(server.close)


_original_permuter_worker = None


def permuter_worker(*args) -> None:
    # Windows spawns a fresh interpreter, so the parent's generator patch is
    # absent. Forked workers instead inherit the original worker reference.
    import src.main as permuter_main

    install_typedef_printer()
    install_fast_paths()
    worker = _original_permuter_worker or permuter_main.multiprocess_worker
    worker(*args)


@contextmanager
def search_workers() -> Iterator[None]:
    """Reap this search's children even when upstream exits before joining them."""
    previous = set(multiprocessing.active_children())
    try:
        yield
    finally:
        children = [p for p in multiprocessing.active_children() if p not in previous]
        for child in children:
            child.terminate()
        for child in children:
            child.join(timeout=2)
            if child.is_alive():
                child.kill()
                child.join(timeout=2)


def run(directory: Path, extra: list[str]) -> int:
    global _original_permuter_worker
    sys.path.insert(0, str(PERMUTER))
    os.environ["PATH"] = os.pathsep.join([str(GIT_BASH.parent), os.environ["PATH"]])
    if shutil.which("bash") != str(GIT_BASH) and not shutil.which(
        "bash", path=str(GIT_BASH.parent)
    ):
        raise SystemExit(f"Git bash not found at {GIT_BASH} (set SOTC_BASH)")

    import src.main as permuter_main  # type: ignore[import-not-found]

    install_typedef_printer()
    install_fast_paths()
    _original_permuter_worker = permuter_main.multiprocess_worker
    permuter_main.multiprocess_worker = permuter_worker

    def preprocess(filename: str, cpp_args: list[str] | None = None) -> str:
        # ee-gcc 2.96's own cpp0, under WSL like the compiler (see try_compilers.py).
        cpp0 = next(DEFAULT_COMPILERS.joinpath("ee-gcc2.96").rglob("cpp0"))
        script = (
            f"ld=$(dirname {I386_LIBS})/ld-linux.so.2; "
            f'[ -e "$ld" ] || ld={I386_LIBS}/ld-linux.so.2; '
            'work=$(mktemp -d); cp "$1" "$work/in.c"; cpp0="$0"; shift 1; '
            + STAGE_INCLUDE
            + f'"$ld" --library-path {I386_LIBS} "$cpp0" "$@" -P -nostdinc -DPERMUTER '
            '"$work/in.c"; status=$?; rm -rf "$work"; exit $status'
        )
        include = include_dir_for(Path(filename))
        env = ["env", f"inc={wsl_path(include)}"] if include else []
        source = subprocess.check_output(
            ["wsl", "-e", *env, "bash", "-c", script, wsl_path(cpp0), wsl_path(Path(filename))],
            text=True,
            encoding="utf-8",
        )
        return protect_inline_asm(source)

    permuter_main.preprocess = preprocess
    # Score branch targets too, so 0 means what try_compilers' MATCH means (#4677).
    sys.argv = ["permuter.py", str(directory), "--no-ignore-branch-targets", *extra]
    with search_workers():
        permuter_main.main()
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawTextHelpFormatter
    )
    sub = parser.add_subparsers(dest="command", required=True)
    p = sub.add_parser("setup")
    p.add_argument("c_file", type=Path)
    p.add_argument("function")
    p.add_argument("--module", default="GAMECORE")
    p.add_argument("--out", type=Path)
    p = sub.add_parser("run")
    p.add_argument("directory", type=Path)
    p.add_argument("permuter_args", nargs=argparse.REMAINDER)
    p = sub.add_parser("objdump")
    p.add_argument("--function")
    p.add_argument("args", nargs="+")
    args = parser.parse_args(argv)
    from tools.memory_limit import limit_memory

    limit_memory()
    if args.command == "setup":
        setup(args.c_file, args.function, args.module.upper(),
              args.out or ROOT / "build/permuter" / args.function)  # fmt: skip
        return 0
    if args.command == "objdump":
        return objdump(args.args[-1], args.function)
    return run(args.directory, args.permuter_args)


if __name__ == "__main__":
    sys.exit(main())
