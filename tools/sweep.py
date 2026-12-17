"""Compile many hand-tuning variants of one function and rank them.

    python tools/sweep.py src/xff/GAMECORE/foo.c func_00012345 --module GAMECORE \\
        --pin i --pin p --barriers --decl-order

The tricks that close the last few diffs of a Parked attempt (register pins,
`asm` barriers, declaration order, statement order, union stores; see
docs/research/faster-matching.md) are usually tried one edit at a time. This
script builds every combination of the variants asked for, compiles them with
the build's compiler and flags, and scores each against the Original with the
same rule as the splice step (`tools/functions.py`).

Variants come from:

- `--pin VAR`: tries `register <type> VAR asm("$N")` for each register in
  `--registers` (default $2-$25), and leaving VAR alone. VAR must have its own
  declaration statement in the function (`int i;` or `int i = x;`).
- `--barriers`: tries `__asm__ volatile("");` after each statement line of the
  function body, one at a time, and no barrier.
- `--decl-order`: every order of the declarations at the top of the body (past 7
  declarations, every move of one declaration to another position instead).
- Choice markers in the C, for anything else (statement order, a union store,
  a cast): `/*@{*/ first /*@| second @| third @}*/`. The file still compiles
  as written, with the first alternative.

The target's parked attempt is switched on (as for the permuter). When there
are more combinations than `--limit`, a fixed-seed random sample is compiled,
always including the unchanged source. The best variant is written to
build/sweep/<function>/best.c. Game modules only.
"""

from __future__ import annotations

import argparse
import itertools
import math
import random
import re
import sys
import threading
from collections.abc import Sequence
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

DEFAULT_REGISTERS = [f"${n}" for n in range(2, 26)]
MARKER_RE = re.compile(r"/\*@\{\*/(.*?)/\*@\|(.*?)@\}\*/", re.S)
DECLARATION_RE = re.compile(
    r"^\s*(?:(?:const|volatile|unsigned|signed|struct|union|enum|static)\s+)*"
    r"[A-Za-z_]\w*[\s*]+[A-Za-z_]\w*(?:\[[^\]]*\])?\s*(?:=[^;]*)?;\s*$"
)


def function_body(source: str, name: str) -> tuple[int, int]:
    """(start, end) of `name`'s body, between its outer braces (exclusive)."""
    m = re.search(rf"^\w[^\n;]*\b{re.escape(name)}\s*\([^;{{]*\)\s*\{{", source, re.M)
    if not m:
        raise ValueError(f"no definition of {name}")
    depth, i = 1, m.end()
    while i < len(source):
        c = source[i]
        if source.startswith("/*", i):
            i = source.index("*/", i + 2) + 2
            continue
        if source.startswith("//", i):
            i = source.find("\n", i)
            continue
        if c in "\"'":
            j = i + 1
            while source[j] != c:
                j += 2 if source[j] == "\\" else 1
            i = j + 1
            continue
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return m.end(), i
        i += 1
    raise ValueError(f"unbalanced braces in {name}")


def markers(source: str) -> list[list[str]]:
    """The alternatives of each choice marker, in order."""
    return [[m.group(1), *m.group(2).split("@|")] for m in MARKER_RE.finditer(source)]


def choose_markers(source: str, choices: tuple[int, ...]) -> str:
    picks = iter(choices)

    def pick(m: re.Match) -> str:
        return [m.group(1), *m.group(2).split("@|")][next(picks)]

    return MARKER_RE.sub(pick, source)


def leading_declarations(body: str) -> tuple[list[str], int]:
    """The declaration lines at the top of a body and how many lines precede
    them (the rest of the brace line)."""
    lines = body.split("\n")
    first = 1 if not lines[0].strip() else 0
    decls = []
    for line in lines[first:]:
        if not DECLARATION_RE.match(line):
            break
        decls.append(line)
    return decls, first


def reorder_declarations(body: str, order: tuple[int, ...]) -> str:
    decls, first = leading_declarations(body)
    lines = body.split("\n")
    lines[first : first + len(decls)] = [decls[i] for i in order]
    return "\n".join(lines)


def pin(body: str, var: str, register: str) -> str:
    """`body` with `var`'s own declaration statement bound to `register`."""
    decl = re.compile(
        rf"^(\s*)((?:register\s+)?)([A-Za-z_][\w\s*]*?[\s*])({re.escape(var)})(\s*(?:=[^;]*)?;)",
        re.M,
    )
    m = decl.search(body)
    if not m:
        raise ValueError(f"no declaration statement for {var}")
    indent, _, type_, name, rest = m.groups()
    text = f'{indent}register {type_.strip()} {name} asm("{register}"){rest}'
    return body[: m.start()] + text + body[m.end() :]


