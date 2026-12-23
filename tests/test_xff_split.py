import struct

import pytest

from tools.xff2 import Module, Section, write
from tools.xff_split import (
    Fixups,
    Reloc,
    SectionAsm,
    add_twins,
    global_aliases,
    label_addresses,
    label_inner_functions,
    postprocess,
    referenced_address,
    split,
)

BASE = 0x100  # spimdisasm address of the section start


def test_unknown_vu_instruction_keeps_function_discoverable(tmp_path):
    names = ["", ".text", ".symtab", ".strtab", ".shstrtab"]
    shstrtab = b"\0"
    offsets = [0]
    for name in names[1:]:
        offsets.append(len(shstrtab))
        shstrtab += name.encode() + b"\0"
    # A VU instruction rabbitizer cannot decode must not turn the whole
    # callable function into a data symbol. Retain its exact word instead.
    text = struct.pack("<4I", 0x4BA703BD, 0x03E00008, 0, 0)
    symbols = bytes(16) + struct.pack("<IIIBBH", 1, 0, len(text), 0x12, 0, 1)
    module = Module(
        sections=[
            Section(0, 0, 0, 0),
            Section(offsets[1], 1, len(text), 4, text),
            Section(offsets[2], 2, len(symbols), 4, symbols),
            Section(offsets[3], 3, 9, 1, b"\0vu_func\0"),
            Section(offsets[4], 3, len(shstrtab), 1, shstrtab),
        ],
        shstrtab=shstrtab,
        strtab=b"\0vu_func\0",
        symbols=symbols,
        reltables=[],
        imports=[],
        entry=0,
        num_locals=0,
    )
    xff = tmp_path / "test.XFF"
    xff.write_bytes(write(module))
    output = tmp_path / "asm"
    _, _, missing = split(xff, output, tmp_path / "obj")
    asm = (output / "text.s").read_text(encoding="latin-1")
    assert "glabel vu_func" in asm
    assert not any(line.startswith("dlabel vu_func") for line in asm.splitlines())
    assert ".word 0x4BA703BD" in asm
    assert "jr" in asm
    assert not missing


def test_missing_vu_exports_bind_to_emitted_section_offsets():
    sections = [SectionAsm(".vutext", [], size=0x40)]
    exports = [
        ("MC_LINE", ".vutext", 0, "STT_NOTYPE"),
        ("MC_SKIN", ".vutext", 0x20, "STT_NOTYPE"),
        ("existing", ".vutext", 8, "STT_FUNC"),
        ("overlay", ".DVP.overlay.test", 0, "STT_NOTYPE"),
    ]
    assert global_aliases(exports, sections, {"existing"}) == {
        "MC_LINE": ['.set "MC_LINE", .Lxff.start.vutext + 0x0'],
        "MC_SKIN": ['.set "MC_SKIN", .Lxff.start.vutext + 0x20'],
    }


@pytest.mark.parametrize("offset", [-1, 0x41])
def test_export_outside_emitted_section_is_rejected(offset):
    with pytest.raises(ValueError, match="outside .vutext"):
        global_aliases(
            [("bad", ".vutext", offset, "STT_NOTYPE")],
            [SectionAsm(".vutext", [], size=0x40)],
            set(),
        )


def test_missing_function_export_retains_its_type_at_section_end():
    assert global_aliases(
        [("end", ".text", 0x40, "STT_FUNC")],
        [SectionAsm(".text", [], size=0x40)],
        set(),
    )["end"] == ['.set "end", .Lxff.start.text + 0x40', '.type "end", @function']


def line(offset: int, raw: str, text: str) -> str:
    address = BASE + offset
    return f"    /* {address:06X} {address:08X} {raw} */  {text}"


def section(lines, data, relocs=None, name=".data"):
    return SectionAsm(name, lines, BASE, len(data), data, relocs or {})


def run(sec, labels=None, bases=None):
    fixups = Fixups()
    labels = labels if labels is not None else label_addresses([sec])
    out, twins, unlabeled = postprocess(sec, labels, bases or {sec.name: BASE}, fixups)
    return out, twins, unlabeled, fixups


def test_word_without_original_reloc_becomes_plain_value():
    data = bytes.fromhex("25640a00")
    out, _, _, fixups = run(section([line(0, "25640A00", ".word B_000A6425")], data))
    assert out[-1].endswith(".word 0x000A6425")
    assert fixups.plain_words == 1


