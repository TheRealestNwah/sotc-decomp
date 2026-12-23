# Keep the whole port process below 2 GB, with game memory at PS2 addresses

Accepted 2026-12-23 after the prototype (`port/runtime/lowmem.c`, `test_lowmem`). It replaces the 4 GB arena of [ADR 0015](0015-game-memory-in-a-4gb-arena.md); the arena stays until the adapters that use it move over.

Game code keeps pointers in 4-byte fields and `int`s, not only in asset data but in globals, stacks and argument passing, which an arena of offsets doesn't cover. The Windows x64 port links without `/LARGEADDRESSAWARE` and at a low image base, so every host address (code, globals, fiber stacks, heap) fits in 32 bits, and maps EE RAM and the scratchpad at their PS2 addresses, so a game pointer is a host pointer. Structures that mirror asset data still declare 4-byte pointers through a macro type.

The cost: it is a Windows trick. Linux has a comparable one; macOS on Apple silicon has none, so that target needs another answer later. Address 0 can't be mapped, so null reads the PS2 tolerated will crash.

Amended 2026-12-23 by [ADR 0022](0022-port-is-32-bit.md): the port is 32-bit, so the 64-bit link options, the `MAP_32BIT` fiber stacks and the arena are gone. The findings below about the low, fixed base and PS2 RAM still hold.

Amended 2026-12-23 (Phase C): game RAM ends at 64 MB (`0x04000000`) on the port, not 32. With all of Game code linked, the program's own code and data take about 14 MB of the low space, which left the heap too small to load the first stage. `iosmemory.c`'s block bound follows under `TARGET_PC`.

## What the prototype showed

- Windows: linking with `/LARGEADDRESSAWARE:NO /BASE:0x400000 /DYNAMICBASE:NO /HIGHENTROPYVA:NO` keeps code, globals, the heap, thread and fiber stacks and every `VirtualAlloc` below 2 GB, and `0x70000000` is free for the scratchpad.
- PS2 RAM can't be mapped from address 0, or even reliably from `0x100000`: the first thread's stack and process data are there before `main`, even in a freshly created suspended process. RAM is therefore a 32 MB static array inside the image, which the OS maps before anything else. Game RAM starts after the port's code and data (about 4 MB for the test, more once Game code is linked) and ends at `0x02000000`, which `iosmemory.c` uses as the upper bound of a valid block. If the port's image grows enough to starve the game's heap, that bound goes behind the build macro and RAM moves above the image.
- Nothing lower is needed: the only literal low addresses in Game code are in KERNEL's print hooks (`0x100000`) and the Loader's module table (`0x1000000`), both replaced on the port. DMA code masks addresses to 28 bits, so game memory and globals stay below `0x10000000`.
- The D3D12 GPU backend and SDL3 audio work in such a process (`test_gs_gpu`, `test_sound_out` and `test_sdk_sg2_sdl`, linked low on a real GPU). All of the port's host memory, drivers included, has to fit in 2 GB.
- Windows AddressSanitizer does not start without the large address space, so sanitized Windows builds skip the low link and `test_lowmem`. CI's sanitized job runs on Linux, where ASan's low memory covers these addresses: there the program is linked `-no-pie` fiber stacks come from `mmap(MAP_32BIT)`, and ASan's use-after-return check is off (it moves locals to a high heap). Linux host `malloc` may return high addresses, so game memory must never come from it.
