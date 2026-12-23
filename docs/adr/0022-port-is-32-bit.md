# Build the Native port as a 32-bit program

Decided by the owner on 2026-12-23; supersedes [ADR 0006](0006-windows-x64-first.md) and the arena of [ADR 0015](0015-game-memory-in-a-4gb-arena.md).

The Windows port is a 32-bit x86 program (`i686-pc-windows-msvc`), run on 64-bit Windows. Game code keeps pointers in 4-byte fields, both in asset data and in its own structures, often reaching them by hand offsets (`*(int *)((char *)p + 0x690)`). With 8-byte pointers those layouts break without a warning; with 4-byte pointers they match the PS2's. ADR 0006 rejected 32-bit because the work would be redone for targets that no longer run 32-bit programs. That cost is accepted: macOS, and Linux distributions without 32-bit libraries, need another answer later.

What stays from [ADR 0020](0020-port-memory-below-2gb.md): game RAM and the scratchpad at their PS2 addresses, so the program is linked at a low, fixed base. Large address awareness stays off (the 32-bit default), so every address is below 2 GB, which keeps pointers positive as `int`s. Turning it on later is possible if the host side needs more memory (GPU drivers share the 2 GB), after checking that game memory, stacks and globals stay low.

Consequences:

- `long` is still 32 bits on Windows, so Game code still writes `EE_LONG`.
- LLVM for Windows has no 32-bit AddressSanitizer runtime, so sanitizers run only in CI's Linux job (`-m32`).
- Linux i386 aligns 8-byte struct members to 4, unlike the PS2 and 32-bit Windows. Game code isn't compiled there; a Linux target will need `-malign-double`.
