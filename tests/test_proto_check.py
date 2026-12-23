"""tools/proto_check.py on synthetic C."""

import pytest

from tools import proto_check

pytestmark = pytest.mark.skipif(proto_check.find_clang() is None, reason="needs clang")

DEFINITIONS = """
void ordered(float x, int *p) {}
int fewer(int a, int b) { return a; }
float ratio(int a) { return 1.0f; }
void wide(long long a, long long b) {}
void nothing(void) {}
void fine(int *p, float x) {}
"""

CALLS = """
typedef void (*Reordered)(int *, float);
extern void ordered(float, int *);
extern int fewer();
extern void ratio(int);
extern void wide(int, long long);
extern int nothing(void);
extern void fine(int *, float);
extern void gone(int);

int caller(int *p)
{
    ((Reordered)ordered)(p, 1.0f);
    fewer(1);
    ratio(1);
    wide(1, 2);
    gone(1);
    fine(p, 1.0f);
    ((int (*)(int *, float, int))fine)(p, 1.0f, 3); /* extra arguments are ignored */
    return nothing();
}
"""

OTHER = """
extern void gone(float);
void other(void) { gone(1.0f); }
"""


def test_mismatches(tmp_path):
    clang = proto_check.find_clang()
    irs = {}
    for name, source in (("a.c", DEFINITIONS), ("b.c", CALLS), ("c.c", OTHER)):
        path = tmp_path / name
        path.write_text(source)
        irs[name], error = proto_check.compile_ir(clang, path)
        assert error is None, error
    lines = proto_check.check(irs)
    found = {line.split(":")[0]: line.split(": ")[1] for line in lines}
    assert found == {
        "ordered": "argument order",
        "fewer": "missing arguments",
        "ratio": "return type",
        "wide": "argument types",
        "nothing": "return type",
        "gone": "declared differently, no definition",
    }


def test_mixed_pointer_calls(tmp_path):
    source = """
    void mixed(void (*f)(int, float)) { f(1, 1.0f); }
    void ints(void (*f)(int, int)) { f(1, 2); }
    """
    path = tmp_path / "a.c"
    path.write_text(source)
    ir, error = proto_check.compile_ir(proto_check.find_clang(), path)
    assert error is None, error
    assert proto_check.mixed_pointer_calls(ir) == ["mixed"]


def test_ignored_results_are_fine():
    assert proto_check.problem(("void", ()), ("int", ()), read=False) is None
    assert proto_check.problem(("float", ()), ("void", ()), read=False) == "return type"


def test_byval_declaration_overrides_a_pointer_cast():
    ir = """
declare void @f(ptr noundef byval(%struct.S) align 4)
define void @g(ptr %0) {
  call void @f(ptr noundef %0)
}
"""
    assert proto_check.byval_overrides(ir) == ["f"]
