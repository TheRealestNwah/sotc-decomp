#!/usr/bin/env python3
"""Count the Game code files that compile for the Native port.

Builds the `sotc_game` CMake target (all of src/xff/ with TARGET_PC) as far as
it goes and reports, per Game module, how many files compiled. `--errors`
prints the first error of each file that didn't.
"""

import argparse
import os
import re
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FAILED = re.compile(r"^FAILED: (?:\[code=\d+\] )?(\S.*)$")
SOURCE = re.compile(r"src/xff/([^/]+)/(\S+?\.c)\.(?:obj|o)\b")
ERROR = re.compile(r"(?:^|\s)(?:fatal )?error: (.*)")


def failures(output: str) -> dict[tuple[str, str], str]:
    """(module, file) -> first error, for each failed compile in Ninja output."""
    result: dict[tuple[str, str], str] = {}
    current = None
    for line in output.splitlines():
        failed = FAILED.match(line)
        if failed:
            source = SOURCE.search(failed[1].replace("\\", "/"))
            current = source.groups() if source else None
            if current:
                result[current] = ""
        elif current and not result[current]:
            error = ERROR.search(line)
            if error:
                result[current] = error[1]
    return result


def find_clang() -> str:
    # LLVM's Windows installer leaves it off PATH.
    default = Path("C:/Program Files/LLVM/bin/clang.exe")
    return shutil.which("clang") or (default.as_posix() if default.exists() else "clang")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--build", type=Path, default=ROOT / "build" / "port-game")
    parser.add_argument("--compiler", default=find_clang())
    parser.add_argument(
        "--errors", action="store_true", help="print each failed file's first error"
    )
    args = parser.parse_args()

    configure = ["cmake", "-S", str(ROOT / "port"), "-B", str(args.build), "-G", "Ninja"]
    configure.append(f"-DCMAKE_C_COMPILER={args.compiler}")
    # CMake also needs llvm-rc, which sits beside the compiler.
    env = os.environ.copy()
    env["PATH"] = str(Path(args.compiler).parent) + os.pathsep + env["PATH"]
    configured = subprocess.run(configure, env=env, capture_output=True, text=True)
    if configured.returncode:
        print(configured.stdout + configured.stderr)
        return configured.returncode
    build = ["cmake", "--build", str(args.build), "--target", "sotc_game", "--", "-k", "0"]
    run = subprocess.run(build, env=env, capture_output=True, text=True, errors="replace")

    failed = failures(run.stdout + run.stderr)
    if run.returncode and not failed:
        print(run.stdout + run.stderr)
        return run.returncode

    total = 0
    for module in sorted(p for p in (ROOT / "src" / "xff").iterdir() if p.is_dir()):
        count = len(list(module.glob("*.c")))
        bad = sum(1 for m, _ in failed if m == module.name)
        total += count
        print(f"{module.name}: {count - bad} of {count}")
    print(f"total: {total - len(failed)} of {total} files compile")
    if args.errors:
        for (module, name), error in sorted(failed.items()):
            print(f"src/xff/{module}/{name}: {error}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
