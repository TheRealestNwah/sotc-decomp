#!/usr/bin/env python3
"""Generate the Native port's binding of one Game module's data (ADR 0021).

From the owner's XFF, writes into the output folder:

- `<M>_data.s`: one blank block per data section, with every data symbol the
  module's C names defined inside it, so the C `extern`s link to the blocks;
- `<M>_map.c`: where each section sits in the XFF and how to relocate it, for
  `port/runtime/module_data.c` to fill the blocks from the Disc image.

The output holds names and offsets from the owner's copy: it stays in the
build folder, never in git.
"""

import argparse
import io
import re
from pathlib import Path

from elftools.elf.elffile import ELFFile

try:
    from tools.xff2 import parse, to_elf
except ImportError:  # run as a script
    from xff2 import parse, to_elf

ROOT = Path(__file__).resolve().parent.parent
DATA_SECTIONS = (".data", ".vudata", ".rodata", ".bss", ".vutext")
R_MIPS_32 = 2
STT_SECTION = 3
FUNCTION = 0xFFFF  # a relocation whose target is looked up by name
PS2_FLOAT = 0xFFFE  # module_data.h's MODULE_PS2_FLOAT
PLACEHOLDER = re.compile(r"(?:D|D_STR|B|RO|T)_([0-9A-F]{8})$")


def fnv1a(data: bytes) -> int:
    value = 0x811C9DC5
    for byte in data:
        value = ((value ^ byte) * 0x01000193) & 0xFFFFFFFF
    return value


def section_bases(xff: bytes) -> dict[int, int]:
    """Section index -> the address Placeholder names are numbered from."""
    elf = ELFFile(io.BytesIO(to_elf(parse(xff))))
    return {i: s["sh_offset"] for i, s in enumerate(elf.iter_sections())}


def c_identifiers(paths) -> set[str]:
    words: set[str] = set()
    for path in paths:
        words.update(re.findall(r"[A-Za-z_]\w*", path.read_text(encoding="latin-1")))
    return words


def float_externs(paths) -> set[str]:
    """The names C declares `extern float` (const or not)."""
    words: set[str] = set()
    for path in paths:
        words.update(
            re.findall(
                r"extern\s+(?:const\s+)?float\s+(\w+)\s*[;\[]", path.read_text(encoding="latin-1")
            )
        )
    return words


