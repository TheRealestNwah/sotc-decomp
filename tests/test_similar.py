from tools import similar


def insn(offset, mnemonic, operands="$v0, $v0"):
    return f"    /* {offset:06X} {offset:08X} 00000000 */  {mnemonic:11} {operands}"


def function(name, mnemonics, start=0):
    lines = [f"glabel {name}", f".Lxff.{name}:"]
    lines += [insn(start + 4 * i, m) for i, m in enumerate(mnemonics)]
    return "\n".join([*lines, f"endlabel {name}", ""])


ASM = (
    function("target", ["addiu", "lw", "addu", "sw", "jr", "nop"])
    + function("close", ["addiu", "lw", "addu", "sw", "jr", "nop"], 0x100)
    + function("far", ["mul.s", "add.s", "swc1", "lwc1", "mtc1", "cvt.s.w", "jr", "nop"], 0x200)
    + function("unmatched", ["addiu", "lw", "addu", "sw", "jr", "nop"], 0x300)
)


def test_mnemonics_reads_each_function_between_its_labels():
    found = similar.mnemonics(ASM)
    assert found["target"] == ["addiu", "lw", "addu", "sw", "jr", "nop"]
    assert set(found) == {"target", "close", "far", "unmatched"}


def test_mnemonics_folds_split_tails_into_the_function():
    text = (
        "glabel outer\n"
        + insn(0, "addiu")
        + "\nglabel func_00000004\n"
        + insn(4, "jr")
        + "\nendlabel func_00000004\nendlabel outer\n"
    )
    assert similar.mnemonics(text) == {"outer": ["addiu", "jr"]}


def test_matched_functions_skip_parked_attempts(tmp_path):
    (tmp_path / "a.c").write_text(
        "int close(int x)\n{\n    return x;\n}\n"
        "#ifdef NONMATCHING\nint unmatched(void)\n{\n    return 0;\n}\n#endif\n",
        encoding="utf-8",
    )
    assert similar.matched_functions(tmp_path) == {"close": tmp_path / "a.c"}


def test_rank_puts_the_closest_matched_function_first(tmp_path):
    pool = {"GAMECORE": similar.mnemonics(ASM)}
    file = tmp_path / "a.c"
    matched = {"GAMECORE": {"close": file, "far": file, "target": file}}
    ranked = similar.rank(pool["GAMECORE"]["target"], pool, matched, ("GAMECORE", "target"))
    assert [c.name for c in ranked][:1] == ["close"]
    assert ranked[0].score == 1.0
    assert "target" not in [c.name for c in ranked]


def test_main_prints_the_best_siblings_c(tmp_path, capsys):
    asm = tmp_path / "asm"
    src = tmp_path / "src"
    for module in similar.MODULES:
        (asm / module).mkdir(parents=True)
        (src / module).mkdir(parents=True)
        (asm / module / "text.s").write_text(ASM if module == "GAMECORE" else "", "latin-1")
    (src / "GAMECORE" / "close.c").write_text(
        "static int helper;\n\nint close(int *p)\n{\n    return *p + 1;\n}\n", encoding="utf-8"
    )
    argv = ["target", "--asm", str(asm), "--src", str(src), "--show", "1"]
    assert similar.main(argv) == 0
    out = capsys.readouterr().out
    assert "1.000  GAMECORE close" in out
    assert out.rstrip().endswith("int close(int *p)\n{\n    return *p + 1;\n}")
    assert similar.main(["missing", "--asm", str(asm), "--src", str(src)]) == 1
