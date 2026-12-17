import pytest

from tools import sweep

SOURCE = """static int other(int x) { return x; }

int f(int *p, int n)
{
    int i;
    int total = 0;
    char *s = "{";

    for (i = 0; i < n; i++) {
        total += p[i];
    }
    return /*@{*/ total /*@| total + 0 @| (int)total @}*/;
}
"""


def test_function_body_skips_braces_in_strings_and_comments():
    start, end = sweep.function_body(SOURCE, "f")
    assert SOURCE[start:end].rstrip().endswith("total @}*/;")
    with pytest.raises(ValueError):
        sweep.function_body(SOURCE, "missing")


def test_markers_list_alternatives_and_default_to_the_first():
    assert sweep.markers(SOURCE) == [[" total ", " total + 0 ", " (int)total "]]
    assert "return  (int)total ;" in sweep.choose_markers(SOURCE, (2,))


def test_pin_rewrites_the_variables_own_declaration():
    body = "\n    int i;\n    int total = 0;\n"
    assert 'register int total asm("$16") = 0;' in sweep.pin(body, "total", "$16")
    assert 'register int i asm("$2");' in sweep.pin(body, "i", "$2")
    with pytest.raises(ValueError):
        sweep.pin(body, "missing", "$2")


def test_declaration_order_and_barriers():
    start, end = sweep.function_body(SOURCE, "f")
    body = SOURCE[start:end]
    decls, _ = sweep.leading_declarations(body)
    assert [d.strip() for d in decls] == ["int i;", "int total = 0;", 'char *s = "{";']
    swapped = sweep.reorder_declarations(body, (1, 0, 2))
    assert swapped.index("int total") < swapped.index("int i;")
    lines = sweep.statement_lines(body)
    assert len(lines) == 2  # the loop body and the return
    with_barrier = sweep.add_barrier(body, lines[0])
    assert '        total += p[i];\n        __asm__ volatile("");' in with_barrier


def test_variants_cover_every_combination_unchanged_first():
    found = list(sweep.Variants(SOURCE, "f", ["i"], ["$16", "$17"], True, True))
    assert found[0].label == "unchanged"
    # 3 marker choices x 6 orders x 3 pin choices x 3 barrier choices
    assert len(found) == 3 * 6 * 3 * 3
    assert len(set(found)) == len(found)
    rendered = {sweep.render(SOURCE, "f", v) for v in found}
    assert len(rendered) == len(found)
    assert sweep.render(SOURCE, "f", found[0]) == sweep.choose_markers(SOURCE, (0,))


def test_sample_keeps_the_unchanged_source():
    found = list(sweep.Variants(SOURCE, "f", ["i"], sweep.DEFAULT_REGISTERS, True, True))
    picked = sweep.sample(found, 20)
    assert len(picked) == 20 and picked[0] == found[0]
    assert sweep.sample(found, 20) == picked
    assert sweep.sample(list(found)[:5], 20) == list(found)[:5]


def test_dry_run_lists_variants(tmp_path, capsys):
    c = tmp_path / "f.c"
    c.write_text(SOURCE, encoding="utf-8")
    assert sweep.main([str(c), "f", "--barriers", "--dry-run"]) == 0
    lines = capsys.readouterr().out.splitlines()
    assert lines[:3] == ["unchanged", "barrier after statement 0", "barrier after statement 1"]
    assert lines[3] == "markers 1" and len(lines) == 9


def test_declaration_orders_stay_small_for_many_declarations():
    assert len(sweep.declaration_orders(3)) == 6
    orders = sweep.declaration_orders(14)
    assert orders[0] == tuple(range(14))
    assert len(orders) == len(set(orders))
    assert len(orders) < 14 * 14
    assert all(sorted(o) == list(range(14)) for o in orders)
    assert (1, 0, *range(2, 14)) in orders


def test_huge_variant_spaces_are_sampled_without_being_built():
    pins = ["i", "total", "s"] * 4
    found = sweep.Variants(SOURCE, "f", pins, sweep.DEFAULT_REGISTERS, True, True)
    assert len(found) > 10**9
    assert len(sweep.sample(found, 20)) == 20
