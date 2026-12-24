import re

from test_xff2 import make_module

from tools.module_data import generate
from tools.xff2 import parse, write


def test_binds_names_and_relocations():
    # The synthetic module has one data word relocated against its .text.
    module = make_module()
    xff = write(module)
    asm, c = generate("TEST", xff, {"D_00000000", "unrelated"})
    assert ".zero 0x4" in asm and ".zero 0x40" in asm  # .data and .bss blocks
    assert '"TEST.XFF"' in c
    assert re.search(r"static const char \*const functions\[\] = \{\n    \"func_[0-9A-F]{8}\",", c)
    assert "{0, 0xffff, 0x0, 0x0}," in c


def test_placeholder_name_points_into_its_section():
    module = make_module()
    xff = write(module)
    from tools.module_data import section_bases

    index = module.index_of(".bss")
    name = f"B_{section_bases(xff)[index] + 8:08X}"
    asm, _ = generate("TEST", xff, {name})
    assert f".set {name}, module_TEST_1 + 0x8" in asm
    name = f"D_STR_{section_bases(xff)[index] + 12:08X}"
    asm, _ = generate("TEST", xff, {name})
    assert f".set {name}, module_TEST_1 + 0xc" in asm


def test_symbol_prefix_for_32_bit_windows():
    module = make_module()
    asm, c = generate("TEST", write(module), {"D_00000000"}, "_")
    assert "_module_TEST_0:" in asm and '"@feat.00"' in asm
    assert "extern unsigned char module_TEST_0[];" in c  # C names stay bare


def test_ps2_only_floats_are_listed_for_clamping():
    from tools.module_data import section_bases

    module = make_module()
    xff = bytearray(write(module))
    index = module.index_of(".data")
    data = parse(bytes(xff)).sections[index]
    xff[data.offset : data.offset + 4] = b"\xff\xff\xff\xff"
    name = f"D_{section_bases(bytes(xff))[index]:08X}"
    _, c = generate("TEST", bytes(xff), {name}, floats={name})
    assert "{0, 0xfffe, 0x0, 0x0}," in c
