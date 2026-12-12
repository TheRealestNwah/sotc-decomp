"""Generate build.ninja for rebuilding the loader ELF from splat's assembly.

    python configure.py            # split (if needed) and write build.ninja
    python configure.py --split    # force a fresh split first
    ninja                          # assemble + link + flatten
    ninja check                    # compare the rebuilt image to the original

The EE binutils prefix defaults to `mips64r5900el-ps2-elf-` (PS2DEV) and can
be overridden with --cross or the SOTC_CROSS environment variable.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BASENAME = "SCUS_974.72"
SPLAT_CONFIG = f"{BASENAME}.yaml"
BASE_ELF = f"iso/{BASENAME}"
BASE_ROM = f"iso/{BASENAME}.rom"
BUILD_DIR = "build"
DEFAULT_CROSS = "mips64r5900el-ps2-elf-"
CROSS_CANDIDATES = [
    DEFAULT_CROSS,
    "mips64r5900el-linux-gnu-",
    "mips-linux-gnu-",
    "mipsel-linux-gnu-",
]

ASFLAGS = "-EL -march=r5900 -mabi=eabi -G 0 -no-pad-sections -I include"
# Modern PS2DEV ld defaults to n32; the original (and our objects) are EABI.
LDFLAGS = "-m elf32lr5900"
XFF_MODULES = ["KERNEL", "MANAGER", "GAMECORE"]
LD_SCRIPTS = [
    "undefined_syms_auto.txt",
    "undefined_funcs_auto.txt",
    f"{BASENAME}.ld",
    "linker_script_extra.ld",
]


# ee_cc.py imports its compile and assemble steps from try_compilers.py, so a
# change to either or the per-source options must rebuild C objects (#388, #726).
EECC_TOOLS = (
    "tools/ee_cc.py",
    "tools/try_compilers.py",
    "tools/ee_asm.py",
    "config/ee_cflags.json",
)
C_SOURCES_MANIFEST = f"{BUILD_DIR}/c_sources.json"
# The Loader's decompiled C (src/loader/*.c) replaces functions in this file.
LOADER_ASM = "asm/cod/000000.s"
LOADER_SPLICE_INPUTS = (
    "tools/loader_splice.py",
    "config/loader_functions.csv",
    "symbol_addrs.txt",
    "asm/data/cod/036100.rodata.s",
)
# xff_splice.py reads the Original through functions.py and the asm helpers in
# xff_split.py, so a change to any of them must re-splice.
XFF_SPLIT_TOOLS = ("tools/xff_split.py", "tools/functions.py", "tools/xff2.py")
XFF_SPLICE_TOOLS = ("tools/xff_splice.py", *XFF_SPLIT_TOOLS)


def update_c_sources() -> None:
    """Notice glob membership changes without invalidating unchanged builds."""
    sources = {
        module: sorted(
            p.relative_to(ROOT).as_posix() for p in (ROOT / "src" / "xff" / module).glob("*.c")
        )
        for module in XFF_MODULES
    }
    sources["loader"] = sorted(p.relative_to(ROOT).as_posix() for p in loader_c_sources())
    content = json.dumps(sources, indent=2) + "\n"
    manifest = ROOT / C_SOURCES_MANIFEST
    if not manifest.exists() or manifest.read_text(encoding="utf-8") != content:
        manifest.parent.mkdir(parents=True, exist_ok=True)
        manifest.write_text(content, encoding="utf-8")


def find_cross(requested: str | None) -> str:
    if requested:
        return requested
    for prefix in CROSS_CANDIDATES:
        if shutil.which(prefix + "as"):
            return prefix
    return DEFAULT_CROSS


def loader_c_sources() -> list[Path]:
    return sorted((ROOT / "src" / "loader").glob("*.c"))


def ninja_path(path: Path | str) -> str:
    """Forward slashes, with ninja's special characters escaped."""
    return str(path).replace("\\", "/").replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


SPLIT_INPUTS = (SPLAT_CONFIG, "symbol_addrs.txt")
SPLIT_STAMP = Path("asm") / "cod" / ".split-inputs"


def inputs_digest(names: tuple[str, ...]) -> str:
    h = hashlib.sha256()
    for name in names:
        h.update((ROOT / name).read_bytes())
    return h.hexdigest()


def split_inputs_digest() -> str:
    """Hash of the files splat reads, so a stale asm/ is re-split."""
    return inputs_digest(SPLIT_INPUTS)


def split_is_stale() -> bool:
    stamp = ROOT / SPLIT_STAMP
    return not stamp.is_file() or stamp.read_text().strip() != split_inputs_digest()


def run_split() -> None:
    if not (ROOT / BASE_ROM).is_file():
        subprocess.run(
            [sys.executable, "tools/elf2rom.py", BASE_ELF, BASE_ROM], cwd=ROOT, check=True
        )
    subprocess.run([sys.executable, "-m", "splat", "split", SPLAT_CONFIG], cwd=ROOT, check=True)
    (ROOT / SPLIT_STAMP).write_text(split_inputs_digest() + "\n")


