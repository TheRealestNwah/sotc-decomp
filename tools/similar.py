"""Find Matched functions whose code looks like a given function's.

    python tools/similar.py func_00012345 --module GAMECORE --show 1

Compares the target's instruction mnemonics (from asm/xff/<MODULE>/text.s)
with every function already Matched in C, in all three Game modules, and
lists the closest by difflib similarity, with the C file that holds each.
`--show N` prints the C of the N best, a starting point for the target (the
same idea as Snowboard Kids 2's find_similar_functions.py; see
docs/research/faster-matching.md). Needs the split asm (`configure.py`).
"""

from __future__ import annotations

import argparse
import re
import sys
from dataclasses import dataclass
from difflib import SequenceMatcher
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
from tools.progress import DEFINITION_RE, strip_nonmatching  # noqa: E402

MODULES = ("KERNEL", "MANAGER", "GAMECORE")
START_RE = re.compile(r"^\s*(?:glabel|alabel)\s+(\S+)")
END_RE = re.compile(r"^\s*end\w*label\s+(\S+)")
INSN_RE = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]+ [0-9A-F]{8} \*/\s+(\S+)")


def mnemonics(asm_text: str) -> dict[str, list[str]]:
    """Each function's mnemonics, from its label to its endlabel."""
    out: dict[str, list[str]] = {}
    current: list[str] | None = None
    name = None
    for line in asm_text.splitlines():
        if m := START_RE.match(line):
            if current is None:
                name, current = m.group(1), []
        elif m := END_RE.match(line):
            if current is not None and m.group(1) == name:
                out[name] = current
                current = None
        elif current is not None and (m := INSN_RE.match(line)):
            current.append(m.group(1))
    return out


def matched_functions(src_dir: Path) -> dict[str, Path]:
    """Functions defined in matching C (parked attempts left out), and their files."""
    found: dict[str, Path] = {}
    for c_file in sorted(src_dir.glob("*.c")):
        source = strip_nonmatching(c_file.read_text(encoding="latin-1"))
        for name in DEFINITION_RE.findall(source):
            found.setdefault(name, c_file)
    return found


def similarity(a: list[str], b: list[str]) -> float:
    matcher = SequenceMatcher(None, a, b, autojunk=False)
    if matcher.real_quick_ratio() < 0.3 or matcher.quick_ratio() < 0.3:
        return 0.0
    return matcher.ratio()


@dataclass
class Candidate:
    score: float
    module: str
    name: str
    size: int
    file: Path


def rank(
    target: list[str],
    pool: dict[str, dict[str, list[str]]],
    matched: dict[str, dict[str, Path]],
    exclude: tuple[str, str] | None = None,
) -> list[Candidate]:
    """Matched functions by similarity to `target`, best first."""
    out = []
    for module, functions in pool.items():
        for name, file in matched.get(module, {}).items():
            code = functions.get(name)
            if code is None or (module, name) == exclude:
                continue
            score = similarity(target, code)
            if score > 0:
                out.append(Candidate(score, module, name, len(code), file))
    out.sort(key=lambda c: (-c.score, c.module, c.name))
    return out


def definition(source: str, name: str) -> str:
    """The text of `name`'s definition in a C file."""
    from tools.sweep import function_body

    _, end = function_body(source, name)
    m = re.search(rf"^\w[^\n;]*\b{re.escape(name)}\s*\(", source, re.M)
    return source[m.start() : end + 1]


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawTextHelpFormatter
    )
    parser.add_argument("function")
    parser.add_argument("--module", default="GAMECORE", choices=MODULES)
    parser.add_argument(
        "--modules", nargs="+", default=list(MODULES), choices=MODULES, help="where to look"
    )
    parser.add_argument("--top", type=int, default=10)
    parser.add_argument(
        "--show", type=int, default=0, metavar="N", help="print the C of the N best"
    )
    parser.add_argument("--asm", type=Path, default=ROOT / "asm/xff")
    parser.add_argument("--src", type=Path, default=ROOT / "src/xff")
    args = parser.parse_args(argv)

    pool = {
        m: mnemonics((args.asm / m / "text.s").read_text(encoding="latin-1"))
        for m in dict.fromkeys([args.module, *args.modules])
    }
    target = pool[args.module].get(args.function)
    if target is None:
        print(f"{args.function}: not in {args.asm / args.module / 'text.s'}", file=sys.stderr)
        return 1
    matched = {m: matched_functions(args.src / m) for m in args.modules}
    results = rank(
        target, {m: pool[m] for m in args.modules}, matched, (args.module, args.function)
    )
    print(f"{args.function} ({args.module}): {len(target)} instructions")
    for c in results[: args.top]:
        rel = c.file.relative_to(ROOT) if c.file.is_relative_to(ROOT) else c.file
        print(f"{c.score:6.3f}  {c.module:8} {c.name:40} {c.size:5}  {rel.as_posix()}")
    for c in results[: args.show]:
        source = strip_nonmatching(c.file.read_text(encoding="latin-1"))
        print(f"\n/* {c.module} {c.name}, similarity {c.score:.3f}, from {c.file.name} */")
        print(definition(source, c.name))
    return 0


if __name__ == "__main__":
    sys.exit(main())
