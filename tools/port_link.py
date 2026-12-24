#!/usr/bin/env python3
"""Generate what a Native port link of Game code needs besides its objects.

From the compiled objects, the port's libraries and the owner's three XFFs,
writes into the output folder:

- `<M>_data.s` / `<M>_map.c` for every module (tools/module_data.py), leaving
  out the symbols the C objects define themselves;
- `stubs.c`: a function that stops loudly for every function nothing defines, a
  blank block for every such variable, and `port_link_resolve`, the resolver
  for the pointers in the loaded data.

The output holds names from the owner's copy: it stays in the build folder.
"""

import argparse
import concurrent.futures
import os
import re
import struct
import subprocess
from pathlib import Path

try:
    from tools import module_data, proto_check
    from tools.xff2 import parse
except ImportError:  # run as a script
    import module_data
    import proto_check
    from xff2 import parse

MODULES = ("KERNEL", "MANAGER", "GAMECORE")
FUNC_NAME = re.compile(r"func_([0-9A-F]{8})$")
# The compiler's own helpers. Other names with two underscores are the game's.
COMPILER = re.compile(
    r"_{1,2}(?:real@|chkstk|fltused|all(?:div|mul|rem|shl|shr|dvrm)|aull(?:div|rem|shr|dvrm)"
    r"|ftol|dtou?l|u?ltod|imp_|builtin_|alloca$)"
)
# What Game code calls that the host's C runtime provides.
LIBC = frozenset(
    "abort abs acosf asinf atan atan2 atan2f atanf atof atoi atol bsearch calloc ceil ceilf "
    "cos cosf exit exp expf fabs fabsf floor floorf fmod fmodf fprintf free log log10f logf "
    "malloc memchr memcmp memcpy memmove memset pow powf printf putchar puts qsort rand "
    "realloc sin sinf snprintf sprintf sqrt sqrtf srand sscanf strcat strchr strcmp strcpy "
    "strcspn strlen strncat strncmp strncpy strrchr strspn strstr strtok strtol strtoul tan "
    "tanf tolower toupper vsnprintf vsprintf".split()
)


def read_nm(output: str) -> tuple[set[str], set[str]]:
    """(defined, undefined) external symbols in llvm-nm's output."""
    defined: set[str] = set()
    undefined: set[str] = set()
    for line in output.splitlines():
        parts = line.split()
        if len(parts) < 2 or len(parts[-2]) != 1:
            continue
        kind, name = parts[-2], parts[-1]
        if (kind.isupper() or kind in "wv") and name.isidentifier():
            (undefined if kind in "Uwv" else defined).add(name)
    return defined, undefined


def c_names(symbols: set[str], prefix: str) -> tuple[set[str], set[str]]:
    """(plain, labelled): the C names of prefixed symbols, and the symbols an
    asm label named, which carry no prefix."""
    plain = {s[len(prefix) :] for s in symbols if s.startswith(prefix)}
    return plain, {s for s in symbols if not s.startswith(prefix)}


def aliases(labelled_uses: set[str], labelled_defs: set[str], prefix: str) -> list[str]:
    """Linker pragmas joining an asm label to the C name it repeats."""
    pairs = [(n, prefix + n) for n in sorted(labelled_uses - labelled_defs)]
    pairs += [(prefix + n, n) for n in sorted(labelled_defs)]
    return [f'#pragma comment(linker, "/alternatename:{a}={b}")' for a, b in pairs]


def clashes(name: str, xff: bytes, taken: set[str]) -> list[str]:
    """Names in `taken` (defined outside the module's C) that the module's data
    would bind: its C would silently get the other definition."""
    asm = module_data.generate(name, xff, taken)[0]
    return sorted(
        line.split()[1].rstrip(",") for line in asm.splitlines() if line.startswith(".set ")
    )


def module_names(used: set[str], own: set[str]) -> set[str]:
    """The names a module's data may bind: any name the C uses, but an address
    name only when the module's own C uses it. Every module has something at
    most addresses, so another module would claim it (and a callback would
    point into its data)."""
    return {n for n in used if not module_data.PLACEHOLDER.match(n) or n in own}


def data_symbols(xff: bytes) -> set[str]:
    """Names the module defines outside `.text`."""
    module = parse(xff)
    names = set()
    for i in range(1, module.num_symbols):
        shndx = module.symbol(i)[5]
        if 0 < shndx < len(module.sections) and module.section_name(shndx) != ".text":
            names.add(module.symbol_name(i))
    return names