def test_relocated_plain_word_gets_explicit_reloc():
    data = bytes.fromhex("0000023c")
    relocs = {0: Reloc(5, ".rodata", True, 0x10)}
    out, _, _, fixups = run(section([line(0, "0000023C", ".word 0x3C020000")], data, relocs))
    assert out[0] == "    .reloc ., R_MIPS_HI16, .Lxff.start.rodata"
    assert ".word 0x3C020000" in out[1]
    assert fixups.explicit_relocs == 1


def test_section_relative_reference_uses_local_twin():
    lines = [
        "dlabel D_00000104",
        line(4, "00000000", ".word 0"),
        line(0, "04000000", ".word D_00000104"),
    ]
    data = bytes.fromhex("04000000") + bytes(4)
    relocs = {0: Reloc(2, ".data", True, 4)}
    out, twins, _, _ = run(section(lines, data, relocs))
    assert ".word .Lxff.D_00000104" in out[-1]
    assert twins == {"D_00000104"}
    assert add_twins(["dlabel D_00000104"], twins) == ["dlabel D_00000104", ".Lxff.D_00000104:"]


def test_wrong_address_falls_back_to_explicit_reloc():
    lines = [
        "dlabel D_00000104",
        line(4, "00000000", ".word 0"),
        line(0, "08000000", ".word D_00000104"),
    ]
    data = bytes.fromhex("08000000") + bytes(4)
    relocs = {0: Reloc(2, ".data", True, 8)}  # original points at +8, not +4
    out, twins, _, fixups = run(section(lines, data, relocs))
    assert out[-2] == "    .reloc ., R_MIPS_32, .Lxff.start.data"
    assert out[-1].endswith(".word 0x00000008 /* .word D_00000104 */")
    assert fixups.explicit_relocs == 1 and not twins


def test_dropped_import_addend_falls_back_to_explicit_reloc():
    data = bytes.fromhex("b0020000")
    relocs = {0: Reloc(2, "gcGlobalVar", False, 0x2B0)}
    out, _, _, _ = run(section([line(0, "B0020000", ".word gcGlobalVar")], data, relocs))
    assert out[0] == '    .reloc ., R_MIPS_32, "gcGlobalVar"'


def test_import_with_matching_addend_is_kept():
    data = bytes.fromhex("b0020000")
    relocs = {0: Reloc(2, "gcGlobalVar", False, 0x2B0)}
    out, _, _, _ = run(section([line(0, "B0020000", ".word gcGlobalVar + 0x2B0")], data, relocs))
    assert out == [line(0, "B0020000", ".word gcGlobalVar + 0x2B0")]


def test_branch_to_unlabeled_address_is_resolved_locally():
    data = bytes(4)
    out, _, unlabeled, _ = run(
        section([line(0, "00000000", "bnez $v0, func_00000180")], data, name=".text"),
        bases={".text": BASE},
    )
    assert out[-1].endswith("bnez $v0, .Lxff.func_00000180")
    assert unlabeled == {"func_00000180": (".text", 0x180)}


def test_unaligned_tail_is_emitted_as_bytes():
    data = bytes.fromhex("01020304aabbcc")
    out, _, _, fixups = run(section([line(0, "01020304", ".word 0x04030201")], data))
    assert out[-1] == "    .byte 0xAA, 0xBB, 0xCC"
    assert fixups.tail_bytes == 3


def test_referenced_address_includes_offsets():
    labels = {"sym": (".data", 0x200)}
    assert referenced_address("sym", "%hi(sym + 0x6C)", labels) == 0x26C
    assert referenced_address("sym", "%lo(sym - 0x4)($v0)", labels) == 0x1FC
    assert referenced_address("RO_00000300", "%hi(RO_00000300)", labels) == 0x300
    assert referenced_address("unknown", "unknown", labels) is None


def text_section(rows, relocs=None):
    """rows: an instruction (mnemonic and operands) or a label line per row."""
    lines, offset = [], 0
    for row in rows:
        if row.startswith(("glabel", "jlabel")) or row.endswith(":"):
            lines.append(row)
            continue
        lines.append(line(offset, "00000000", row))
        offset += 4
    return SectionAsm(".text", lines, BASE, offset, bytes(offset), relocs or {})


EPILOGUE = ["glabel func_00000100", "jr $ra", " addiu $sp, $sp, 0x10", "nop"]


