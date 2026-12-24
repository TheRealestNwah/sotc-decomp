import struct

from test_xff2 import make_module

from tools.module_data import section_bases
from tools.port_link import (
    aliases,
    c_names,
    clashes,
    coff_calls,
    coff_statics,
    externalize,
    import_block,
    module_names,
    read_nm,
    same_address,
    signatures,
    stubs,
)
from tools.xff2 import write


def test_read_nm_splits_external_symbols():
    output = """
a.obj:
         U _missing
00000000 T _defined
00000000 t _local
00000010 B _block
         w _weak
00000000 a @feat.00
"""
    defined, undefined = read_nm(output)
    assert defined == {"_defined", "_block"}
    assert undefined == {"_missing", "_weak"}


def test_asm_labels_are_aliased_to_the_c_name():
    assert c_names({"_a", "b"}, "_") == ({"a"}, {"b"})
    lines = aliases({"used"}, {"made"}, "_")
    assert '/alternatename:used=_used"' in lines[0]
    assert '/alternatename:_made=made"' in lines[1]


def test_stubs_declare_each_name_once_and_resolve_it():
    c = stubs(["stub"], ["B_1"], ["B_1", "D_2", "real", "stub"], {"B_1", "D_2"}, ["real"])
    assert 'port_unimplemented("stub")' in c
    assert "unsigned char B_1[16];" in c
    assert "extern unsigned char D_2[];" in c
    assert "extern void real(void);" in c
    assert "extern void stub(void);" not in c
    assert '{"real", (const void *)real},' in c


def coff(symbols, relocations):
    """A COFF object with one section; symbols are (name, storage class, type)."""
    relocs = b"".join(struct.pack("<IIH", 0, index, kind) for index, kind in relocations)
    header = struct.pack("<HHIIIHH", 0x14C, 1, 0, 60 + len(relocs), len(symbols), 0, 0)
    section = struct.pack("<8sIIIIIIHHI", b".text", 0, 0, 0, 0, 60, 0, len(relocations), 0, 0)
    table = b"".join(
        struct.pack("<8sIhHBB", name.encode(), 0, 1, kind, storage, 0)
        for name, storage, kind in symbols
    )
    return header + section + relocs + table


def test_coff_statics_and_calls(tmp_path):
    data = coff([("_local", 3, 0x20), ("_var", 3, 0), ("_far", 2, 0x20)], [(2, 0x14), (1, 6)])
    assert list(coff_statics(data)) == ["_local"]
    assert coff_calls(data) == {"_far"}
    path = tmp_path / "a.obj"
    path.write_bytes(data)
    externalize(path, {"_local"})
    assert coff_statics(path.read_bytes()) == {}


def test_signatures_come_from_the_definitions():
    ir = """
define dso_local void @f(ptr noundef %0, float noundef %1, i64 noundef %2) #0 {
  store ptr @s, ptr %0
}
define internal i32 @s(float noundef %0) #0 {
}
define internal void @unused() #0 {
}
"""
    assert signatures([ir]) == ({"f": "v:ifl", "s": "i:f", "unused": "v:"}, {"s"})


def test_address_names_stand_for_the_same_address():
    assert same_address("D_0000C5A0", {"T_0000C5A0"}) == "T_0000C5A0"
    assert same_address("D_0000C5A0", set()) is None


def test_each_import_gets_the_middle_of_a_slot():
    asm = import_block(["SH_A", "SH_B"], "_")
    assert ".set _SH_B, _port_imports + 0x1800" in asm
    assert ".zero 0x2000" in asm


def test_names_defined_outside_a_module_clash_with_its_data():
    module = make_module()
    xff = write(module)
    name = f"B_{section_bases(xff)[module.index_of('.bss')] + 8:08X}"
    assert clashes("TEST", xff, {name, "unrelated"}) == [name]


def test_address_names_bind_only_where_the_module_uses_them():
    used = {"D_0007DBA0", "B_00001000", "gcGlobalVar"}
    assert module_names(used, {"B_00001000"}) == {"B_00001000", "gcGlobalVar"}