def asm_sources() -> list[Path]:
    """Loader ELF sources from splat. asm/xff/ belongs to the XFF modules."""
    return sorted(
        p.relative_to(ROOT)
        for p in (ROOT / "asm").rglob("*.s")
        if (ROOT / "asm" / "xff") not in p.parents
    )


def xff_modules() -> list[str]:
    return [m for m in XFF_MODULES if (ROOT / f"iso/{m}.XFF").is_file()]


def run_xff_split(modules: list[str], force: bool = False) -> None:
    stale: dict[str, tuple[Path, str]] = {}
    for module in modules:
        out_dir = ROOT / "asm" / "xff" / module
        stamp = out_dir / ".split-inputs"
        digest = inputs_digest((*XFF_SPLIT_TOOLS, f"iso/{module}.XFF"))
        if (
            force
            or not (out_dir / f"{module}.s").is_file()
            or not stamp.is_file()
            or stamp.read_text().strip() != digest
        ):
            stale[module] = (stamp, digest)
    if stale:
        subprocess.run(
            [sys.executable, "tools/xff_split.py", *(f"iso/{m}.XFF" for m in stale)],
            cwd=ROOT,
            check=True,
        )
        for stamp, digest in stale.values():
            stamp.write_text(digest + "\n")


def object_for(source: Path) -> Path:
    # Matches the paths splat writes into the linker script (o_as_suffix: build/asm/x.o).
    return Path(BUILD_DIR) / source.with_suffix(".o")


