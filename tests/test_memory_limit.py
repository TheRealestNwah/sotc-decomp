import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent

# In a child, and in its child: the limit must not land on pytest itself.
ALLOCATE = """
try:
    bytearray(1 << 30)
    print("allocated")
except MemoryError:
    print("refused")
"""
SCRIPT = f"""
import subprocess, sys
from tools.memory_limit import limit_memory
limit_memory(512 << 20)
{ALLOCATE}
sys.stdout.flush()
subprocess.run([sys.executable, "-c", {ALLOCATE!r}], check=True)
"""


def test_limit_stops_this_process_and_its_children():
    out = subprocess.run(
        [sys.executable, "-c", SCRIPT], cwd=ROOT, capture_output=True, text=True, check=True
    )
    assert out.stdout.split() == ["refused", "refused"], out.stderr


ORPHAN = """
import subprocess, sys, time
from tools.memory_limit import limit_memory
limit_memory()
child = subprocess.Popen([sys.executable, "-c", "import time; time.sleep(60)"])
print(child.pid, flush=True)
time.sleep(60)
"""


@pytest.mark.skipif(sys.platform != "win32", reason="the job object is Windows only")
def test_killing_the_limited_process_ends_its_children():
    import ctypes

    kernel32 = ctypes.WinDLL("kernel32")
    kernel32.OpenProcess.restype = ctypes.c_void_p
    kernel32.WaitForSingleObject.argtypes = [ctypes.c_void_p, ctypes.c_uint32]
    kernel32.CloseHandle.argtypes = [ctypes.c_void_p]
    # The interpreter itself: a venv's python.exe is a launcher that already ends its
    # own child when killed, which would hide the case.
    python = getattr(sys, "_base_executable", sys.executable)
    parent = subprocess.Popen(
        [python, "-c", ORPHAN.replace("sys.executable", repr(python))],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        text=True,
    )
    pid = int(parent.stdout.readline())
    child = kernel32.OpenProcess(0x100000, False, pid)  # SYNCHRONIZE
    assert child, "child already gone"
    try:
        parent.kill()  # TerminateProcess, as a timeout does
        parent.wait()
        assert kernel32.WaitForSingleObject(child, 10_000) == 0, "child outlived its parent"
    finally:
        kernel32.CloseHandle(child)
        parent.stdout.close()
