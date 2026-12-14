"""Compile C with every candidate compiler and compare against original functions.

    python tools/try_compilers.py experiments/test.c --module GAMECORE
    python tools/try_compilers.py experiments/test.c --module GAMECORE --flags "-O2 -G0" "-O1 -G0"

Every function defined in the C file is compared with the function of the same
name in the original module, by the same rule the splice step uses
(tools/functions.py): words, relocation types and by-name targets must match.
A section-relative target depends on where the C file's statics and data land,
which only the splice step works out, so a function whose words all match but
which has such a reference prints MATCH? instead of MATCH. `ninja check`
confirms it.

    python tools/try_compilers.py src/loader/_putString.c --module LOADER --only ee-gcc2.96

`--module LOADER` compares against the Loader's Game code instead, read from
asm/cod/000000.s with the sizes in config/loader_functions.csv (as
`permute.py --module LOADER` does), and defaults to the Loader's -O2 -G8. The
Original's relocation targets there carry Placeholder names, so every relocated
word is checked for its type and the bits outside the field, and its target is
left to the splice step (MATCH?).

Compilers come from decomp.me's archive, extracted under --compilers (default
D:/Modding/compilers or $SOTC_COMPILERS). Windows builds (cc1.exe) run
directly; Linux builds run under WSL with a private 32-bit libc
($SOTC_I386_LIBS, default ~/i386libs/root/usr/lib/i386-linux-gnu inside WSL).
"""

from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import TYPE_CHECKING

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from tools.ee_asm import (
    FILL_DELAY_SLOTS,
    fix_moves,
    prepare_asm,
    split_asm_options,
)
from tools.ee_asm import (  # noqa: E402
    expand_indexed_loads as expand_indexed_loads,
)
from tools.ee_asm import (
    indexed_la_barriers as indexed_la_barriers,
)
from tools.ee_asm import (
    jump_barriers as jump_barriers,
)
from tools.ee_asm import (
    volatile_barriers as volatile_barriers,
)

if TYPE_CHECKING:
    from tools.functions import Function, Mismatch

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_COMPILERS = Path(os.environ.get("SOTC_COMPILERS", "D:/Modding/compilers"))
I386_LIBS = os.environ.get("SOTC_I386_LIBS", "~/i386libs/root/usr/lib/i386-linux-gnu")
ASSEMBLER = os.environ.get("SOTC_AS", "mips64r5900el-ps2-elf-as")
ASFLAGS = ["-EL", "-march=r5900", "-mabi=eabi", "-G", "0"]
DEFAULT_FLAGS = ["-O2 -G0", "-O1 -G0", "-O3 -G0", "-O2 -G8", "-Os -G0"]
LOADER_FLAGS = ["-O2 -G8"]


def wsl_path(path: Path) -> str:
    p = str(path).replace("\\", "/")
    if not re.match(r"[A-Za-z]:/", p):  # not already a Windows absolute path
        p = Path(path).resolve().as_posix()
    return f"/mnt/{p[0].lower()}{p[2:]}" if re.match(r"[A-Za-z]:/", p) else p


INCLUDE = ROOT / "include"
INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', re.M)

# Shell lines for the WSL pipelines: when $inc names the include directory, copy it
# next to in.c (old 32-bit programs can't read /mnt, see compile_c) and put -I first.
STAGE_INCLUDE = (
    'if [ -n "$inc" ]; then mkdir "$work/include"; cp -r "$inc"/. "$work/include/"; '
    'set -- "-I$work/include" "$@"; fi; '
)


def included_headers(source: Path, include_dir: Path = INCLUDE) -> list[Path]:
    """The headers in `include_dir` that `source` includes with `#include "name"`,
    followed through the headers themselves. Names resolve against `include_dir`
    only (the -I directory), never against the source's own folder."""
    found: list[Path] = []
    todo = [source]
    while todo:
        path = todo.pop()
        if not path.is_file():
            continue
        text = path.read_text(encoding="utf-8", errors="replace")
        for name in INCLUDE_RE.findall(text):
            header = include_dir / name
            if header.is_file() and header not in found:
                found.append(header)
                todo.append(header)
    return found