def generate(cross: str, sources: list[Path], modules: list[str] | None = None) -> str:
    modules = modules or []
    python = f'"{sys.executable}"'.replace("$", "$$")
    elf = f"{BUILD_DIR}/{BASENAME}.elf"
    rom = f"{BUILD_DIR}/{BASENAME}.rom"
    objects = [ninja_path(object_for(s)) for s in sources]
    ld_scripts = " ".join(f"-T {s}" for s in LD_SCRIPTS)

    configure_inputs = ["configure.py", *SPLIT_INPUTS, C_SOURCES_MANIFEST]
    if modules:
        configure_inputs.extend((*XFF_SPLIT_TOOLS, *(f"iso/{m}.XFF" for m in modules)))

    lines = [
        "# Generated by configure.py. Do not edit.",
        f"cross = {cross}",
        f"asflags = {ASFLAGS}",
        f"python = {python}",
        "",
        "rule as",
        "  command = ${cross}as $asflags -o $out $in",
        "  description = AS $in",
        "",
        "rule ld",
        f"  command = ${{cross}}ld {LDFLAGS} {ld_scripts} -Map {BUILD_DIR}/{BASENAME}.map"
        " --no-check-sections -o $out",
        "  description = LD $out",
        "",
        "rule flatten",
        "  command = $python tools/elf2rom.py $in $out",
        "  description = FLATTEN $out",
        "",
        "rule check",
        "  command = $python tools/check.py $in",
        "  description = CHECK",
        "",
        "rule xff2elf",
        "  command = $python tools/xff2.py to-elf $in $out",
        "  description = XFF2ELF $in",
        "",
        "rule xffcheck",
        "  command = $python tools/xff_split.py --compare $in",
        "  description = CHECK $in",
        "",
        "rule xffrebuild",
        "  command = $python tools/xff_rebuild.py $in $out",
        "  description = REBUILD $out",
        "",
        "rule eecc",
        "  command = $python tools/ee_cc.py $in $out --depfile $out.d",
        "  description = EECC $in",
        "  depfile = $out.d",
        "  deps = gcc",
        "",
        "rule splice",
        "  command = $python tools/xff_splice.py $module"
        ' --objects-file "$outdir.rsp" --out $outdir',
        "  rspfile = $outdir.rsp",
        "  rspfile_content = $objects_json",
        "  description = SPLICE $module",
        "",
        "rule loader_splice",
        "  command = $python tools/loader_splice.py --objects-file $out.rsp --out $out",
        "  rspfile = $out.rsp",
        "  rspfile_content = $objects_json",
        "  description = SPLICE Loader",
        "",
        "rule configure",
        "  command = $python configure.py --cross $cross",
        "  generator = 1",
        "",
        "rule c_sources",
        "  command = $python configure.py --check-c-sources",
        "  description = CHECK C source inventory",
        "  restat = 1",
        "",
        "build force-c-sources: phony",
        f"build {C_SOURCES_MANIFEST}: c_sources | configure.py force-c-sources",
        f"build build.ninja: configure {' '.join(configure_inputs)}",
        "",
    ]
    # Decompiled Loader C replaces its functions' assembly in a spliced copy.
    loader_c = loader_c_sources()
    loader_objects = []
    for c in loader_c:
        obj = ninja_path(f"{BUILD_DIR}/src/loader/{c.stem}.o")
        lines.append(
            f"build {obj}: eecc {ninja_path(c.relative_to(ROOT))} | {' '.join(EECC_TOOLS)}"
        )
        loader_objects.append(obj)
    loader_objects_json = json.dumps(
        [f"{BUILD_DIR}/src/loader/{c.stem}.o" for c in loader_c]
    ).replace("$", "$$")
    for source, obj in zip(sources, objects, strict=True):
        asm = ninja_path(source)
        if loader_objects and source.as_posix() == LOADER_ASM:
            spliced = f"{BUILD_DIR}/loader/{source.name}"
            lines += [
                f"build {spliced}: loader_splice {' '.join(loader_objects)}"
                f" | {asm} {' '.join(LOADER_SPLICE_INPUTS)}",
                f"  objects_json = {loader_objects_json}",
            ]
            asm = spliced
        lines.append(f"build {obj}: as {asm} | include/macro.inc")
    lines += [
        "",
        f"build {elf}: ld | {' '.join(objects)} {' '.join(LD_SCRIPTS)}",
        f"build {rom}: flatten {elf}",
        f"build {BASE_ROM}: flatten {BASE_ELF}",
        f"build check-elf: check {rom} {BASE_ROM}",
        "",
    ]

    # XFF modules: assemble the split and compare sections + relocations with
    # the original object converted from the disc's XFF.
    checks = ["check-elf"]
    for m in modules:
        original = f"{BUILD_DIR}/xff/{m}.o"
        rebuilt = f"{BUILD_DIR}/xff/{m}/{m}.o"
        asm_dir = f"asm/xff/{m}"
        asm_files = sorted(p.name for p in (ROOT / asm_dir).glob("*.s"))
        deps = " ".join(f"{asm_dir}/{name}" for name in asm_files)
        lines.append(f"build {original}: xff2elf iso/{m}.XFF")

        # Decompiled C (src/xff/<MODULE>/*.c) replaces its functions' assembly.
        c_files = sorted((ROOT / "src" / "xff" / m).glob("*.c"))
        if c_files:
            c_objects = []
            for c in c_files:
                obj = f"{BUILD_DIR}/src/xff/{m}/{c.stem}.o"
                lines.append(
                    f"build {ninja_path(obj)}: eecc {ninja_path(c.relative_to(ROOT))}"
                    f" | {' '.join(EECC_TOOLS)}"
                )
                c_objects.append(obj)
            spliced = f"{BUILD_DIR}/xff/{m}/spliced"
            extra = " ".join(f"{spliced}/{name}" for name in asm_files if name != f"{m}.s")
            inputs = " ".join(ninja_path(obj) for obj in c_objects)
            objects_json = json.dumps(c_objects).replace("$", "$$")
            lines += [
                f"build {spliced}/{m}.s | {extra}: splice {inputs}"
                f" | iso/{m}.XFF {' '.join(XFF_SPLICE_TOOLS)} {deps}",
                f"  module = {m}",
                f"  outdir = {spliced}",
                f"  objects_json = {objects_json}",
            ]
            asm_dir, deps = spliced, extra

        lines += [
            f"build {rebuilt}: as {asm_dir}/{m}.s | include/xff_macro.inc {deps}",
            f"  asflags = $asflags -I {asm_dir}",
            f"build check-{m}: xffcheck {original} {rebuilt}",
            f"build {BUILD_DIR}/xff/{m}.XFF: xffrebuild {rebuilt} iso/{m}.XFF"
            " | tools/xff_rebuild.py tools/xff2.py",
            f"build check-XFF-{m}: check {BUILD_DIR}/xff/{m}.XFF iso/{m}.XFF",
        ]
        checks.append(f"check-{m}")
        checks.append(f"check-XFF-{m}")
    lines += [
        "",
        f"build check: phony {' '.join(checks)}",
        "",
        f"default {rom} {' '.join(f'{BUILD_DIR}/xff/{m}.XFF' for m in modules)}".rstrip(),
        "",
    ]
    return "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawTextHelpFormatter
    )
    parser.add_argument(
        "--split",
        action="store_true",
        help="re-split the Loader and Game modules before generating",
    )
    parser.add_argument("--cross", default=os.environ.get("SOTC_CROSS"), help="binutils prefix")
    parser.add_argument("--check-c-sources", action="store_true", help=argparse.SUPPRESS)
    args = parser.parse_args(argv)

    if args.check_c_sources:
        update_c_sources()
        return 0

    if not (ROOT / BASE_ELF).is_file():
        print(f"Missing {BASE_ELF}. Copy it from your own disc first.", file=sys.stderr)
        return 1
    if args.split or split_is_stale():
        run_split()
    modules = xff_modules()
    run_xff_split(modules, force=args.split)

    cross = find_cross(args.cross)
    if not shutil.which(cross + "as"):
        print(f"warning: {cross}as not found on PATH; `ninja` will fail until it's installed.")

    update_c_sources()
    (ROOT / "build.ninja").write_text(generate(cross, asm_sources(), modules), encoding="utf-8")
    print(f"Wrote build.ninja (cross = {cross})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
