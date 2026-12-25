"""The compiler launcher for the port's optimized Game code."""

from tools import keep_statics

IR = """\
define internal fastcc void @T_0000C5F0() {
  %1 = load <4 x float>, ptr %p, align 16
  store i64 %2, ptr %q, align 8
  %3 = alloca [4 x float], align 16
  ret void
}
define dso_local void @visible() {
  ret void
}
"""


def test_keep_marks_statics_used_and_relaxes_alignment():
    out = keep_statics.keep(IR)
    assert "@llvm.used = appending global [1 x ptr] [ptr @T_0000C5F0]" in out
    assert "load <4 x float>, ptr %p, align 4" in out
    assert "store i64 %2, ptr %q, align 4" in out
    # What the compiler lays out itself keeps its alignment.
    assert "alloca [4 x float], align 16" in out


def test_keep_without_statics_adds_nothing():
    assert "llvm.used" not in keep_statics.keep("define void @f() {\n}\n")


def test_steps_go_through_the_ir_file():
    command = ["clang", "-O2", "-MD", "-MF", "a.d", "-o", "a.obj", "-c", "a.c"]
    first, second = keep_statics.steps(command, "a.obj.ll")
    assert first == ["clang", "-O2", "-MD", "-MF", "a.d", "-o", "a.obj.ll", "-S", "a.c",
                     "-emit-llvm", "-Xclang", "-disable-llvm-passes"]  # fmt: skip
    assert second == ["clang", "-O2", "-o", "a.obj", "-c", "a.obj.ll"]
