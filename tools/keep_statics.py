"""A compiler launcher for the port's optimized Game code: what the optimizer
must not assume about it.

Game code reaches many of its statics only by their address names (``D_0000C5F0``
for ``T_0000C5F0``), which the port's link resolves (tools/port_link.py). The
optimizer can't see that use and drops them. It also takes a 16-byte value to
be 16-byte aligned, which Game code's pointers don't promise, and reads it with
instructions that fault otherwise. So a file is compiled in two steps: to LLVM IR
without the optimizer, then, with its static functions listed in ``llvm.used``
and no load or store claiming more than 4-byte alignment, to the object.

    keep_statics.py <compiler> <arguments...> -o <object> -c <file.c>
"""

from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

STATIC = re.compile(r'^define internal [^@]*@("[^"]+"|[\w.$]+)\(', re.MULTILINE)
ALIGNED = re.compile(r"^(\s+(?:%[\w.]+ = load|store)\b.*, align )(?:16|8)\b", re.MULTILINE)
# Options that write the dependency file, which only the first step does.
DEPENDENCY = {"-MD": 0, "-MMD": 0, "-MF": 1, "-MT": 1, "-MQ": 1}


def keep(ir: str) -> str:
    """`ir` with every static function marked used, and loads and stores
    claiming no more than 4-byte alignment."""
    ir = ALIGNED.sub(r"\g<1>4", ir)
    names = STATIC.findall(ir)
    if not names:
        return ir
    listed = ", ".join(f"ptr @{n}" for n in names)
    return ir + (
        f"\n@llvm.used = appending global [{len(names)} x ptr] [{listed}], "
        'section "llvm.metadata"\n'
    )


def steps(command: list[str], ir: str) -> tuple[list[str], list[str]]:
    """The two commands that do `command`'s work through the file `ir`."""
    first = list(command)
    first[first.index("-o") + 1] = ir
    first[first.index("-c")] = "-S"
    first += ["-emit-llvm", "-Xclang", "-disable-llvm-passes"]
    second, skip = [], 0
    for argument in command:
        if skip:
            skip -= 1
        elif argument in DEPENDENCY:
            skip = DEPENDENCY[argument]
        else:
            second.append(argument)
    second[second.index("-c") + 1] = ir
    return first, second


def main(argv: list[str]) -> int:
    ir = argv[argv.index("-o") + 1] + ".ll"
    first, second = steps(argv, ir)
    status = subprocess.run(first).returncode
    if status:
        return status
    path = Path(ir)
    path.write_text(keep(path.read_text(encoding="utf-8")), encoding="utf-8", newline="\n")
    return subprocess.run(second).returncode


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
