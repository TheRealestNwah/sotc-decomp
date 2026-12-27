"""The port links by C name, so an `extern` can't reach a static renamed with `__asm__`."""

import re
from pathlib import Path

SRC = Path(__file__).resolve().parents[1] / "src"
ALIAS = re.compile(r'^\s*static\b[^;=]*__asm__\("(\w+)"\)', re.MULTILINE)
# Placeholder names (D_0017B0EC, func_000C5468) are what tools/port_link.py does resolve.
PLACEHOLDER = re.compile(r"^(?:D|T|B|RO|func)_[0-9A-Fa-f]{8}$")


def test_no_extern_reaches_a_renamed_static_on_the_port():
    bad = []
    for path in SRC.rglob("*.c"):
        text = path.read_text(encoding="latin-1")
        for name in ALIAS.findall(text):
            externed = re.search(rf"^\s*extern\b[^;()]*\b{name}\b[^;()]*;", text, re.MULTILINE)
            redirected = re.search(rf"^#define {name}\b", text, re.MULTILINE)
            if externed and not redirected and not PLACEHOLDER.match(name):
                bad.append(f"{path.name}: {name}")
    assert not bad
