from tools.port_link import aliases, c_names, read_nm, stubs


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
