"""The per-file option for code assembled with delay-slot filling (issue #3068)."""

from subprocess import CompletedProcess

import pytest

from tools import ee_asm, ee_cc

BARRIER = "\t.set\tnoreorder\n\t.set\treorder\n"
# A volatile load before a call, then a plain branch.
SOURCE = "\t#.set\tvolatile\n\tlw\t$2,0($3)\n\t#.set\tnovolatile\n\tjal\tf\n\tbne\t$2,$0,$L1\n"


def prepared(tmp_path, *args):
    asm = tmp_path / "x.s"
    asm.write_text(SOURCE, encoding="latin-1")
    ee_asm.prepare_asm(asm, *args)
    return asm.read_text(encoding="latin-1")


def test_jump_barriers_stay_on_by_default(tmp_path):
    assert prepared(tmp_path) == (
        BARRIER
        + "\tlw\t$2,0($3)\n"
        + BARRIER
        + BARRIER
        + "\tjal\tf\n"
        + BARRIER
        + "\tbne\t$2,$0,$L1\n"
    )


def test_fill_delay_slots_keeps_the_volatile_barriers(tmp_path):
    # The volatile access still stays out of the call's delay slot.
    assert prepared(tmp_path, 0, True) == (
        BARRIER + "\tlw\t$2,0($3)\n" + BARRIER + "\tjal\tf\n\tbne\t$2,$0,$L1\n"
    )


def test_command_line_option_matches_the_function(tmp_path):
    expected = prepared(tmp_path, 0, True)
    asm = tmp_path / "x.s"
    asm.write_text(SOURCE, encoding="latin-1")
    assert ee_asm.main([str(asm), "--gp", "0", ee_asm.FILL_DELAY_SLOTS]) == 0
    assert asm.read_text(encoding="latin-1") == expected


def test_split_asm_options_keeps_the_marker_away_from_the_compiler():
    flags = ["-O2", ee_asm.FILL_DELAY_SLOTS, "-G0"]
    assert ee_asm.split_asm_options(flags) == (["-O2", "-G0"], True)
    assert ee_asm.split_asm_options(["-O2", "-G0"]) == (["-O2", "-G0"], False)


@pytest.mark.parametrize("fill", [False, True])
def test_linux_pipeline_passes_the_option_to_preparation_only(tmp_path, monkeypatch, fill):
    output = tmp_path / "out.o"
    monkeypatch.setattr(ee_cc, "find_cc1", lambda _: tmp_path / "cc1")
    calls = []

    def run(command, **kwargs):
        calls.append(command)
        output.write_bytes(b"object")
        return CompletedProcess(command, 0, "", "")

    monkeypatch.setattr(ee_cc.subprocess, "run", run)
    flags = ["-O2", "-G0"] + ([ee_asm.FILL_DELAY_SLOTS] if fill else [])
    assert (
        ee_cc.compile_and_assemble(tmp_path, tmp_path / "x.c", flags, output, tmp_path / "as")
        is None
    )
    # ... ee_asm.py, libs, assembler options, -G value, then the cc1 flags.
    assert calls[0][-4:] == [ee_asm.FILL_DELAY_SLOTS if fill else "", "0", "-O2", "-G0"]


def test_windows_compiler_passes_the_option_to_assemble(tmp_path, monkeypatch):
    monkeypatch.setattr(ee_cc, "find_cc1", lambda _: tmp_path / "cc1.exe")
    compiled, assembled = [], []
    monkeypatch.setattr(ee_cc, "compile_c", lambda *args: compiled.append(args))
    monkeypatch.setattr(ee_cc, "assemble", lambda *args, **kwargs: assembled.append(kwargs))
    flags = ["-O2", "-G0", ee_asm.FILL_DELAY_SLOTS]
    assert (
        ee_cc.compile_and_assemble(tmp_path, tmp_path / "x.c", flags, tmp_path / "o", None) is None
    )
    assert compiled[0][2] == ["-O2", "-G0"]
    assert assembled == [{"fill_delay_slots": True}]


def test_permuter_copy_carries_the_option_through_ee_cc(tmp_path, monkeypatch):
    # permute.py setup forwards config/ee_cflags.json extras as --flag=...
    calls = []
    monkeypatch.setattr(ee_cc, "build", lambda *args: calls.append(args))
    argv = ["base.c", "base.o", f"--flag={ee_asm.FILL_DELAY_SLOTS}"]
    assert ee_cc.main(argv) == 0
    assert calls[0][3] == ["-O2", "-G0", ee_asm.FILL_DELAY_SLOTS]


def test_fill_delay_slots_keeps_expanded_indexed_loads_out_of_delay_slots(tmp_path):
    asm = tmp_path / "x.s"
    asm.write_text("\tlw\t$2,B_000DE3B8($3)\n\tj\t$31\n", encoding="latin-1")
    ee_asm.prepare_asm(asm, 0, True)
    assert asm.read_text(encoding="latin-1") == (
        "\tlui\t$2,%hi(B_000DE3B8)\n\taddu\t$2,$2,$3\n\tlw\t$2,%lo(B_000DE3B8)($2)\n"
        + BARRIER
        + "\tj\t$31\n"
    )


@pytest.mark.parametrize(
    ("fill", "barriers"),
    [(False, BARRIER + BARRIER), (True, "")],  # after the la, before the jal
)
def test_indexed_la_may_fill_a_slot_only_with_the_option(tmp_path, fill, barriers):
    asm = tmp_path / "x.s"
    asm.write_text("\tla\t$17,B_000E2518($5)\n\tjal\tmalloc\n", encoding="latin-1")
    ee_asm.prepare_asm(asm, 0, fill)
    assert asm.read_text(encoding="latin-1") == (
        f"\tla\t$17,B_000E2518($5)\n{barriers}\tjal\tmalloc\n"
    )


def test_indexed_store_expands_through_at(tmp_path):
    asm = tmp_path / "x.s"
    asm.write_text("\tsw\t$5,B_000E26D8($2)\n", encoding="latin-1")
    ee_asm.expand_indexed_loads(asm)
    assert asm.read_text(encoding="latin-1") == (
        "\tlui\t$at,%hi(B_000E26D8)\n\taddu\t$at,$at,$2\n\tsw\t$5,%lo(B_000E26D8)($at)\n"
    )


def test_float_load_goes_through_at(tmp_path):
    asm = tmp_path / "x.s"
    asm.write_text("\tl.s\t$f0,tbl($2)\n", encoding="latin-1")
    ee_asm.expand_indexed_loads(asm)
    assert asm.read_text(encoding="latin-1") == (
        "\tlui\t$at,%hi(tbl)\n\taddu\t$at,$at,$2\n\tl.s\t$f0,%lo(tbl)($at)\n"
    )
