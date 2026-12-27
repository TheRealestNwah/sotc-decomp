"""Sweep every colossus fight in the Native port for crashes, stops and hangs.

Each run boots straight into a new game, warps to one colossus with
--colossus (the game's own time-attack jump), then plays random input. It needs
the port built with SOTC_PORT_SDL and the owner's Disc image, so it only runs locally:

    python -m tools.port_sweep build/port-sdl/sotc.exe "iso/<image>.iso" --out build/sweep-colossi

The logs and screenshots it writes show game imagery: never commit them.
"""

from __future__ import annotations

import argparse
import random
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from tools import p2m2

HOLD = 30  # frames each random input lasts after the warp
BUTTONS = ("cross", "square", "circle", "triangle", "r1", "l1")
MENUS = ("start", "select")  # pause and map: rare, a paused game tests nothing else
STICK = (0x00, 0x7F, 0xFF)


def recording(warp: int, frames: int, seed: int, menus: bool = False) -> p2m2.Recording:
    """Nothing up to `warp`, then `frames` of random input, the same for a seed."""
    rng = random.Random(seed)
    idle = p2m2.Pad()
    pads = [idle] * warp
    while len(pads) < warp + frames:
        pad = p2m2.Pad.make(
            {b for b in BUTTONS if rng.random() < 0.15}
            | {b for b in MENUS if menus and rng.random() < 0.02},
            left=(rng.choice(STICK), rng.choice(STICK)),
            right=(rng.choice(STICK), 0x7F),
        )
        pads += [pad] * HOLD
    return p2m2.Recording(frames=[(p, idle) for p in pads[: warp + frames]])


def run(args: argparse.Namespace, colossus: int) -> str:
    out = args.out / f"{colossus:02d}"
    out.mkdir(parents=True, exist_ok=True)
    for old in out.glob("shot.ppm*"):
        old.unlink()
    pads = out / "inputs.p2m2"
    pads.write_bytes(
        p2m2.write(recording(args.warp, args.frames, args.seed + colossus, args.menus))
    )
    command = [
        str(args.exe.resolve()),
        str(args.disc.resolve()),
        *("--frames", str(args.warp + args.frames)),
        *("--colossus", str(colossus), "--warp", str(args.warp)),
        *("--pads", str(pads.resolve())),
        *("--saves", str((out / "saves").resolve())),
        *("--screenshot", str((out / "shot.ppm").resolve())),
        *("--every", str(args.every)),
        *("--draw", args.draw),
        *("--gpu", args.draw),  # the CPU backend is too slow for a sweep
    ]
    log = out / "log.txt"
    with log.open("w") as f:
        try:
            code = subprocess.run(
                command, stdout=f, stderr=subprocess.STDOUT, timeout=args.timeout
            ).returncode
        except subprocess.TimeoutExpired:
            code = None
    text = log.read_text(errors="replace")
    if code is None:
        status = "HANG"
    elif code or "port: ran " not in text:
        status = f"FAIL ({code:#x})"
    elif "port: warping to colossus" not in text:
        status = "NO WARP"
    else:
        status = "ok"
    last = next((line for line in reversed(text.splitlines()) if line.strip()), "")
    result = f"colossus {colossus:2d}: {status}" + ("" if status == "ok" else f" | {last}")
    print(result, flush=True)
    return result


def parse_list(text: str) -> list[int]:
    """ "1-3,7" -> [1, 2, 3, 7]."""
    out: list[int] = []
    for part in text.split(","):
        first, _, last = part.partition("-")
        out += range(int(first), int(last or first) + 1)
    return out


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__.split("\n", 1)[0])
    p.add_argument("exe", type=Path)
    p.add_argument("disc", type=Path)
    p.add_argument("--colossi", type=parse_list, default=parse_list("1-16"))
    p.add_argument("--warp", type=int, default=1000, help="frame of the warp")
    p.add_argument("--frames", type=int, default=3000, help="frames of input after it")
    p.add_argument("--every", type=int, default=500, help="save a screenshot this often")
    p.add_argument("--draw", choices=("on", "off"), default="on")
    p.add_argument("--seed", type=int, default=0)
    p.add_argument("--menus", action="store_true", help="press start and select now and then")
    p.add_argument("--timeout", type=int, default=1800, help="seconds before a run counts as hung")
    p.add_argument("--jobs", type=int, default=4)
    p.add_argument("--out", type=Path, default=Path("build/sweep-colossi"))
    args = p.parse_args()
    with ThreadPoolExecutor(args.jobs) as pool:
        results = list(pool.map(lambda c: run(args, c), args.colossi))
    return int(any(": ok" not in r for r in results))


if __name__ == "__main__":
    raise SystemExit(main())