def include_dir_for(source: Path, include_dir: Path = INCLUDE) -> Path | None:
    """`include_dir` when `source` includes any header from it, else None, so a
    file without includes compiles exactly as before."""
    return include_dir if included_headers(source, include_dir) else None


def find_cc1(compiler_dir: Path) -> Path:
    for name in ("cc1", "cc1.exe"):
        found = sorted(compiler_dir.rglob(name))
        if found:
            return found[0]
    raise FileNotFoundError(f"no cc1 in {compiler_dir}")


def diagnostic_message(result: subprocess.CompletedProcess[str]) -> str:
    diagnostics = result.stderr.strip() or result.stdout.strip() or "no output"
    lines = diagnostics.splitlines()
    error = next(
        (
            line
            for line in lines
            if re.search(r"\berror(?=[:\s]|$)", line, re.I)
            and not re.search(r"\bwarning:", line, re.I)
        ),
        lines[-1],
    )
    return error[:200]


def compile_c(compiler_dir: Path, source: Path, flags: list[str], out: Path) -> str | None:
    """Returns an error message, or None on success."""
    cc1 = find_cc1(compiler_dir)
    include = include_dir_for(source)
    if cc1.suffix == ".exe":
        include_flags = [f"-I{include}"] if include else []
        cmd = [str(cc1), "-quiet", *include_flags, *flags, str(source), "-o", str(out)]
    else:
        # Old 32-bit programs can't stat files on Windows-mounted drives
        # ("Value too large for defined data type"), so work in WSL's /tmp.
        script = (
            f"ld=$(dirname {I386_LIBS})/ld-linux.so.2; "
            f'[ -e "$ld" ] || ld={I386_LIBS}/ld-linux.so.2; '
            'work=$(mktemp -d); cp "$1" "$work/in.c"; cc1="$0"; shift 2; '
            + STAGE_INCLUDE
            + f'"$ld" --library-path {I386_LIBS} "$cc1" -quiet "$@" '
            '"$work/in.c" -o "$work/out.s"; status=$?; '
            '[ -f "$work/out.s" ] && cp "$work/out.s" "$OUT"; rm -rf "$work"; exit $status'
        )
        inc = wsl_path(include) if include else ""
        cmd = ["wsl", "-e", "env", f"OUT={wsl_path(out)}", f"inc={inc}", "bash", "-c", script,
               wsl_path(cc1), wsl_path(source), wsl_path(out), *flags]  # fmt: skip
    result = subprocess.run(cmd, capture_output=True, text=True, errors="replace")
    if result.returncode != 0 or not out.exists() or out.stat().st_size == 0:
        return diagnostic_message(result)
    return None


def find_package_as(compiler_dir: Path) -> Path | None:
    found = sorted(compiler_dir.rglob("ee-as"))
    return found[0] if found else None


def assemble(
    asm: Path,
    obj: Path,
    package_as: Path | None = None,
    gp: int = 0,
    fill_delay_slots: bool = False,
) -> str | None:
    """Assemble with the compiler package's own (era-matching) ee-as when
    given; otherwise modern binutils, patching the one known expansion
    difference. Macro expansions (`move`, `lw reg, sym(reg)`) differ between
    assembler versions, so the package's assembler is preferred. `gp` is the
    small-data limit (-G) the C was compiled with; `fill_delay_slots` lets the
    assembler fill delay slots (tools/ee_asm.py)."""
    prepare_asm(asm, gp, fill_delay_slots)
    if package_as is not None:
        script = (
            f'L={I386_LIBS}; work=$(mktemp -d); cp "$1" "$work/in.s"; '
            f'"$L/ld-linux.so.2" --library-path "$L" "$0" -EL -G {gp} '
            '-o "$work/out.o" "$work/in.s" '
            "2>&1 | tail -3; status=${PIPESTATUS[0]}; "
            '[ -f "$work/out.o" ] && cp "$work/out.o" "$2"; rm -rf "$work"; exit $status'
        )
        result = subprocess.run(
            ["wsl", "-e", "bash", "-c", script, wsl_path(package_as), wsl_path(asm), wsl_path(obj)],
            capture_output=True, text=True, errors="replace",
        )  # fmt: skip
    else:
        fix_moves(asm)
        flags = [*ASFLAGS[:-1], str(gp)]
        result = subprocess.run([ASSEMBLER, *flags, "-o", str(obj), str(asm)],
                                capture_output=True, text=True)  # fmt: skip
    if result.returncode != 0 or not obj.exists():
        lines = (result.stderr or result.stdout or "assembler failed").strip().splitlines()
        return lines[-1][:200]
    return None


