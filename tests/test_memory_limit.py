import subprocess
import sys
from pathlib import Path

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
