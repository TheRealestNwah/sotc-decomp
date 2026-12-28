"""Play the Native port from a command script, steering by the game's own state.

Runs `sotc <disc> --drive on` and answers each frame's state line (port/game/drive.c) with
a pad. Commands are read one per line from the script; with --follow the run waits for more
lines when it reaches the end (the game pauses meanwhile), until `quit`. Other options
go to sotc, e.g. `--colossus 1 --warp 600` to start at a fight.

    wait N                        nothing held for N frames
    until FRAME                   nothing held until that frame
    tap BUTTON[+BUTTON] [N]       hold for N frames (default 4), then 4 released
    hold BUTTON[+BUTTON] N        hold for N frames
    stick LX LY N [BUTTONS]       hold the left stick (0..255; 127 127 is centred)
    goto X Z [NEAR] [MAX] [BUTTON/EVERY]
                                  steer to a point on the ground, stopping within NEAR
    goto horse|boss|goal [...]    the same, to what the game reports there
    look RX RY N                  hold the right stick (the camera)
    shot NAME                     save NAME.png in the output folder
    warp X Y Z                    put the player there (testing aid, not something a pad does)
    node N [DY [DX DZ]]           put the player by node N of the colossus (testing aid)
    weak K                        put the player on the K-th weak surface a ray finds (testing aid)
    strike                        the sword's last hit, without the climb (testing aid)
    kill | die                    end the colossus's life, or the player's (testing aids)
    weaken ATTR                   leave the colossus one stab of the weak point ATTR (testing aid)
    state                         print the state line
    peek ADDRESS [WORDS]          print game memory (port/game/drive.c has the syntax)
    quit
"""

from __future__ import annotations

import argparse
import math
import struct
import subprocess
import sys
import time
import zlib
from pathlib import Path

try:
    from tools import p2m2
except ImportError:
    import p2m2

# The bits of Ps2PadState.buttons (port/platform/pad.h): p2m2's two button bytes.
BITS = {name: 1 << i for i, name in enumerate(p2m2.BUTTONS_ONE + p2m2.BUTTONS_TWO)}


def buttons(spec: str) -> int:
    return sum(BITS[name] for name in spec.split("+")) if spec != "-" else 0


def parse_state(line: str) -> dict:
    """`@S frame=1 pos=1,2,3 hp=4` -> {"frame": 1.0, "pos": (1.0, 2.0, 3.0), "hp": 4.0}."""
    state = {}
    for word in line.split()[1:]:
        key, value = word.split("=", 1)
        if key.endswith("_mode"):
            state[key] = value
        else:
            # The Windows CRT prints a NaN as -nan(ind).
            numbers = tuple(float(v.split("(")[0]) for v in value.split(","))
            state[key] = numbers if len(numbers) > 1 else numbers[0]
    return state


def steer(player, camera, target, mirror: int = 1) -> tuple[int, int]:
    """The left stick that walks `player` to `target`: the stick is relative to the view."""
    forward = math.atan2(player[0] - camera[0], player[2] - camera[2])
    wanted = math.atan2(target[0] - player[0], target[2] - player[2])
    turn = (wanted - forward) * mirror
    return (
        max(0, min(255, round(127 + 128 * math.sin(turn)))),
        max(0, min(255, round(127 - 128 * math.cos(turn)))),
    )


def png(ppm: Path, out: Path) -> None:
    _, dims, _, pixels = ppm.read_bytes().split(b"\n", 3)
    w, h = map(int, dims.split())
    raw = b"".join(b"\0" + pixels[y * w * 3 : (y + 1) * w * 3] for y in range(h))

    def chunk(tag, body):
        return struct.pack(">I", len(body)) + tag + body + struct.pack(">I", zlib.crc32(tag + body))

    header = struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0)
    out.write_bytes(
        b"\x89PNG\r\n\x1a\n"
        + chunk(b"IHDR", header)
        + chunk(b"IDAT", zlib.compress(raw))
        + chunk(b"IEND", b"")
    )


