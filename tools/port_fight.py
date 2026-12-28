"""Drive the fight paths of one colossus in the Native port: grab, stab, die, kill.

Warps to the fight (--colossus/--warp), stands by it, dies and retries, then puts the player
on the colossus's skeleton nodes with R1 held until he holds a weak point, and stabs the last
of its life away. Where no node gives a weak point, the drive's kill aid ends it instead,
which does not play the whole death. Needs an SDL build for --gpu on.

    python -m tools.port_fight 1 --exe build/port-sdl/sotc.exe --disc <Disc image>
"""

from __future__ import annotations

import argparse
from pathlib import Path

try:
    from tools import port_drive
except ImportError:
    import port_drive


def weak_attrs(state: dict) -> set[int]:
    """The surface attributes of the colossus's weak points, from the state line."""
    return {int(v) for k, v in state.items() if k.startswith("weak")}


def idle(game, frames: int) -> None:
    for _ in range(frames):
        game.frame()


def stab(game, swings: int = 4) -> None:
    """A charged stab: Square held while gripping, then released."""
    grip = port_drive.buttons("r1")
    for _ in range(swings):
        for _ in range(90):
            game.frame(grip | port_drive.buttons("square"))
        for _ in range(60):
            game.frame(grip)


# Where to put him beside each node: up or down, then to the sides.
OFFSETS = [(dy, 0, 0) for dy in (2.0, 0.5, 4.0, -1.0, 8.0)] + [
    (1.0, dx, dz) for dx, dz in ((2, 0), (-2, 0), (0, 2), (0, -2))
]


def retry(game) -> None:
    """Through the game over menu, if Wander is dead."""
    for _ in range(3):
        for _ in range(4):
            game.frame(port_drive.buttons("cross"))
        idle(game, 600)
        if game.state.get("hp", 0):
            return


def colossus_life(game) -> float | None:
    life = game.state.get("boss_life")
    return life[0] if life else None


def grab(game, nodes: int, first: int = 0) -> int | None:
    """Try the nodes from `first` on until the player holds a weak point; returns the node."""
    grip = port_drive.buttons("r1")
    for node in range(first, nodes):
        for dy, dx, dz in OFFSETS:
            game.frame(extra=f" node {node},{dy},{dx},{dz}")
            for _ in range(30):
                game.frame(grip)
            if game.state.get("hp") == 0:
                retry(game)
            held = int(game.state.get("held", 0))
            if held and held in weak_attrs(game.state):
                print(f"holding a weak point on node {node} (attribute {held})", flush=True)
                return node
    return None


def report(game, what: str) -> None:
    s = game.state
    keys = ("frame", "boss_life", "hp", "grip", "held", "player")
    print(f"{what}: " + " ".join(f"{k}={s[k]}" for k in keys if k in s), flush=True)


def fight(game, args) -> None:
    idle(game, args.settle)
    report(game, "arrived")
    game.shot("arrived")
    # hits from the colossus: stand at its feet
    game.frame(extra=" node 0,0")
    idle(game, 1800)
    report(game, "stood by")
    game.shot("hit")
    game.frame(extra=" die 1")
    idle(game, 2400)
    report(game, "died")
    game.shot("died")
    retry(game)
    report(game, "reloaded")
    game.shot("reloaded")
    node, killed = -1, False
    for attempt in range(4):  # a stab can miss, or the colossus can shake him off
        node = grab(game, args.nodes, node + 1)
        if node is None:
            break
        game.shot(f"held{attempt}")
        game.frame(port_drive.buttons("r1"), extra=f" weaken {int(game.state['held'])}")
        stab(game)
        report(game, "stabbed")
        killed = colossus_life(game) == 0.0
        if killed:
            break
    if not killed:
        print("no stab landed: killing with the testing aid", flush=True)
        game.frame(extra=" kill 1")
    for i in range(args.after // 600):
        idle(game, 600)
        for button in ("down", "cross"):  # "Would you like to save?": no
            for _ in range(4):
                game.frame(port_drive.buttons(button))
            idle(game, 4)
        report(game, "after the kill")
        game.shot(f"after{i:02}")


def main(argv=None) -> None:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawTextHelpFormatter
    )
    parser.add_argument("colossus", type=int)
    parser.add_argument("--exe", default="build/port-sdl/sotc.exe")
    parser.add_argument("--disc", default="iso/Shadow of the Colossus (USA).iso")
    parser.add_argument("--out", default="build/fight")
    parser.add_argument("--settle", type=int, default=3000, help="frames after the warp")
    parser.add_argument("--nodes", type=int, default=90)
    parser.add_argument("--after", type=int, default=12000, help="frames after the kill")
    args, extra = parser.parse_known_args(argv)

    args.exe = str(Path(args.exe).resolve())
    args.out = str(Path(args.out) / f"c{args.colossus:02}")
    args.every, args.mirror = 0, 1
    args.sotc = ["--colossus", str(args.colossus), "--warp", "1500", "--gpu", "on", *extra]
    game = port_drive.Game(args)
    try:
        while game.state["frame"] < 1600:
            game.frame()
        fight(game, args)
        print("done", flush=True)
    finally:
        game.save_recording()
        game.proc.kill()


if __name__ == "__main__":
    main()