def loader_targets(functions_csv: str, asm: str) -> dict[str, Function]:
    """The Loader's Game code functions as the Original has them. Relocated
    words are section-relative here: the Original names its targets with
    Placeholder names, so only the splice step can check them."""
    import csv
    import io

    from tools.functions import Function, Reloc
    from tools.loader_splice import original_lines, original_target

    lines = original_lines(asm)
    out = {}
    for row in csv.DictReader(io.StringIO(functions_csv)):
        if row["class"] != "game":
            continue
        start, size = int(row["address"], 16), int(row["size"], 16)
        if any(start + 4 * i not in lines for i in range(size // 4)):
            continue
        words, relocs = [], {}
        for i in range(size // 4):
            word, text = lines[start + 4 * i]
            words.append(word)
            target = original_target(text)
            if target is not None:
                rtype, symbol, addend = target
                relocs[i] = Reloc(rtype, symbol, section_relative=True, addend=addend)
        out[row["name"]] = Function(words, relocs)
    return out


def compare_loader(target: Function, built: Function) -> list[Mismatch]:
    """`compare` for the Loader. The flattened Loader has no relocations, so
    splat sometimes leaves a `lui` as a literal where the C has a HI16; the
    splice step accepts it when the literal is the C target's high half
    (`loader_splice.literal_hi`). Without symbol addresses that can't be
    checked here, so such a word is left unchecked instead of counted."""
    from tools.functions import Mismatch, compare
    from tools.loader_splice import R_MIPS_HI16

    out = []
    for m in compare(target, built):
        mine = built.relocs.get(m.index)
        if (
            m.kind == "relocation"
            and m.index not in target.relocs
            and mine is not None
            and mine.type == R_MIPS_HI16
            and not (built.words[m.index] ^ target.words[m.index]) & 0xFFFF0000
        ):
            m = Mismatch(m.index, "unverified", "literal lui against a C HI16")
        out.append(m)
    return out


def compare_for(loader: bool):
    from tools.functions import compare

    return compare_loader if loader else compare


def verdict(target: Function, built: Function, loader: bool = False) -> tuple[str, int]:
    """(cell text, number of differing words): MATCH, MATCH? when only
    section-relative targets are left unchecked, or the count."""
    mismatches = compare_for(loader)(target, built)
    count = sum(m.verified for m in mismatches)
    if count:
        return str(count), count
    return ("MATCH?" if mismatches else "MATCH"), 0


def score_row(
    header: list[str],
    targets: dict[str, Function],
    built: dict[str, Function],
    loader: bool = False,
) -> tuple[list[str], list[str], int, list[str]]:
    """Score one build: (header, cells, total, names). `names` are the built
    functions that have an Original; each build is scored on all of its own
    functions, whatever earlier builds emitted (issue #4888). `header` grows
    by any name this build adds, and `cells` follows it, `-` for a function
    this build doesn't have."""
    names = [n for n in built if n in targets]
    header = header + [n for n in names if n not in header]
    results = {n: verdict(targets[n], built[n], loader) for n in names}
    cells = [results[n][0] if n in results else "-" for n in header]
    total = sum(count for _, count in results.values())
    return header, cells, total, names


def disassemble(word: int) -> str:
    import rabbitizer  # comes with spimdisasm

    return rabbitizer.Instruction(word, 0, rabbitizer.InstrCategory.R5900).disassemble()


def show_diff(name: str, target: Function, built: Function, loader: bool = False) -> None:
    """Side-by-side listing, original on the left. `*` marks a differing word,
    `?` one whose section-relative target isn't checked here."""
    marks = {}
    for m in compare_for(loader)(target, built):
        if m.kind == "length":
            for i in range(m.index, max(len(target.words), len(built.words))):
                marks[i] = "*"
        else:
            marks[m.index] = "*" if m.verified else "?"
    a, b = target.words, built.words
    print(f"\n{name}: original {len(a)} words, C {len(b)} words")
    for i in range(max(len(a), len(b))):
        x = a[i] if i < len(a) else None
        y = b[i] if i < len(b) else None
        left = disassemble(x) if x is not None else ""
        right = disassemble(y) if y is not None else ""
        print(f"{marks.get(i, ' ')} {4 * i:4X}  {left:40} {right}")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawTextHelpFormatter
    )
    parser.add_argument("source", type=Path)
    parser.add_argument("--module", default="GAMECORE")
    parser.add_argument("--compilers", type=Path, default=DEFAULT_COMPILERS)
    parser.add_argument("--only", nargs="*", help="compiler directory names to try")
    parser.add_argument(
        "--flags", nargs="*", help=f"default {DEFAULT_FLAGS}, LOADER {LOADER_FLAGS}"
    )
    parser.add_argument(
        "--diff", action="store_true", help="print a side-by-side listing of every mismatch"
    )
    parser.add_argument(
        "--modern-as", action="store_true",
        help="always use modern binutils, even when the package ships ee-as",
    )  # fmt: skip
    args = parser.parse_args(argv)

    from elftools.elf.elffile import ELFFile

    from tools.ee_cc import small_data_limit, source_cflags
    from tools.functions import function, functions, open_module

    loader = args.module.upper() == "LOADER"
    if args.flags is None:
        args.flags = LOADER_FLAGS if loader else DEFAULT_FLAGS

    # A source listed in config/ee_cflags.json brings its assembler options
    # (tools/ee_asm.py) along, as in the build; its compiler flags stay as given.
    _, config_fill = split_asm_options(source_cflags(args.source))
    if loader:
        from tools import loader_splice

        original = None
        targets = loader_targets(
            loader_splice.LIST.read_text(encoding="utf-8"),
            loader_splice.ASM.read_text(encoding="latin-1"),
        )
    else:
        original = open_module(args.module, ROOT / "iso")
        targets = functions(original)
    compilers = sorted(
        p for p in args.compilers.iterdir() if p.is_dir() and not p.name.startswith("_")
    )
    if args.only:
        compilers = [p for p in compilers if p.name in args.only]

    names_width = max(len(p.name) for p in compilers)
    with tempfile.TemporaryDirectory() as tmp:
        tmpdir = Path(tmp)
        source = tmpdir / "input.c"
        source.write_text(args.source.read_text(encoding="utf-8"), encoding="utf-8")
        header: list[str] = []
        for compiler in compilers:
            for flags in args.flags:
                asm, obj = tmpdir / "out.s", tmpdir / "out.o"
                asm.unlink(missing_ok=True)
                obj.unlink(missing_ok=True)
                package_as = None if args.modern_as else find_package_as(compiler)
                cc_flags, fill = split_asm_options(flags.split())
                fill = fill or config_fill
                error = compile_c(compiler, source, cc_flags, asm) or assemble(
                    asm, obj, package_as, gp=small_data_limit(cc_flags), fill_delay_slots=fill
                )
                label = f"{compiler.name:{names_width}} {flags:10}"
                if fill and FILL_DELAY_SLOTS not in flags.split():
                    label += f" {FILL_DELAY_SLOTS}"
                if package_as is None and not args.modern_as:
                    label += "*"
                if error:
                    print(f"{label} error: {error}")
                    continue
                with obj.open("rb") as f:
                    built = functions(ELFFile(f))
                for n, fn in built.items():
                    if n not in targets and original is not None:
                        try:
                            targets[n] = function(original, n, 4 * len(fn.words))
                        except KeyError:
                            pass  # not in the original
                new_header, cells, total, names = score_row(header, targets, built, loader)
                if new_header != header:
                    header = new_header
                    print(f"{'':{names_width + 11}} " + " ".join(f"{n[:14]:>14}" for n in header))
                print(f"{label} " + " ".join(f"{text:>14}" for text in cells)
                      + f"   total {total}")  # fmt: skip
                if args.diff:
                    for n in names:
                        if verdict(targets[n], built[n], loader)[0] != "MATCH":
                            show_diff(n, targets[n], built[n], loader)
    return 0


if __name__ == "__main__":
    sys.exit(main())