class Game:
    def __init__(self, args):
        self.out = Path(args.out).resolve()
        self.out.mkdir(parents=True, exist_ok=True)
        self.mirror = args.mirror
        self.every = args.every
        self.pads: list[p2m2.Pad] = []
        self.state: dict = {}
        self.log = open(self.out / "state.log", "w")
        self.proc = subprocess.Popen(
            [args.exe, args.disc, "--drive", "on", "--draw", "off"]
            + ["--saves", str(self.out / "saves"), *args.sotc],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            text=True,
            errors="replace",
        )
        self.read()

    def read(self) -> None:
        for line in self.proc.stdout:
            if line.startswith("@S "):
                self.state = parse_state(line)
                if int(self.state["frame"]) % 100 == 0:
                    self.log.write(line)
                    self.log.flush()
                return
            if line.startswith("@P "):
                print(line, end="", flush=True)
            if line.strip():
                self.log.write(line)
        self.log.flush()
        sys.exit(f"the game ended (exit code {self.proc.wait()}), see {self.log.name}")

    def frame(self, pressed: int = 0, left=(127, 127), right=(127, 127), extra: str = "") -> None:
        n = int(self.state["frame"])
        if self.every and n % self.every == self.every - 3:
            extra += " draw 1"
        if self.every and n % self.every == 0:
            extra += f" shot {self.out / f'f{n:06}.ppm'} draw 0"
        names = [name for name, bit in BITS.items() if pressed & bit]
        self.pads.append(p2m2.Pad.make(names, left, right))
        self.proc.stdin.write(f"{pressed:x} {left[0]} {left[1]} {right[0]} {right[1]}{extra}\n")
        self.proc.stdin.flush()
        self.read()

    def shot(self, name: str) -> None:
        ppm = self.out / f"{name}.ppm"
        for _ in range(3):
            self.frame(extra=" draw 1")
        self.frame(extra=f" shot {ppm} draw 0")
        png(ppm, ppm.with_suffix(".png"))
        ppm.unlink()

    def goto(self, target: str, z: str | None, rest: list[str]) -> None:
        near = float(rest[0]) if rest else 3.0
        limit = int(rest[1]) if len(rest) > 1 else 3000
        press, every = 0, 0
        if len(rest) > 2:
            name, every = rest[2].split("/")
            press, every = buttons(name), int(every)
        best, stuck = math.inf, 0
        for i in range(limit):
            goal = self.state.get(target) if z is None else (float(target), 0.0, float(z))
            player = self.state.get("player")
            if not goal or not player:
                return print(f"goto: no {target} to go to")
            distance = math.hypot(goal[0] - player[0], goal[2] - player[2])
            if distance <= near:
                return print(f"goto: arrived ({distance:.1f})")
            best, stuck = (distance, 0) if distance < best - 1 else (best, stuck + 1)
            if stuck > 600:
                return print(f"goto: no progress, {distance:.1f} to go")
            pressed = press if every and i % every < 4 else 0
            self.frame(pressed, steer(player, self.state["cam"], goal, self.mirror))
        print(f"goto: ran out of frames, {distance:.1f} to go")

    def run(self, words: list[str]) -> bool:
        command, args = words[0], words[1:]
        if command == "wait":
            for _ in range(int(args[0])):
                self.frame()
        elif command == "until":
            while self.state["frame"] < int(args[0]):
                self.frame()
        elif command == "tap":
            for _ in range(int(args[1]) if len(args) > 1 else 4):
                self.frame(buttons(args[0]))
            for _ in range(4):
                self.frame()
        elif command == "hold":
            for _ in range(int(args[1])):
                self.frame(buttons(args[0]))
        elif command == "stick":
            for _ in range(int(args[2])):
                pressed = buttons(args[3]) if len(args) > 3 else 0
                self.frame(pressed, (int(args[0]), int(args[1])))
        elif command == "look":
            for _ in range(int(args[2])):
                self.frame(right=(int(args[0]), int(args[1])))
        elif command == "goto":
            if args[0] in ("horse", "boss", "goal"):
                self.goto(args[0], None, args[1:])
            else:
                self.goto(args[0], args[1], args[2:])
        elif command == "shot":
            self.shot(args[0])
        elif command == "warp":
            self.frame(extra=f" warp {args[0]},{args[1]},{args[2]}")
        elif command == "node":
            self.frame(extra=" node " + ",".join(args))
        elif command == "strike":
            self.frame(extra=" strike 1")
        elif command == "weak":
            self.frame(extra=f" weak {args[0]}")
        elif command in ("kill", "die"):
            self.frame(extra=f" {command} 1")
        elif command == "weaken":
            self.frame(extra=f" weaken {args[0]}")
        elif command == "peek":
            self.frame(extra=f" peek {args[0]}:{args[1] if len(args) > 1 else 4}")
        elif command == "quit":
            return False
        elif command != "state":
            print(f"unknown command: {command}")
        return True

    def save_recording(self) -> None:
        rec = p2m2.Recording(
            "sotc port", "port_drive", "", frames=[(p, p2m2.Pad()) for p in self.pads]
        )
        (self.out / "inputs.p2m2").write_bytes(p2m2.write(rec))


def lines(path: Path, follow: bool):
    with open(path) as f:
        pending = ""
        while True:
            chunk = f.readline()
            pending += chunk
            if pending.endswith("\n") or (pending and not chunk and not follow):
                yield pending
                pending = ""
            elif not chunk:
                if not follow:
                    return
                time.sleep(0.5)


def main(argv=None) -> None:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawTextHelpFormatter
    )
    parser.add_argument("script")
    parser.add_argument("--exe", default="build/port-rel/sotc.exe")
    parser.add_argument("--disc", default="iso/Shadow of the Colossus (USA).iso")
    parser.add_argument("--out", default="build/drive")
    parser.add_argument("--follow", action="store_true")
    parser.add_argument("--every", type=int, default=0, help="also save a frame every N")
    parser.add_argument("--mirror", type=int, default=1, help="-1 if goto turns the wrong way")
    args, args.sotc = parser.parse_known_args(argv)  # the rest goes to sotc
    args.exe = str(Path(args.exe).resolve())

    game = Game(args)
    try:
        for line in lines(Path(args.script), args.follow):
            words = line.split("#")[0].split()
            if not words:
                continue
            if not game.run(words):
                break
            print(f"> {' '.join(words)}  {game.state}", flush=True)
            game.save_recording()
    finally:
        game.save_recording()
        game.proc.kill()


if __name__ == "__main__":
    main()