IMAGE_SYM_CLASS_EXTERNAL, IMAGE_SYM_CLASS_STATIC = 2, 3


def coff_statics(data: bytes) -> dict[str, int]:
    """Name -> offset of its record, for the static functions a COFF object
    defines."""
    table, count = struct.unpack_from("<II", data, 8)
    strings = table + 18 * count
    found: dict[str, int] = {}
    i = 0
    while i < count:
        at = table + 18 * i
        name = data[at : at + 8]
        section, kind, storage, extra = struct.unpack_from("<hHBB", data, at + 12)
        if storage == IMAGE_SYM_CLASS_STATIC and section > 0 and kind == 0x20:
            if name[:4] == bytes(4):
                start = strings + struct.unpack_from("<I", name, 4)[0]
                name = data[start : data.index(0, start)]
            found[name.rstrip(b"\0").decode("latin-1")] = at
        i += 1 + extra
    return found


def externalize(path: Path, names: set[str]) -> None:
    """Make the object's statics `names` visible to the link, keeping its time
    stamp so the build doesn't see it as changed."""
    data = bytearray(path.read_bytes())
    statics = coff_statics(data)
    for name in names:
        data[statics[name] + 16] = IMAGE_SYM_CLASS_EXTERNAL
    times = path.stat()
    path.write_bytes(data)
    os.utime(path, ns=(times.st_atime_ns, times.st_mtime_ns))


IMAGE_REL_I386_REL32 = 0x14


def coff_calls(data: bytes) -> set[str]:
    """Names a COFF object calls or jumps to (its REL32 relocations)."""
    sections = struct.unpack_from("<H", data, 2)[0]
    table, count = struct.unpack_from("<II", data, 8)
    strings = table + 18 * count
    optional = struct.unpack_from("<H", data, 16)[0]

    def name(index: int) -> str:
        raw = data[table + 18 * index : table + 18 * index + 8]
        if raw[:4] == bytes(4):
            start = strings + struct.unpack_from("<I", raw, 4)[0]
            raw = data[start : data.index(0, start)]
        return raw.rstrip(b"\0").decode("latin-1")

    called: set[int] = set()
    for i in range(sections):
        header = 20 + optional + 40 * i
        first = struct.unpack_from("<I", data, header + 24)[0]
        number = struct.unpack_from("<H", data, header + 32)[0]
        start = 0
        if struct.unpack_from("<I", data, header + 36)[0] & 0x01000000:  # more than 0xFFFF
            number, start = struct.unpack_from("<I", data, first)[0], 1
        for j in range(start, number):
            _, symbol, kind = struct.unpack_from("<IIH", data, first + 10 * j)
            if kind == IMAGE_REL_I386_REL32:
                called.add(symbol)
    return {name(i) for i in called}


def undefined_in(xff: bytes) -> set[str]:
    """Names the module imports."""
    module = parse(xff)
    return {
        module.symbol_name(i)
        for i in range(1, module.num_symbols)
        if module.symbol(i)[5] == 0 and module.symbol_name(i).isidentifier()
    }


def defined_in(xff: bytes) -> set[str]:
    module = parse(xff)
    return {module.symbol_name(i) for i in range(1, module.num_symbols) if module.symbol(i)[5] != 0}


# Each import's stand-in address is the middle of its own slot, so an address
# near it (a field, an element) still names the import.
IMPORT_SLOT = 0x1000


def import_block(names: list[str], prefix: str) -> str:
    """The assembly reserving a slot per import. `.bss$zz` puts it after the
    port's RAM array, so it takes nothing from the game's memory."""
    lines = [
        "/* Generated by tools/port_link.py. */",
        *(['.globl "@feat.00"', '.set "@feat.00", 1'] if prefix else []),
        '.section .bss$zz,"bw"',
        ".balign 16",
        f".globl {prefix}port_imports",
        f"{prefix}port_imports:",
        f".zero {max(len(names), 1) * IMPORT_SLOT:#x}",
    ]
    for i, name in enumerate(names):
        label = prefix + name
        at = i * IMPORT_SLOT + IMPORT_SLOT // 2
        lines += [f".globl {label}", f".set {label}, {prefix}port_imports + {at:#x}"]
    return "\n".join(lines) + "\n"