def test_unreferenced_static_after_return_gets_a_label():
    sec = text_section(EPILOGUE + ["addiu $sp, $sp, -0x20", "jr $ra", " nop"])
    lines, names = label_inner_functions(sec)
    assert names == ["func_0000010C"]
    assert lines[lines.index("alabel func_0000010C") + 1].endswith("addiu $sp, $sp, -0x20")
    assert lines[-1] == "endlabel func_0000010C"


def test_added_function_ends_before_the_next_function_label():
    sec = text_section(
        EPILOGUE
        + ["addiu $sp, $sp, -0x20", "jr $ra", " nop", "  .L00000118:"]
        + ["glabel func_0000011C", "jr $ra", " nop"]
    )
    lines, _ = label_inner_functions(sec)
    end = lines.index("endlabel func_0000010C")
    assert lines[end - 1].endswith(" nop") and lines[end + 1] == "  .L00000118:"


def test_label_goes_before_a_branch_label_at_the_same_address():
    sec = text_section(
        ["glabel func_00000100", "j bar", " nop", "  .L00000108:", "addiu $sp, $sp, -0x20"]
    )
    lines, names = label_inner_functions(sec)
    assert names == ["func_00000108"]
    assert lines[3:5] == ["alabel func_00000108", "  .L00000108:"]


def test_jump_target_without_stack_frame_gets_a_label():
    relocs = {0x40: Reloc(4, ".text", True, 0xC)}  # a j/jal elsewhere targets .text+0xC
    sec = text_section(EPILOGUE + ["addiu $v0, $zero, 0x1", "jr $ra", " nop"], relocs)
    assert label_inner_functions(sec)[1] == ["func_0000010C"]


def test_leaf_code_without_evidence_gets_no_label():
    sec = text_section(EPILOGUE + ["addiu $v0, $zero, 0x1", "jr $ra", " nop"])
    assert label_inner_functions(sec) == (sec.lines, [])


def test_named_start_gets_a_label_without_other_evidence():
    sec = text_section(EPILOGUE + ["addiu $v0, $zero, 0x1", "jr $ra", " nop"])
    assert label_inner_functions(sec, {0x10C})[1] == ["func_0000010C"]


def test_nop_in_the_delay_slot_of_the_return_before_is_no_alignment():
    sec = text_section(["glabel func_00000100", "jr $ra", " nop", "addiu $sp, $sp, -0x20"])
    assert label_inner_functions(sec)[1] == ["func_00000108"]


def test_table_label_on_a_function_does_not_count_as_a_function_label():
    rows = ["jlabel .L0000010C", "addiu $sp, $sp, -0x20", "jr $v0", " nop", "jr $ra", " nop"]
    rows += ["jlabel .L00000120", "addiu $sp, $sp, -0x30", "jr $ra", " nop"]
    sec = text_section(EPILOGUE + rows)
    # The second one starts its own stretch, so the jump table before it doesn't matter.
    assert label_inner_functions(sec)[1] == ["func_0000010C", "func_00000120"]


def test_jump_table_target_is_not_a_function():
    rows = [
        "jr $v0",
        " nop",
        "jr $ra",
        " nop",
        "jlabel .L00000110",
        "li $v0, 0x1",
        "jr $ra",
        " nop",
    ]
    assert label_inner_functions(text_section(["glabel func_00000100", *rows]))[1] == []


def test_code_a_branch_crosses_into_is_not_a_function():
    sec = text_section(
        ["glabel func_00000100", "beqz $a0, .L00000114", " nop", "jr $ra", " nop"]
        + ["addiu $sp, $sp, -0x20", "  .L00000114:", "jr $ra", " nop"]
    )
    assert label_inner_functions(sec)[1] == []


def test_named_start_counts_even_after_a_jump_table():
    rows = ["glabel func_00000100", "jr $v0", " nop", "jr $ra", " nop", "addiu $sp, $sp, -0x20"]
    assert label_inner_functions(text_section(rows), {0x110})[1] == ["func_00000110"]


def test_code_after_a_jump_table_is_not_a_function():
    sec = text_section(
        ["glabel func_00000100", "jr $v0", " nop", "jr $ra", " nop", "addiu $sp, $sp, -0x20"]
    )
    assert label_inner_functions(sec)[1] == []


def test_existing_function_label_is_kept():
    sec = text_section(EPILOGUE + ["glabel func_0000010C", "addiu $sp, $sp, -0x20"])
    assert label_inner_functions(sec)[1] == []