def statement_lines(body: str) -> list[int]:
    """Indices of body lines that end a statement (where a barrier can go)."""
    decls, first = leading_declarations(body)
    return [
        i
        for i, line in enumerate(body.split("\n"))
        if i >= first + len(decls) and line.rstrip().endswith(";")
    ]


def add_barrier(body: str, line: int) -> str:
    lines = body.split("\n")
    indent = re.match(r"\s*", lines[line]).group(0)
    lines.insert(line + 1, f'{indent}__asm__ volatile("");')
    return "\n".join(lines)


@dataclass(frozen=True)
class Variant:
    markers: tuple[int, ...] = ()
    order: tuple[int, ...] | None = None
    pins: tuple[tuple[str, str], ...] = ()
    barrier: int | None = None
    label: str = field(default="unchanged", compare=False)


MAX_FULL_ORDERS = 5040  # 7 declarations


def declaration_orders(n: int) -> list[tuple[int, ...]]:
    """Every order of `n` declarations, or, past 7 of them (whose permutations
    would not fit in memory), the original order plus every way of moving one
    declaration to another position."""
    if math.factorial(n) <= MAX_FULL_ORDERS:
        return list(itertools.permutations(range(n)))
    orders = [tuple(range(n))]
    seen = set(orders)
    for i in range(n):
        for j in range(n):
            rest = [k for k in range(n) if k != i]
            rest.insert(j, i)
            order = tuple(rest)
            if order not in seen:
                seen.add(order)
                orders.append(order)
    return orders


class Variants(Sequence):
    """Every combination, the unchanged source first. Built one at a time: with
    barriers and several pins there are far too many to hold in memory."""

    def __init__(
        self,
        source: str,
        name: str,
        pins: list[str],
        registers: list[str],
        barriers: bool,
        decl_order: bool,
    ) -> None:
        base = choose_markers(source, tuple(0 for _ in markers(source)))
        start, end = function_body(base, name)
        body = base[start:end]
        self._pins = pins
        self._markers = len(markers(source))
        decls, _ = leading_declarations(body)
        self._axes = [
            *[range(len(alts)) for alts in markers(source)],
            declaration_orders(len(decls)) if decl_order else [None],
            *[[None, *registers] for _ in pins],
            [None, *range(len(statement_lines(body)))] if barriers else [None],
        ]

    def __len__(self) -> int:
        return math.prod(len(axis) for axis in self._axes)

    def __getitem__(self, index: int) -> Variant:
        if not 0 <= index < len(self):
            raise IndexError(index)
        values = []
        for axis in reversed(self._axes):
            index, digit = divmod(index, len(axis))
            values.append(axis[digit])
        values.reverse()
        m, order = tuple(values[: self._markers]), values[self._markers]
        regs, barrier = values[self._markers + 1 : -1], values[-1]
        chosen = tuple((v, r) for v, r in zip(self._pins, regs, strict=True) if r is not None)
        if order is not None and list(order) == sorted(order):
            order = None
        parts = []
        if any(m):
            parts.append("markers " + ",".join(str(c) for c in m))
        if order is not None:
            parts.append("decls " + ",".join(str(i) for i in order))
        parts += [f"{v}->{r}" for v, r in chosen]
        if barrier is not None:
            parts.append(f"barrier after statement {barrier}")
        return Variant(m, order, chosen, barrier, "; ".join(parts) or "unchanged")


def render(source: str, name: str, variant: Variant) -> str:
    text = choose_markers(source, variant.markers or tuple(0 for _ in markers(source)))
    start, end = function_body(text, name)
    body = text[start:end]
    if variant.order is not None:
        body = reorder_declarations(body, variant.order)
    for var, register in variant.pins:
        body = pin(body, var, register)
    if variant.barrier is not None:
        lines = statement_lines(body)
        if variant.barrier >= len(lines):
            raise ValueError("barrier position past the last statement")
        body = add_barrier(body, lines[variant.barrier])
    return text[:start] + body + text[end:]


def sample(all_variants: Sequence[Variant], limit: int) -> list[Variant]:
    """At most `limit` variants, always keeping the first (unchanged) one."""
    if len(all_variants) <= limit:
        return list(all_variants)
    rest = random.Random(0).sample(range(1, len(all_variants)), limit - 1)
    return [all_variants[i] for i in [0, *rest]]