def same_address(name: str, available: set[str]) -> str | None:
    """The name of the symbol `name` stands for: itself, or for an address
    name, another kind of address name for that address (D_0000C5A0 is the
    function T_0000C5A0)."""
    if name in available:
        return name
    match = module_data.PLACEHOLDER.match(name) or FUNC_NAME.match(name)
    if match:
        for kind in ("func", "T", "D"):
            if f"{kind}_{match[1]}" in available:
                return f"{kind}_{match[1]}"
    return None


def exports(xff: bytes) -> tuple[set[str], set[str]]:
    """(functions, variables): the global names the module defines, which the
    data files the game loads refer to (the Original's loader registered them)."""
    module = parse(xff)
    functions: set[str] = set()
    variables: set[str] = set()
    for i in range(1, module.num_symbols):
        _, _, _, info, _, shndx = module.symbol(i)
        name = module.symbol_name(i)
        if info >> 4 and 0 < shndx < len(module.sections) and name.isidentifier():
            if name not in LIBC and not name.startswith("__"):
                (functions if module.section_name(shndx) == ".text" else variables).add(name)
    return functions, variables


SIGNATURE = {"void": "v", "int": "i", "float": "f", "double": "d", "int64": "l"}


def signatures(irs: list[str]) -> tuple[dict[str, str], set[str]]:
    """From the Game code's IR: each function's "r:params" for port_ps2_call,
    and the statics whose address something takes."""
    found: dict[str, str] = {}
    statics: set[str] = set()
    taken: set[str] = set()
    for ir in irs:
        local, _ = proto_check.parse_ir(ir)
        for name, ((ret, params), internal) in local.items():
            if internal:
                statics.add(name)
            # A struct argument or result: left to be called as written.
            if (
                ret in SIGNATURE
                and all(p in SIGNATURE for p in params)
                and not (
                    internal and name in found  # an extern of the same name wins
                )
            ):
                found[name] = f"{SIGNATURE[ret]}:{''.join(SIGNATURE[p] for p in params)}"
        for line in ir.splitlines():
            if not line.startswith(("define", "declare", "!")):
                taken.update(re.findall(r'@(?:"\\01)?"?([\w.$]+)"?(?![\w.$"(])', line))
    return found, statics & taken


def compile_irs(sources: list[Path]) -> list[str]:
    clang = proto_check.find_clang()
    if clang is None:
        raise SystemExit("port_link: clang not found")
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        results = list(pool.map(lambda p: proto_check.compile_ir(clang, p), sources))
    for path, (_, error) in zip(sources, results, strict=True):
        if error:
            raise SystemExit(f"port_link: {path}: {error.strip().splitlines()[0]}")
    return [ir for ir, _ in results]


