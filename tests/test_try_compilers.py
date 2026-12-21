from pathlib import Path
from subprocess import CompletedProcess

import pytest

from tools import try_compilers
from tools.functions import Function, Reloc
from tools.try_compilers import (
    compile_c,
    expand_indexed_loads,
    fix_moves,
    indexed_la_barriers,
    jump_barriers,
    score_row,
    verdict,
    volatile_barriers,
    wsl_path,
)


@pytest.mark.parametrize(
    ("stderr", "stdout", "expected"),
    [
        (
            'in.c:632: parse error before "helper"\nin.c:1257: warning: pointer conversion\n',
            "",
            'in.c:632: parse error before "helper"',
        ),
        (
            "in.c:1: warning: error recovery\nin.c:2: error: invalid type\n",
            "",
            "in.c:2: error: invalid type",
        ),
        (
            "",
            "in.c:3: fatal error: missing header\nlater warning\n",
            "in.c:3: fatal error: missing header",
        ),
        (" \n", "compiler failed\n", "compiler failed"),
        ("", "", "no output"),
        ("unrecognized option\nlast diagnostic\n", "", "last diagnostic"),
        (
            "error.c: In function 'helper':\nerror.c:2: parse error before 'x'\n"
            "error.c:9: warning: pointer conversion\n",
            "",
            "error.c:2: parse error before 'x'",
        ),
    ],
)
def test_compile_c_reports_error_before_later_warnings(
    tmp_path, monkeypatch, stderr, stdout, expected
):
    monkeypatch.setattr(try_compilers, "find_cc1", lambda _: tmp_path / "cc1.exe")
    monkeypatch.setattr(
        try_compilers.subprocess,
        "run",
        lambda *args, **kwargs: CompletedProcess(args, 1, stdout, stderr),
    )
    assert compile_c(tmp_path, tmp_path / "in.c", ["-O2", "-G0"], tmp_path / "out.s") == expected


def test_compile_c_still_rejects_missing_output(tmp_path, monkeypatch):
    monkeypatch.setattr(try_compilers, "find_cc1", lambda _: tmp_path / "cc1.exe")
    monkeypatch.setattr(
        try_compilers.subprocess,
        "run",
        lambda *args, **kwargs: CompletedProcess(args, 0, "", ""),
    )
    assert compile_c(tmp_path, tmp_path / "in.c", [], tmp_path / "out.s") == "no output"


def test_wsl_path_converts_drive_letters():
    assert wsl_path(Path("D:/Modding/compilers/x")) == "/mnt/d/Modding/compilers/x"


def test_verdict_counts_differing_words():
    target = Function([0x0C000000, 0x24840010], {0: Reloc(4, "callee", False, 0)})
    assert verdict(target, Function([0x0C000000, 0x24850010], target.relocs)) == ("1", 1)
    assert verdict(target, target) == ("MATCH", 0)


def test_verdict_marks_unchecked_same_file_targets():
    target = Function([0x0C000010], {0: Reloc(4, ".text", True, 0x40)})
    built = Function([0x0C000000], {0: Reloc(4, "callee", False, 0)})
    assert verdict(target, built) == ("MATCH?", 0)


def test_score_row_counts_functions_a_later_build_adds():
    # Issue #4888: a second flag set (-DNONMATCHING) emits a function the
    # first didn't; its differences must count in that row's total.
    callback = Function([0x03E00008, 0x00000000], {})
    guarded = Function([0x24020001, 0x03E00008], {})
    targets = {"callback": callback, "guarded": guarded}
    header, cells, total, names = score_row([], targets, {"callback": callback})
    assert (header, cells, total, names) == (["callback"], ["MATCH"], 0, ["callback"])
    wrong = Function([0x24020002, 0x03E00008], {})
    built = {"callback": callback, "guarded": wrong, "not_original": callback}
    header, cells, total, names = score_row(header, targets, built)
    assert header == ["callback", "guarded"]
    assert cells == ["MATCH", "1"]
    assert total == 1
    assert names == ["callback", "guarded"]


def test_score_row_marks_functions_missing_from_a_build():
    f = Function([0x03E00008, 0x00000000], {})
    targets = {"a": f, "b": f}
    header, cells, total, _ = score_row(["a", "b"], targets, {"b": f})
    assert (header, cells, total) == (["a", "b"], ["-", "MATCH"], 0)


def test_fix_moves_uses_daddu(tmp_path):
    asm = tmp_path / "x.s"
    asm.write_text("\tmove\t$2,$3\n\tmove\t$4,$0\n", encoding="latin-1")
    fix_moves(asm)
    assert asm.read_text(encoding="latin-1") == "\tdaddu\t$2,$3,$0\n\tdaddu\t$4,$0,$0\n"


def test_volatile_barriers_replace_commented_markers(tmp_path):
    asm = tmp_path / "x.s"
    asm.write_text(
        "\t#.set\tvolatile\n\tlw\t$2,0($3)\n\t#.set\tnovolatile\n\tj\t$31\n", encoding="latin-1"
    )
    volatile_barriers(asm)
    barrier = "\t.set\tnoreorder\n\t.set\treorder\n"
    assert (
        asm.read_text(encoding="latin-1") == barrier + "\tlw\t$2,0($3)\n" + barrier + "\tj\t$31\n"
    )


def test_indexed_la_barriers_follow_indexed_la_only(tmp_path):
    asm = tmp_path / "x.s"
    asm.write_text(
        "\tla\t$4,D_1($4)\n\tjal\tf\n\tla\t$2,D_2\n\tlw\t$2,D_3($3)\n", encoding="latin-1"
    )
    indexed_la_barriers(asm)
    assert asm.read_text(encoding="latin-1") == (
        "\tla\t$4,D_1($4)\n\t.set\tnoreorder\n\t.set\treorder\n"
        "\tjal\tf\n\tla\t$2,D_2\n\tlw\t$2,D_3($3)\n"
    )