class ThreadServers:
    """One tools/wsl_exec_server.py per compile thread."""

    def __init__(self) -> None:
        self._local = threading.local()
        self._all = []
        self._lock = threading.Lock()

    def __call__(self, argv: list[str]):
        from tools.permute import WslServer

        server = getattr(self._local, "server", None)
        if server is None:
            server = self._local.server = WslServer()
            with self._lock:
                self._all.append(server)
        return server(argv)

    def close(self) -> None:
        for server in self._all:
            server.close()


def score(target, built) -> int:
    """Differing words (unchecked section-relative targets don't count)."""
    from tools.functions import compare

    return sum(m.verified for m in compare(target, built))


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawTextHelpFormatter
    )
    parser.add_argument("source", type=Path)
    parser.add_argument("function")
    parser.add_argument("--module", default="GAMECORE", choices=["KERNEL", "MANAGER", "GAMECORE"])
    parser.add_argument("--pin", action="append", default=[], metavar="VAR")
    parser.add_argument("--registers", nargs="+", default=DEFAULT_REGISTERS)
    parser.add_argument("--barriers", action="store_true")
    parser.add_argument("--decl-order", action="store_true")
    parser.add_argument("--limit", type=int, default=300, help="most variants to compile")
    parser.add_argument("-j", "--jobs", type=int, default=2)
    parser.add_argument("--top", type=int, default=10, help="how many results to print")
    parser.add_argument("--dry-run", action="store_true", help="list the variants only")
    args = parser.parse_args(argv)
    from tools.memory_limit import limit_memory

    limit_memory()

    from tools.permute import only_target

    source = only_target(args.source.read_text(encoding="utf-8"), args.function)
    chosen = sample(
        Variants(source, args.function, args.pin, args.registers, args.barriers, args.decl_order),
        args.limit,
    )
    if args.dry_run:
        for v in chosen:
            print(v.label)
        return 0

    from elftools.elf.elffile import ELFFile

    from tools import ee_cc
    from tools.functions import function, functions, open_module

    flags = ee_cc.source_cflags(args.source)
    compiler = ee_cc.DEFAULT_COMPILERS / ee_cc.COMPILER
    original = open_module(args.module, ROOT / "iso")
    work = ROOT / "build/sweep" / args.function
    work.mkdir(parents=True, exist_ok=True)
    servers = ThreadServers()
    ee_cc.wsl_runner = servers

    def run(item: tuple[int, Variant]) -> tuple[int | None, Variant, str]:
        i, variant = item
        try:
            text = render(source, args.function, variant)
        except ValueError:
            return None, variant, ""
        c_file, o_file = work / f"v{i}.c", work / f"v{i}.o"
        c_file.write_text(text, encoding="utf-8")
        error = ee_cc.build(c_file, o_file, compiler, flags)
        result = None
        if not error:
            with o_file.open("rb") as f:
                built = functions(ELFFile(f)).get(args.function)
            if built is not None:
                target = function(original, args.function, 4 * len(built.words))
                result = score(target, built)
        c_file.unlink(missing_ok=True)
        o_file.unlink(missing_ok=True)
        return result, variant, text

    print(f"{args.function}: compiling {len(chosen)} variants", file=sys.stderr)
    results = []
    try:
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            for n, (diffs, variant, text) in enumerate(pool.map(run, enumerate(chosen)), 1):
                if diffs is not None:
                    results.append((diffs, n, variant, text))
                if n % 25 == 0:
                    best = min((r[0] for r in results), default=None)
                    print(f"  {n}/{len(chosen)}, best {best}", file=sys.stderr)
    finally:
        servers.close()
        ee_cc.wsl_runner = None
    if not results:
        print("no variant compiled")
        return 1
    results.sort(key=lambda r: (r[0], r[1]))
    baseline = next((r[0] for r in results if r[2] == chosen[0]), None)
    print(f"unchanged: {baseline if baseline is not None else 'error'} diffs")
    if len(results) < len(chosen):
        print(f"{len(chosen) - len(results)} variants didn't compile")
    for diffs, _, variant, _ in results[: args.top]:
        print(f"{diffs:5}  {variant.label}")
    best = work / "best.c"
    best.write_text(results[0][3], encoding="utf-8")
    print(f"best ({results[0][0]} diffs): {best}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
