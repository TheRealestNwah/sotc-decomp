"""Keep config/ee_cflags.json in its canonical form: one entry per line,
sorted by source path.

    python tools/ee_cflags.py           # rewrite it sorted
    python tools/ee_cflags.py --check   # exit 1 if it isn't

Several matching PRs add entries at once. Sorted single-line entries land in
different places of the file, so they merge without conflicts, where entries
appended at the end all collide. Readers (tools/ee_cc.py's source_cflags, and
through it the permuter and try_compilers) only parse the JSON, so the order
doesn't change any build.
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CFLAGS_JSON = ROOT / "config" / "ee_cflags.json"


def render(settings: dict[str, list[str]]) -> str:
    """The canonical text of a settings mapping."""
    if not isinstance(settings, dict):
        raise ValueError("config/ee_cflags.json must map source paths to flag lists")
    lines = [
        f"  {json.dumps(path)}: {json.dumps(flags)}" for path, flags in sorted(settings.items())
    ]
    return "{\n" + ",\n".join(lines) + ("\n" if lines else "") + "}\n"


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawTextHelpFormatter
    )
    parser.add_argument("path", type=Path, nargs="?", default=CFLAGS_JSON)
    parser.add_argument("--check", action="store_true", help="only report whether it's sorted")
    args = parser.parse_args(argv)

    text = args.path.read_text(encoding="utf-8")
    canonical = render(json.loads(text))
    if text == canonical:
        return 0
    if args.check:
        print(f"{args.path} isn't sorted; run python tools/ee_cflags.py", file=sys.stderr)
        return 1
    args.path.write_text(canonical, encoding="utf-8", newline="\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
