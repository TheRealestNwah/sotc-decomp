from tools.port_compile import failures

OUTPUT = """\
[1/3] Building C object CMakeFiles/sotc_game.dir/C_/repo/src/xff/KERNEL/a.c.obj
FAILED: [code=1] CMakeFiles/sotc_game.dir/C_/repo/src/xff/KERNEL/a.c.obj
clang -c C:\\repo\\src\\xff\\KERNEL\\a.c
C:\\repo\\src\\xff\\KERNEL\\a.c:3:5: error: unknown register name 'vf1' in asm
C:\\repo\\src\\xff\\KERNEL\\a.c:4:5: error: second
FAILED: CMakeFiles/sotc_game.dir/repo/src/xff/MANAGER/b.c.o
clang -c /repo/src/xff/MANAGER/b.c
/repo/include/x.h:1:1: fatal error: 'y.h' file not found
ninja: build stopped: cannot make progress due to previous errors.
"""


def test_failures():
    assert failures(OUTPUT) == {
        ("KERNEL", "a.c"): "unknown register name 'vf1' in asm",
        ("MANAGER", "b.c"): "'y.h' file not found",
    }
