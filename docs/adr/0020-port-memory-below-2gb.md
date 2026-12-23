# Keep the whole port process below 2 GB, with game memory at PS2 addresses

Proposed 2026-12-23; accepted once a prototype shows it works. If it does, it replaces the 4 GB arena of [ADR 0015](0015-game-memory-in-a-4gb-arena.md).

Game code keeps pointers in 4-byte fields and `int`s, not only in asset data but in globals, stacks and argument passing, which an arena of offsets doesn't cover. The Windows x64 port links without `/LARGEADDRESSAWARE` and at a low image base, so every host address (code, globals, fiber stacks, heap) fits in 32 bits, and maps EE RAM and the scratchpad at their PS2 addresses, so a game pointer is a host pointer. Structures that mirror asset data still declare 4-byte pointers through a macro type.

The cost: it is a Windows trick. Linux has a comparable one; macOS on Apple silicon has none, so that target needs another answer later. Address 0 can't be mapped, so null reads the PS2 tolerated will crash.