def generate(
    name: str, xff: bytes, used: set[str], prefix: str = "", floats: set[str] = frozenset()
) -> tuple[str, str]:
    """(assembly, C) for the module `name`; `used` is every identifier in its C,
    `prefix` what the compiler puts before a C name (`_` on 32-bit Windows)."""
    module = parse(xff)
    bases = section_bases(xff)
    loaded = [
        i
        for i in range(1, len(module.sections))
        if module.section_name(i) in DATA_SECTIONS and module.sections[i].size
    ]
    slot = {index: n for n, index in enumerate(loaded)}

    defined: dict[str, tuple[int, int]] = {}
    text_names: dict[int, str] = {}
    # Globals first, so a static sharing a global's name doesn't take it.
    order = sorted(range(1, module.num_symbols), key=lambda i: module.symbol(i)[3] >> 4 == 0)
    for i in order:
        _, value, _, info, _, shndx = module.symbol(i)
        symbol = module.symbol_name(i)
        if not symbol or info & 0xF == STT_SECTION:
            continue
        if shndx in slot and symbol in used:
            defined.setdefault(symbol, (slot[shndx], value))
        elif shndx < len(module.sections) and module.section_name(shndx) == ".text":
            text_names.setdefault(value, symbol)
    for word in sorted(used):
        match = PLACEHOLDER.match(word)
        if match and word not in defined:
            address = int(match[1], 16)
            for index in loaded:
                offset = address - bases[index]
                if 0 <= offset < module.sections[index].size:
                    defined[word] = (slot[index], offset)

    functions: dict[str, int] = {}
    relocs = []
    for table in module.reltables:
        if table.target not in slot:
            continue
        for offset, r_info, saved, _ in table.entries:
            if r_info & 0xFF != R_MIPS_32:
                raise ValueError(f"{name}: data relocation of type {r_info & 0xFF}")
            index = r_info >> 8
            _, value, _, _, _, shndx = module.symbol(index)
            if shndx in slot:
                target, addend = slot[shndx], (value + saved) & 0xFFFFFFFF
            else:
                if shndx == 0:  # imported from another module
                    callee, addend = module.symbol_name(index), saved
                elif module.section_name(shndx) == ".text":
                    at = (value + saved) & 0xFFFFFFFF
                    callee = text_names.get(at, f"func_{bases[shndx] + at:08X}")
                    addend = 0
                else:
                    raise ValueError(f"{name}: relocation into {module.section_name(shndx)}")
                target = FUNCTION
                addend_index = functions.setdefault(callee, len(functions))
                if addend:
                    raise ValueError(f"{name}: {callee} has an addend")
                addend = addend_index
            relocs.append((slot[table.target], target, offset, addend))

    # The PS2 has no NaN or infinity: an all-ones exponent is a very large
    # number there, so the port's copy gets the largest one x86 has.
    # shortcut: only a symbol's first word; arrays if one ever needs it.
    for symbol, (n, offset) in sorted(defined.items()):
        section = module.sections[loaded[n]]
        if symbol in floats and section.offset and offset + 4 <= section.size:
            word = int.from_bytes(
                xff[section.offset + offset : section.offset + offset + 4], "little"
            )
            if word & 0x7F800000 == 0x7F800000:
                relocs.append((n, PS2_FLOAT, offset, 0))

    asm = [f"/* Generated by tools/module_data.py from {name}.XFF. */", ".section .bss"]
    if prefix:  # 32-bit COFF: say this object needs no entry in the SEH table
        asm = [asm[0], '.globl "@feat.00"', '.set "@feat.00", 1', *asm[1:]]
    decls, sections = [], []
    for n, index in enumerate(loaded):
        section = module.sections[index]
        block = f"module_{name}_{n}"
        label = prefix + block
        asm += [".balign 64", f".globl {label}", f"{label}:", f".zero {section.size:#x}"]
        decls.append(f"extern unsigned char {block}[];")
        sections.append(f"    {{{section.offset:#x}, {section.size:#x}, {block}}},")
    for symbol, (n, offset) in sorted(defined.items()):
        label = prefix + symbol
        asm += [f".globl {label}", f".set {label}, {prefix}module_{name}_{n} + {offset:#x}"]

    c = [
        f"/* Generated by tools/module_data.py from {name}.XFF. */",
        '#include "module_data.h"',
        "",
        *decls,
        "",
        "static const ModuleSection sections[] = {",
        *sections,
        "};",
        "static const ModuleReloc relocs[] = {",
        *[f"    {{{s}, {t:#x}, {o:#x}, {a:#x}}}," for s, t, o, a in relocs],
        "    {0, 0, 0, 0},",  # so the array is never empty
        "};",
        "static const char *const functions[] = {",
        *[f'    "{callee}",' for callee in functions],
        "    0,",
        "};",
        "",
        f"const ModuleData module_{name} = {{",
        f'    "{name}.XFF", {len(xff):#x}, {fnv1a(xff):#x}u,',
        f"    sections, {len(sections)}, relocs, {len(relocs)}, functions, {len(functions)},",
        "};",
        "",
    ]
    return "\n".join(asm) + "\n", "\n".join(c)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("xff", type=Path)
    parser.add_argument("out", type=Path)
    parser.add_argument("--symbol-prefix", default="")
    args = parser.parse_args()

    name = args.xff.stem.upper()
    sources = [
        *(ROOT / "src" / "xff" / name).glob("*.c"),
        *(ROOT / "include").rglob("*.h"),
    ]
    asm, c = generate(
        name,
        args.xff.read_bytes(),
        c_identifiers(sources),
        args.symbol_prefix,
        float_externs(sources),
    )
    args.out.mkdir(parents=True, exist_ok=True)
    (args.out / f"{name}_data.s").write_text(asm, encoding="latin-1", newline="\n")
    (args.out / f"{name}_map.c").write_text(c, encoding="latin-1", newline="\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