def test_jump_barriers_only_guard_reorder_mode_jumps(tmp_path):
    asm = tmp_path / "x.s"
    asm.write_text(
        "\tdsra\t$2,$2,32\n\tj\t$31\n"
        "\t.set\tnoreorder\n\tjal\tf\n\tnop\n\t.set\treorder\n"
        "\tbne\t$2,$0,$L1\n\tjal\tg\n",
        encoding="latin-1",
    )
    jump_barriers(asm)
    barrier = "\t.set\tnoreorder\n\t.set\treorder\n"
    assert asm.read_text(encoding="latin-1") == (
        "\tdsra\t$2,$2,32\n" + barrier + "\tj\t$31\n"
        "\t.set\tnoreorder\n\tjal\tf\n\tnop\n\t.set\treorder\n"
        + barrier
        + "\tbne\t$2,$0,$L1\n"
        + barrier
        + "\tjal\tg\n"
    )


@pytest.mark.parametrize("opcode", ["lw", "lhu", "lbu"])
def test_expand_indexed_loads_writes_out_symbol_loads_and_stores_only(tmp_path, opcode):
    asm = tmp_path / "x.s"
    asm.write_text(
        f"\t{opcode}\t$16,tbl($2)\n\t{opcode}\t$2,tbl+8($2)\n\t{opcode}\t$3,28($18)\n"
        f"\t{opcode}\t$4,-4($sp)\n\t{opcode}\t$5,%lo(tbl)($5)\n\t{opcode}\t$6,tbl\n\tsw\t$7,tbl($2)\n",
        encoding="latin-1",
    )
    expand_indexed_loads(asm)
    assert asm.read_text(encoding="latin-1") == (
        f"\tlui\t$16,%hi(tbl)\n\taddu\t$16,$16,$2\n\t{opcode}\t$16,%lo(tbl)($16)\n"
        f"\tlui\t$at,%hi(tbl+8)\n\taddu\t$at,$at,$2\n\t{opcode}\t$2,%lo(tbl+8)($at)\n"
        f"\t{opcode}\t$3,28($18)\n\t{opcode}\t$4,-4($sp)\n\t{opcode}\t$5,%lo(tbl)($5)\n\t{opcode}\t$6,tbl\n"
        "\tlui\t$at,%hi(tbl)\n\taddu\t$at,$at,$2\n\tsw\t$7,%lo(tbl)($at)\n"
    )


@pytest.mark.parametrize("gp", [0, 8])
def test_assemble_preserves_small_data_load_macros(tmp_path, monkeypatch, gp):
    asm = tmp_path / "x.s"
    obj = tmp_path / "x.o"
    asm.write_text("\tlhu\t$2,pan_tbl($5)\n", encoding="latin-1")
    captured = []

    def run(*args, **kwargs):
        captured.append(asm.read_text(encoding="latin-1"))
        obj.write_bytes(b"object")
        return CompletedProcess(args, 0, "", "")

    monkeypatch.setattr(try_compilers.subprocess, "run", run)
    assert try_compilers.assemble(asm, obj, gp=gp) is None
    assert captured == [
        "\tlui\t$2,%hi(pan_tbl)\n\taddu\t$2,$2,$5\n\tlhu\t$2,%lo(pan_tbl)($2)\n"
        if gp == 0
        else "\tlhu\t$2,pan_tbl($5)\n"
    ]


LOADER_CSV = (
    "address,size,name,class,library,source\n"
    "0x00100000,0xC,f,game,loader,x\n"
    "0x0010000C,0x4,sdk,sdk,libc,x\n"
)
LOADER_ASM = """glabel func_00100000
    /* 0 00100000 0000023C */  lui        $v0, %hi(D_00130000)
    /* 4 00100004 0000000C */  jal        func_00100200
    /* 8 00100008 00004224 */   addiu     $v0, $v0, %lo(D_00130000)
glabel func_0010000C
    /* C 0010000C 0800E003 */  jr         $ra
"""


def test_loader_targets_reads_game_code_from_the_asm():
    targets = try_compilers.loader_targets(LOADER_CSV, LOADER_ASM)
    assert list(targets) == ["f"]
    f = targets["f"]
    assert f.words == [0x3C020000, 0x0C000000, 0x24420000]
    assert {i: (r.type, r.target, r.section_relative) for i, r in f.relocs.items()} == {
        0: (5, "D_00130000", True),
        1: (4, "func_00100200", True),
        2: (6, "D_00130000", True),
    }


def test_loader_verdict_leaves_placeholder_targets_to_the_splice():
    target = try_compilers.loader_targets(LOADER_CSV, LOADER_ASM)["f"]
    built = Function(
        [0x3C020000, 0x0C000000, 0x24420000],
        {0: Reloc(5, "D_x", False), 1: Reloc(4, "callee", False), 2: Reloc(6, "D_x", False)},
    )
    assert verdict(target, built, loader=True) == ("MATCH?", 0)
    built.words[2] = 0x24430000
    assert verdict(target, built, loader=True) == ("1", 1)


def test_loader_verdict_accepts_a_literal_lui_for_a_c_hi16():
    # splat can leave a lui unpaired as a literal; the splice step checks
    # the value against the C target (loader_splice.literal_hi).
    target = Function([0x3C020014], {})
    built = Function([0x3C020000], {0: Reloc(5, "D_0013D000", False)})
    assert verdict(target, built) == ("1", 1)
    assert verdict(target, built, loader=True) == ("MATCH?", 0)
    other = Function([0x3C030000], {0: Reloc(5, "D_0013D000", False)})
    assert verdict(target, other, loader=True) == ("1", 1)