def stubs(
    functions: list[str],
    variables: list[str],
    table: list[str],
    data: set[str],
    exported: list[str],
    signatures: list[tuple[str, str]] = (),
) -> str:
    """The C for the stubs and the resolver. `table` is every name the data
    points at, `data` the ones among them that are variables."""
    lines = [
        "/* Generated by tools/port_link.py. */",
        "#include <string.h>",
        "",
        "__attribute__((noreturn)) void port_unimplemented(const char *name);",
        "",
        *[f'void {n}(void)\n{{\n    port_unimplemented("{n}");\n}}' for n in functions],
        *[f"__attribute__((aligned(16))) unsigned char {n}[16];" for n in variables],
        "",
    ]
    # Names this file doesn't already declare.
    local = set(functions) | set(variables)
    lines += [
        f"extern unsigned char {n}[];" if n in data else f"extern void {n}(void);"
        for n in table
        if n not in local
    ]
    lines += [f"extern void {n}(void);" for n, _ in signatures if n not in local | set(table)]
    lines += [
        "",
        "/* port/runtime/ps2_call.h */",
        "struct PortSignature {",
        "    void (*fn)(void);",
        "    const char *signature;",
        "} port_signatures[] = {",
        *[f'    {{{n}, "{s}"}},' for n, s in signatures],
        "    {0, 0},",
        "};",
        f"const int port_signature_count = {len(signatures)};",
    ]
    lines += [
        "",
        "static const struct {",
        "    const char *name;",
        "    const void *address;",
        "} symbols[] = {",
        *[f'    {{"{n}", (const void *){n}}},' for n in table],
        "    {0, 0},",
        "};",
        "",
        "const struct {",
        "    const char *name;",
        "    const void *address;",
        "} port_exports[] = {",
        *[f'    {{"{n}", (const void *){n}}},' for n in exported],
        "    {0, 0},",
        "};",
        "",
        "/* A pointer in the data to a static function, which no other file can",
        " * name, gets this. */",
        "static void unnamed(void)",
        "{",
        '    port_unimplemented("a static function reached through module data");',
        "}",
        "",
        "const void *port_link_resolve(void *context, const char *name)",
        "{",
        "    (void)context;",
        "    for (int i = 0; symbols[i].name; i++)",
        "        if (!strcmp(name, symbols[i].name))",
        "            return symbols[i].address;",
        "    return (const void *)unnamed;",
        "}",
        "",
    ]
    return "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--nm", default="llvm-nm")
    parser.add_argument(
        "--xff", type=Path, required=True, help="folder with the three Game modules"
    )
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--symbol-prefix", default="")
    parser.add_argument(
        "objects", type=Path, help="file listing objects and libraries, one per line or ;"
    )
    args = parser.parse_args()

    files = [f for f in args.objects.read_text().replace(";", "\n").splitlines() if f]
    args.out.mkdir(parents=True, exist_ok=True)

    def nm(paths: list[str]) -> tuple[set[str], set[str]]:
        listing = args.out / "nm.rsp"
        listing.write_text("".join(f'"{Path(f).as_posix()}"\n' for f in paths))
        command = [args.nm, f"@{listing}"]
        return read_nm(subprocess.run(command, capture_output=True, text=True, check=True).stdout)

    # The port's libraries only define: what they need comes from the host.
    libs = nm([f for f in files if f.endswith((".lib", ".a"))])[0]
    defined_symbols, wanted = nm([f for f in files if not f.endswith((".lib", ".a"))])
    symbols = (defined_symbols | libs, wanted)
    host = [f for f in files if "/src/xff/" not in Path(f).as_posix()]
    foreign = {s.removeprefix(args.symbol_prefix) for s in nm(host)[0]}
    libs_c = {s[len(args.symbol_prefix) :] for s in libs if s.startswith(args.symbol_prefix)}
    if args.symbol_prefix:
        defined, labelled_defs = c_names(symbols[0], args.symbol_prefix)
        undefined, labelled_uses = c_names(symbols[1], args.symbol_prefix)
    else:
        (defined, undefined), labelled_defs, labelled_uses = symbols, set(), set()
    defined |= labelled_defs
    undefined = (undefined | labelled_uses) - defined

    # Statics that another file or the data needs by name: made visible. One
    # several files define can't be told apart and stays a stub.
    statics: dict[str, list[tuple[Path, str]]] = {}
    for f in files:
        if f.endswith((".obj", ".o")):
            for symbol in coff_statics(Path(f).read_bytes()):
                if symbol.startswith(args.symbol_prefix):
                    name = symbol[len(args.symbol_prefix) :]
                    statics.setdefault(name, []).append((Path(f), symbol))
    unique = {name: where[0] for name, where in statics.items() if len(where) == 1}
    xffs = {name: (args.xff / f"{name}.XFF").read_bytes() for name in MODULES}
    exported_functions: set[str] = set()
    exported_variables: set[str] = set()
    for xff in xffs.values():
        functions_, variables_ = exports(xff)
        exported_functions |= functions_
        exported_variables |= variables_
    sources = [p for name in MODULES for p in (module_data.ROOT / "src" / "xff" / name).glob("*.c")]
    used = (
        (
            module_data.c_identifiers([*sources, *(module_data.ROOT / "include").rglob("*.h")])
            | exported_variables
        )
        - defined
        - set(statics)
    )
    floats = module_data.float_externs([*sources, *(module_data.ROOT / "include").rglob("*.h")])
    in_data: set[str] = set()
    bound: set[str] = set()
    pointed: set[str] = set()
    for name, xff in xffs.items():
        own = module_data.c_identifiers((module_data.ROOT / "src" / "xff" / name).glob("*.c"))
        if found_clashes := clashes(name, xff, foreign & own):
            raise SystemExit(f"{name}: also defined outside the module: {found_clashes}")
        # A name two modules define is bound to the first one's.
        wanted = module_names(used - bound, own)
        asm, c = module_data.generate(name, xff, wanted, args.symbol_prefix, floats)
        (args.out / f"{name}_data.s").write_text(asm, encoding="latin-1", newline="\n")
        (args.out / f"{name}_map.c").write_text(c, encoding="latin-1", newline="\n")
        bound |= {
            line.split()[1].rstrip(",")[len(args.symbol_prefix) :]
            for line in asm.splitlines()
            if line.startswith(".set ") and "@feat" not in line
        }
        table = c.split("functions[] = {")[1].split("};")[0]
        pointed |= {line.strip().strip('",') for line in table.splitlines() if '"' in line}
        in_data |= data_symbols(xff)

    pointed |= exported_functions
    missing = (
        (undefined | pointed) - defined - bound - LIBC - {"port_unimplemented", "port_link_resolve"}
    )
    missing = {n for n in missing if not COMPILER.match(n)}
    available = set(unique) | {n for n in defined if n.startswith(("func_", "T_"))}
    renamed: dict[str, str] = {}
    exported: dict[Path, set[str]] = {}
    for name in sorted(missing):
        # The SDK kernel calls are ee_ prefixed in the port's runtime.
        target = f"ee_{name}" if f"ee_{name}" in libs_c else same_address(name, available)
        if target is None:
            continue
        renamed[name] = target
        if target in unique:
            path, symbol = unique[target]
            exported.setdefault(path, set()).add(symbol)
    for path, symbols_ in exported.items():
        externalize(path, symbols_)
    missing -= set(renamed)
    defined |= set(renamed.values()) | set(renamed)

    # Imports no module defines come from the data files the game loads: the
    # port patches its code to them as the Original does (port/game/loader.c).
    # The ones it calls are functions nothing provides, and stay stubs.
    imported = set().union(*map(undefined_in, xffs.values()))
    imported -= set().union(*map(defined_in, xffs.values()))
    calls: set[str] = set()
    for f in files:
        if f.endswith((".obj", ".o")):
            calls |= coff_calls(Path(f).read_bytes())
    imports = sorted((missing & imported) - {s[len(args.symbol_prefix) :] for s in calls})
    missing -= set(imports)
    defined |= set(imports)
    (args.out / "imports.s").write_text(import_block(imports, args.symbol_prefix), newline="\n")

    # Every Game function port_ps2_call may be handed, statics included.
    found, taken = signatures(compile_irs(sources))
    for name in sorted(taken & set(unique)):
        path, symbol = unique[name]
        if name not in defined:
            externalize(path, {symbol})
            defined.add(name)
    ambiguous = sorted(taken & set(statics) - set(unique))
    if ambiguous:
        print(f"port_link: statics called as written, several share a name: {' '.join(ambiguous)}")
    typed = sorted((n, s) for n, s in found.items() if n in defined and n not in LIBC)

    variables = sorted(n for n in missing if n in in_data or module_data.PLACEHOLDER.match(n))
    functions = sorted(missing - set(variables))
    table = sorted(
        n for n in pointed if n.isidentifier() and (n in defined or n in bound or n in missing)
    )
    exported = sorted(
        n
        for n in exported_functions | exported_variables
        if n in defined or n in bound or n in missing
    )
    table = sorted(set(table) | set(exported))
    data = bound | set(variables) | set(imports)
    # A renamed name is declared (and resolved) as the name it stands for.
    text = stubs(functions, variables, table, data, exported, typed)
    text += "const char *const port_import_names[] = {\n"
    text += "".join(f'    "{n}",\n' for n in imports) + "    0,\n};\n"
    if args.symbol_prefix:
        # An alias is only used when the name it stands for is otherwise missing.
        text += "\n".join(aliases(labelled_uses, labelled_defs, args.symbol_prefix)) + "\n"
        p = args.symbol_prefix
        text += "".join(
            f'#pragma comment(linker, "/alternatename:{p}{a}={p}{b}")\n'
            for a, b in renamed.items()
            if a != b
        )
    (args.out / "stubs.c").write_text(text, newline="\n")
    print(
        f"port_link: {len(functions)} function stubs, {len(variables)} blank variables, "
        f"{len(imports)} data file imports"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
