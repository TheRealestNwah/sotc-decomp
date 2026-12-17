# SDK adapters

The Native port replaces the Sony SDK routines that Game code calls with its
own implementations, the Platform layer ([ADR 0011](adr/0011-replace-sdk-routines-not-hardware.md)).
Game code keeps calling the same functions on both builds; the port supplies
them on top of the runtime core, the Disc image reader, the Render translator
and the Sound driver. This page lists every SDK routine the Game code calls,
says how the port provides each one, and records the contract the game relies
on, from how the game uses each call.

None of this compiles or runs Game code, so it proceeds alongside matching
([ADR 0003](adr/0003-match-everything-before-porting.md)). Each adapter is
tested on synthetic data in CI. When the matched C is compiled for the port
(milestone M3), every SDK call it makes should already have a tested stand-in.

Implementations are clean-room: written from the game's usage, the behaviour
documented here, and the open-source [ps2sdk](https://github.com/ps2dev/ps2sdk)
where it documents the same interface. No SDK library code or headers are
copied.

## How the inventory was made

- **Game modules.** KERNEL, MANAGER and GAMECORE call the Loader's SDK
  routines by name (KERNEL's symbol table names 845 Loader functions, see
  [binary findings](findings.md#loader-function-map)), and their own linked
  SDK routines (`config/sdk_routines.txt`) the same way. Every reference to an
  SDK routine name in the split assembly, from Game code, was counted: calls,
  and function addresses in data.
- **Loader.** Calls from the Loader's Game code (`0x1000D0` to `0x106BC0`,
  `config/loader_functions.csv`) to its SDK routines.
- Calls from one SDK routine to another (`sceCdRead` calling `sceSifCallRpc`,
  `sinf` calling `__kernel_sinf`) are left out: the port replaces the outer
  routine.

The result is 207 routines. "Called from" below counts the distinct Game code
functions that reference each one, per module.

## Port mappings

- **Covered**: an existing Platform layer piece already does it
  (`port/runtime/ee_kernel.c`, `port/platform/pad.c`, `port/sound/`).
- **New**: an adapter in `port/sdk/` (or the kernel's own file where it needs
  the scheduler's internals), built in the order under [Order of work](#order-of-work).
- **Host libc**: the host C library does the same thing.
- **Matched C**: the SDK routine was linked into a Game module and is already
  Matched C in `src/xff/` (newlib's `rand`, `qsort`, `mktime` and fdlibm's
  float maths). The port compiles that C like Game code, so it behaves like
  the Original's library rather than the host's.
- **Not needed**: network, `host0:` debug I/O, the Loader's exception screen
  and power-off handling. The roadmap compiles network and `host0` code out of
  the port; the rest gets trivial stand-ins so the callers link.

Naming: the kernel's calls keep the `ee_` prefix of `port/runtime/ee_kernel.h`
(`ee_CreateThread`), because names such as `CreateThread` collide with the
host's. `sdk_kernel.h` maps the SDK names onto them for Game code. Library
routines (`sceCdRead`, `scePad2Read`) keep their SDK names, which no host
library uses.

Pointers: Game code compiled for the port passes host pointers into the arena
([ADR 0015](adr/0015-game-memory-in-a-4gb-arena.md)), and the adapters take
host pointers. IOP addresses (IOP heap blocks, `sceCdReadIOPm` and SIF DMA
destinations) stay 32-bit numbers into the port's IOP memory.

### Kernel: threads and semaphores (libkernl)

| Routine | Called from | Port mapping |
| --- | --- | --- |
| `CreateThread` | LOADER 2, KERNEL 1 | Covered: `ee_CreateThread` |
| `StartThread` | LOADER 2, KERNEL 2 | Covered: `ee_StartThread` |
| `DeleteThread` | LOADER 3, KERNEL 1 | Covered: `ee_DeleteThread` |
| `ExitDeleteThread` | LOADER 1 | Covered: `ee_ExitDeleteThread` |
| `TerminateThread` | LOADER 3, KERNEL 1 | Covered: `ee_TerminateThread` |
| `ChangeThreadPriority` | LOADER 8 | Covered: `ee_ChangeThreadPriority` |
| `GetThreadId` | LOADER 9, KERNEL 20 | Covered: `ee_GetThreadId` |
| `SleepThread` | LOADER 3, KERNEL 2 | Covered: `ee_SleepThread` |
| `WakeupThread` | LOADER 2, KERNEL 3 | Covered: `ee_WakeupThread` |
| `iWakeupThread` | KERNEL 1 | Covered: `ee_iWakeupThread` |
| `CancelWakeupThread` | LOADER 1 | Covered: `ee_CancelWakeupThread` |
| `CreateSema` | LOADER 2, KERNEL 3 | Covered: `ee_CreateSema` |
| `DeleteSema` | LOADER 1, KERNEL 1 | Covered: `ee_DeleteSema` |
| `WaitSema` | LOADER 2, KERNEL 47, MANAGER 17 | Covered: `ee_WaitSema` |
| `SignalSema` | KERNEL 46, MANAGER 17 | Covered: `ee_SignalSema` |
| `iSignalSema` | LOADER 2, KERNEL 2 | Covered: `ee_iSignalSema` |
| `ReferSemaStatus` | LOADER 1 | Covered: `ee_ReferSemaStatus` |
| `DelayThread` | KERNEL 2, GAMECORE 1 | New: `ee_DelayThread` on the kernel's virtual clock |

### Kernel: interrupts, caches, debug (libkernl)

| Routine | Called from | Port mapping |
| --- | --- | --- |
| `DIntr` | KERNEL 59 | New: `ee_DIntr` (per-thread interrupt-enable flag; raised causes are held while it is clear) |
| `EIntr` | LOADER 2, KERNEL 59 | New: `ee_EIntr` |
| `AddIntcHandler` | KERNEL 1 | New: `ee_AddIntcHandler`, handlers raised by the host frame loop |
| `RemoveIntcHandler` | LOADER 1 | New: `ee_RemoveIntcHandler` |
| `EnableIntc` | KERNEL 1 | New: `ee_EnableIntc` |
| `DisableIntc` | LOADER 1 | New: `ee_DisableIntc` |
| `FlushCache` | LOADER 6, KERNEL 14, MANAGER 1 | New, no-op: the host has coherent memory |
| `SetDebugHandler` | LOADER 1 | Not needed: the Loader's exception screen; no-op returning 0 |
| `iGetCop0` | LOADER 2 | Not needed: only the exception screen reads COP0; returns 0 |

### Kernel: file I/O (libkernl fileio)

| Routine | Called from | Port mapping |
| --- | --- | --- |
| `sceOpen` | LOADER 1 | New: `cdrom0:` paths open Disc image files read-only; `host0:` and others fail with a negative error |
| `sceClose` | LOADER 1 | New |
| `sceRead` | LOADER 1 | New |
| `sceLseek` | LOADER 1 | New |
| `sceLseek64` | LOADER 1 | New |
| `sceGetstat` | LOADER 1 | New: size of a `cdrom0:` file |
| `sceWrite` | LOADER 1 | Not needed: `host0:` debug output only; fails with a negative error |
| `sceMkdir` | LOADER 1 | Not needed (`host0:`); fails with a negative error |
| `sceRemove` | LOADER 1 | Not needed (`host0:`); fails with a negative error |
| `sceRmdir` | LOADER 1 | Not needed (`host0:`); fails with a negative error |
| `sceChstat` | LOADER 1 | Not needed (`host0:`); fails with a negative error |
| `sceDevctl` | LOADER 1 | Not needed: power-off path (`pfs:`, `dev9x:`); returns 0 |
| `sceFsReset` | LOADER 1 | New, no-op |
| `scePrintf` | LOADER 1 | Host stdio (debug log) |

### SIF, RPC and IOP services (libkernl sif/sifrpc/sifcmd)

| Routine | Called from | Port mapping |
| --- | --- | --- |
| `sceSifInitRpc` | LOADER 6, KERNEL 4 | New, no-op after the first call |
| `sceSifBindRpc` | LOADER 1, KERNEL 2 | New: looks the server id up in the in-process server table; sets `serve` at once |
| `sceSifCallRpc` | LOADER 1, KERNEL 10 | New: runs the server's function in-process; nowait calls complete before returning, then the end function runs |
| `sceSifCheckStatRpc` | KERNEL 1 | New: always 0 (calls complete synchronously) |
| `sceSifSetDma` | LOADER 1, KERNEL 1 | New: copies EE memory into IOP memory at once; returns a nonzero id |
| `sceSifDmaStat` | LOADER 1, KERNEL 1 | New: always -1 (transfer finished) |
| `sceSifInitIopHeap` | LOADER 5, KERNEL 1 | New, no-op |
| `sceSifAllocIopHeap` | KERNEL 1 | New: allocator over the port's 2 MB IOP memory |
| `sceSifFreeIopHeap` | LOADER 2, KERNEL 1 | New |
| `sceSifQueryTotalFreeMemSize` | KERNEL 1 | New |
| `sceSifAllocSysMemory` | LOADER 1, MANAGER 1 | New: same allocator (type 0 from the bottom, 1 from the top, 2 at an address) |
| `sceSifFreeSysMemory` | LOADER 1 | New |
| `sceSifLoadModule` | LOADER 2 | New: records the module name; IOP modules are replaced by in-process servers (ADR 0011) |
| `sceSifLoadModuleBuffer` | LOADER 1 | New: same |
| `sceSifLoadFileReset` | LOADER 1 | New, no-op |
| `sceSifRebootIop` | LOADER 2 | New: resets the IOP memory and servers; returns 1 |
| `sceSifSyncIop` | LOADER 2 | New: returns 1 |
| `sceSifSearchModuleByName` | LOADER 1 | New: id of a recorded module, or -1 |
| `sceSifStopModule` | LOADER 1 | New |
| `sceSifUnloadModule` | LOADER 1 | New |
| `sceSifMInitRpc` | LOADER 1, KERNEL 1 | Not needed: libmrpc, network only |

### libcdvd

| Routine | Called from | Port mapping |
| --- | --- | --- |
| `sceCdInit` | LOADER 1, KERNEL 1 | New, over `port/disc`: returns 1 |
| `sceCdMmode` | LOADER 1, KERNEL 1 | New: records the media mode; returns 1 |
| `sceCdSearchFile` | KERNEL 5 | New: `disc_find_file` |
| `sceCdRead` | KERNEL 1 | New: reads at once into EE memory; returns 1 |
| `sceCdReadIOPm` | KERNEL 1 | New: reads into the port's IOP memory |
| `sceCdSync` | KERNEL 2 | New: 0 (no read in flight) |
| `sceCdGetError` | KERNEL 2 | New: 0, or `SCECdErREAD` (0x30) after a read past the image |
| `sceCdStatus` | KERNEL 2 | New: `SCECdStatPause` (0x0A) with a disc open |
| `sceCdDiskReady` | KERNEL 2 | New: `SCECdComplete` (2) with a disc open, else `SCECdNotReady` (6) |
| `sceCdReadClock` | KERNEL 1 | New: host clock as BCD in Japan time, or a fixed clock for Reference runs |
| `sceCdPOffCallback` | LOADER 1 | New: stores the callback; the host calls it when the window closes |
| `sceCdPowerOff` | LOADER 1 | Not needed: returns 1 with status 0 |

### libpad2, libvib, libdbc

| Routine | Called from | Port mapping |
| --- | --- | --- |
| `scePad2Init` | LOADER 1 | New, over `pad.c` |
| `scePad2CreateSocket` | LOADER 1 | New: socket per port, pad 0 from the host's input |
| `scePad2GetState` | LOADER 1 | New: `scePad2StateStable` (1) when a pad is connected |
| `scePad2GetButtonProfile` | LOADER 1 | New: DualShock 2 profile, 4 bytes |
| `scePad2Read` | LOADER 2 | New: report bytes 2..19 of `pad_report` (18 bytes, buttons active-low) |
| `sceVibSetActParam` | LOADER 1 | New: forwards motor levels to the host's rumble |
| `sceDbcInit` | LOADER 1 | New, no-op (DBCMAN is replaced) |

### libgraph, libdma, libpkt

| Routine | Called from | Port mapping |
| --- | --- | --- |
| `sceGsResetGraph` | LOADER 1, KERNEL 3 | New: sets the display mode in the GS privileged registers the Render translator reads |
| `sceGsResetPath` | LOADER 1, KERNEL 1 | New, no-op |
| `sceGsSyncPath` | LOADER 11, KERNEL 2 | New: 0 (paths drain synchronously) |
| `sceGsSyncV` | LOADER 2 | New: blocks the thread until the next vsync; returns the field |
| `sceGsSwapDBuff` | LOADER 2 | New: writes the display and draw environments for the field |
| `sceGsPutDrawEnv` | LOADER 7 | New: sends the environment's GIF packet to the translator |
| `sceGsSetDefDBuff` | LOADER 1 | New: fills the double-buffer structure |
| `sceGsSetDefDrawEnv` | LOADER 1 | New: fills the draw environment |
| `sceGsSetDefAlphaEnv` | LOADER 5 | New |
| `sceGsSetDefTexEnv` | LOADER 2 | New |
| `sceGsSetHalfOffset` | LOADER 2 | New |
| `sceGsSetDefLoadImage` | KERNEL 1 | New: builds the image-transfer packet |
| `sceGsExecLoadImage` | KERNEL 1 | New: sends it to the translator |
| `sceGsGetIMR` | KERNEL 4 | New: GS interrupt mask, kept by the port |
| `sceGsPutIMR` | KERNEL 4 | New |
| `isceGsPutIMR` | KERNEL 1 | New |
| `sceDmaReset` | LOADER 2 | New, no-op |
| `sceDmaGetChan` | LOADER 5 | New: a channel handle |
| `sceDmaSend` | LOADER 4 | New: walks the DMA chain and feeds the translator |
| `sceDmaSync` | LOADER 1 | New: 0 |
| `sceVif1PkInit` | LOADER 4 | New: packet builder (pure C) |
| `sceVif1PkReset` | LOADER 4 | New |
| `sceVif1PkCnt` | LOADER 4 | New |
| `sceVif1PkEnd` | LOADER 4 | New |
| `sceVif1PkOpenDirectCode` | LOADER 4 | New |
| `sceVif1PkCloseDirectCode` | LOADER 4 | New |
| `sceVif1PkOpenGifTag` | LOADER 4 | New |
| `sceVif1PkCloseGifTag` | LOADER 4 | New |
| `sceVif1PkAddGsData` | LOADER 4 | New |
| `sceVif1PkTerminate` | LOADER 4 | New |

### libmc2 (saves)

| Routine | Called from | Port mapping |
| --- | --- | --- |
| `sceMc2Init` | KERNEL 1 | New: memory card folders (ADR 0013), `sdk_mc2.c` |
| `sceMc2End` | KERNEL 1 | New |
| `sceMc2CreateSocket` | KERNEL 1 | New |
| `sceMc2DeleteSocket` | KERNEL 1 | New |
| `sceMc2Sync` | KERNEL 2 | New: hands back the one pending result |
| `sceMc2GetInfo` | KERNEL 1 | New: free clusters of the 8 MB card |
| `sceMc2GetDir` | KERNEL 1 | New |
| `sceMc2Chdir` | KERNEL 1 | New |
| `sceMc2Mkdir` | KERNEL 1 | New |
| `sceMc2CreateFile` | KERNEL 1 | New |
| `sceMc2Delete` | KERNEL 1 | New |
| `sceMc2ReadFile` | KERNEL 1 | New |
| `sceMc2WriteFile` | KERNEL 1 | New: crash-safe replace |
| `sceMc2Format` | KERNEL 1 | New |
| `sceMc2Unformat` | KERNEL 1 | New |

### Network: libinet, libnet, netcnfif (compiled out)

| Routine | Called from | Port mapping |
| --- | --- | --- |
| `sceInetCreate` | KERNEL 1 | Not needed |
| `sceInetOpen` | KERNEL 1 | Not needed |
| `sceInetClose` | KERNEL 1 | Not needed |
| `sceInetSend` | KERNEL 1 | Not needed |
| `sceInetRecv` | KERNEL 3 | Not needed |
| `sceInetName2Address` | KERNEL 1 | Not needed |
| `sceInetAddress2Name` | LOADER 1 | Not needed |
| `sceInetAddress2String` | LOADER 1 | Not needed |
| `sceInetCtlSetAutoMode` | LOADER 1 | Not needed |
| `sceInetCtlUpInterface` | LOADER 1 | Not needed |
| `sceLibnetInitialize` | LOADER 1, KERNEL 1 | Not needed |
| `sceLibnetRegisterHandler` | LOADER 1, KERNEL 1 | Not needed |
| `sceLibnetSetConfiguration` | LOADER 1 | Not needed |
| `sceLibnetTerminate` | KERNEL 1 | Not needed |
| `sceLibnetWaitGetAddress` | LOADER 1 | Not needed |
| `sceLibnetWaitGetInterfaceID` | LOADER 1 | Not needed |
| `sceNetcnfifAllocWorkarea` | LOADER 1 | Not needed |
| `sceNetcnfifCheck` | LOADER 1 | Not needed |
| `sceNetcnfifDmaCheck` | LOADER 1 | Not needed |
| `sceNetcnfifGetAddr` | LOADER 1 | Not needed |
| `sceNetcnfifGetResult` | LOADER 1 | Not needed |
| `sceNetcnfifLoadEntry` | LOADER 1 | Not needed |
| `sceNetcnfifSendIOP` | LOADER 1 | Not needed |
| `sceNetcnfifSetEnv` | LOADER 1 | Not needed |
| `sceNetcnfifSetFNoDecode` | LOADER 1 | Not needed |
| `sceNetcnfifSetup` | LOADER 1 | Not needed |

### libc (newlib)

| Routine | Called from | Port mapping |
| --- | --- | --- |
| `memcpy` | LOADER 2, KERNEL 11, MANAGER 14, GAMECORE 5 | Host libc |
| `memmove` | LOADER 1, KERNEL 1 | Host libc |
| `memset` | LOADER 4, KERNEL 16, MANAGER 78, GAMECORE 90 | Host libc |
| `memcmp` | MANAGER 4, GAMECORE 15 | Host libc |
| `strlen` | LOADER 6, KERNEL 11, MANAGER 32, GAMECORE 2 | Host libc |
| `strcpy` | LOADER 1, KERNEL 7, MANAGER 5, GAMECORE 1 | Host libc |
| `strncpy` | LOADER 4, KERNEL 1 | Host libc |
| `strcat` | KERNEL 4, MANAGER 4 | Host libc |
| `strcmp` | LOADER 3, KERNEL 2, MANAGER 33, GAMECORE 6 | Host libc |
| `strncmp` | LOADER 1, KERNEL 3, MANAGER 1 | Host libc |
| `strchr` | MANAGER 2 | Host libc |
| `strrchr` | MANAGER 2 | Host libc |
| `strstr` | KERNEL 2, MANAGER 1, GAMECORE 1 | Matched C (KERNEL), or host libc: same results |
| `sprintf` | LOADER 2, KERNEL 4 | Host libc |
| `vsprintf` | LOADER 4, KERNEL 4, MANAGER 11, GAMECORE 2 | Host libc |
| `sscanf` | LOADER 1, KERNEL 1, GAMECORE 2 | Host libc |
| `printf` | LOADER 12, KERNEL 2 | Host stdio (debug log) |
| `atof` | KERNEL 1, MANAGER 1 | Host libc |
| `atol` | MANAGER 1 | Host libc (32-bit `long` on the EE: see the notes) |
| `div` | KERNEL 65, MANAGER 251, GAMECORE 365 | Matched C (KERNEL) |
| `rand` | MANAGER 3, GAMECORE 2 | Matched C (MANAGER): newlib's generator, not the host's |
| `qsort` | MANAGER 1, GAMECORE 1 | Matched C (MANAGER): newlib's order for equal keys, not the host's |
| `mktime` | KERNEL 1 | Matched C (KERNEL), with its static `func_00030460` |
| `difftime` | GAMECORE 1 | Matched C (GAMECORE) |
| `malloc` | LOADER 1, KERNEL 2 | New: `ee_malloc`, an allocator in the arena's host region (ADR 0015), not host `malloc` |
| `memalign` | LOADER 1 | New: `ee_memalign` |
| `free` | LOADER 2, KERNEL 2 | New: `ee_free` |

### libm (newlib's float fdlibm)

| Routine | Called from | Port mapping |
| --- | --- | --- |
| `sinf` | KERNEL 6 | Matched C (KERNEL) |
| `cosf` | KERNEL 6 | Matched C (KERNEL) |
| `sqrtf` | KERNEL 1 | Matched C (KERNEL) |
| `sqrt` | KERNEL 2 | Matched C (KERNEL) |
| `acosf` | KERNEL 1 | Matched C (KERNEL) |
| `asinf` | KERNEL 1 | Matched C (KERNEL) |
| `atanf` | KERNEL 1 | Matched C (KERNEL) |
| `atan2f` | KERNEL 2 | Matched C (KERNEL) |
| `fmodf` | KERNEL 1 | Matched C (KERNEL) |
| `powf` | KERNEL 5, MANAGER 2, GAMECORE 17 | Matched C (KERNEL) |
| `floorf` | MANAGER 1 | Matched C (KERNEL) |
| `rintf` | MANAGER 2 | Matched C (MANAGER) |

### libgcc (compiler helpers)

| Routine | Called from | Port mapping |
| --- | --- | --- |
| `fptodp` | KERNEL 6, MANAGER 4, GAMECORE 26 | Native arithmetic; matched C that names them changes for the port (see the notes) |
| `dptofp` | KERNEL 5, MANAGER 1, GAMECORE 12 | Same |
| `dpadd` | KERNEL 10, GAMECORE 8 | Same |
| `dpsub` | KERNEL 4, GAMECORE 9 | Same |
| `dpmul` | KERNEL 7, GAMECORE 11 | Same |
| `dpdiv` | KERNEL 11, GAMECORE 1 | Same |
| `dpcmp` | KERNEL 7, GAMECORE 9 | Same |
| `dptoli` | KERNEL 4, GAMECORE 1 | Same |
| `litodp` | KERNEL 12 | Same |
| `__muldi3` | KERNEL 3, GAMECORE 6 | Native arithmetic |
| `__udivdi3` | KERNEL 4 | Native arithmetic |
| `__umoddi3` | KERNEL 1 | Native arithmetic |
| `__floatdisf` | KERNEL 3, GAMECORE 1 | Native arithmetic |
| `__floatdidf` | KERNEL 4 | Native arithmetic |
| `__fixunssfdi` | GAMECORE 2 | Native arithmetic |
| `__main` | LOADER 1 | Not needed: the host runs constructors |

## Contracts by library

### Kernel

Threads and semaphores are done (`ee_kernel`, [ADR 0014](adr/0014-ee-threads-as-fibers.md)).
What the rest of the game relies on:

- **`DelayThread(usec)`** blocks the calling thread for at least `usec`
  microseconds. GAMECORE's demo code waits 1,000,000 (one second, while the
  scheduler is stopped), and KERNEL's disc-retry loops wait 0x823 between
  checks. The port keeps a virtual clock the host advances (one NTSC field per
  vsync), so the wait ends at the same point in every run.
- **`DIntr`/`EIntr`.** `DIntr` returns whether interrupts were enabled, and
  callers re-enable only when it returned nonzero (`Sg2RemoteSend` and the 58
  other KERNEL callers). The port keeps the flag per thread, as the EE saves
  the status register with each thread's context, and the host has its own.
  A cause raised while the running context has interrupts disabled is held
  and delivered when `EIntr` enables them again; a thread that blocks with
  interrupts disabled doesn't hold them back from the rest.
- **`AddIntcHandler(cause, handler, 0)` and `EnableIntc(cause)`.** KERNEL
  installs exactly two handlers through `iosAddIntcHandler`: cause 0 (GS,
  `bootGPThread`) and cause 2 (vblank start, the scheduler). The host frame
  loop raises them with `ee_kernel_interrupt`. The Loader removes all of them
  again with `DisableIntc` and `RemoveIntcHandler` on a reset. Handlers return
  0; only one handler per cause is ever installed, so chain order is not
  exercised.
- **`FlushCache(0)`** precedes every DMA send and every SIF DMA. Host memory is
  coherent, so it does nothing.
- `SetDebugHandler` and `iGetCop0` belong to the Loader's exception screen,
  which the port does not have.

### File I/O

The Loader's `LoaderSysF*` wrappers call `sceOpen`, `sceRead`, `sceLseek`,
`sceLseek64`, `sceClose` and `sceGetstat`. With the CD boot mode
(`LoaderSysCheckCDBootMode() == 0`, the retail case) the only paths they get
are `cdrom0:\...;1`:

- KERNEL's `IosLoadIrxSimulation` loads `MODULES\LIBSD.IRX`, `SG2IOPM1.IRX`
  and `MODULES\MC2_D.IRX` through `iosLoadIopModule`, which opens the file,
  takes its size from `sceGetstat`, reads it whole and hands it to
  `sceSifLoadModuleBuffer`.
- `iosCdStInit` opens its stream file through `LoaderSysFOpen` only for a
  `host0:` name; `cdrom0:` streams go through libcdvd.

So the port opens `cdrom0:` paths read-only on the Disc image, with the same
name rules as `sceCdSearchFile`. `sceOpen` returns a descriptor of 0 or more,
or a negative value on failure; `sceRead` returns the bytes read; `sceLseek`
returns the new position; `sceGetstat` fills the size at byte 8 of the stat
block (`iosLoaderFOpen` reads it there) and returns 0. `host0:` and every
write call fail, which is what the game's retail paths expect never to reach.

### SIF, RPC and IOP services

On the PS2 these reach programs on the IOP. The port has no IOP: it keeps a
2 MB IOP memory and a table of in-process RPC servers, and the
modules the game loads are replaced by those servers ([ADR 0011](adr/0011-replace-sdk-routines-not-hardware.md),
[ADR 0012](adr/0012-audio-via-a-working-port-of-the-sound-driver.md)).

- **Binding.** `Sg2RemoteInit` calls `sceSifBindRpc(&client, 0x11223344, 0)`
  and loops, spinning, until the client structure's `serve` field (offset
  0x24 in the 0x28-byte structure) is nonzero; it gives up only if the call
  returns a negative value. The port fills `serve` during the call when the
  server exists, so the loop ends at once.
- **Calls.** `Sg2RemoteTickProc` sends every queued command each tick with
  `sceSifCallRpc(&client, 0, 1 /* no wait */, cmds, n * 16, status, 0x190, 0, 0)`
  and reads the 0x190-byte status block on the next tick;
  `Sg2RemoteSyncStatus` polls `sceSifCheckStatRpc`. The port runs the server
  function during the call (for the Sound driver: `sg2drv_rpc`, then its
  transfer queue, as docs/sound-driver.md describes), copies the reply, calls
  the end function if one was given, and returns 0. `sceSifCheckStatRpc`
  then reports 0 (not busy). The reply the game reads one tick later is the
  same as on the PS2, where the call had completed by then too.
- **The other clients** are the network module (`InitNet`, server
  0x7FFFFFFE, only in the network boot mode), the USB keyboard and mouse
  (`iosKeybdInit` sets their enable flag to 0 and never binds) and the
  Loader's USB serial console (`usbSerialSysInit`). None of them gets a
  server; binding one returns 0 and leaves `serve` null.
- **IOP memory.** KERNEL's `sndBDOpen` takes sound bank memory with
  `sceSifAllocIopHeap` and fills it through `iosEE2IopRequest`, which does
  `sceSifSetDma` and spins until `sceSifDmaStat` returns a negative value.
  MANAGER's ADPCM stream setup takes three buffers with
  `sceSifAllocSysMemory(0, size, 0)` and treats 0 as failure.
  `iosIopRead` reads sectors into IOP memory with `sceCdReadIOPm`. The port's
  IOP memory is the same 2 MB the Sound driver reads its addresses from; the
  allocator returns addresses inside it and 0 on failure; `sceSifSetDma`
  copies at once and returns a nonzero id; `sceSifDmaStat` returns -1.
- **Modules.** `sceSifRebootIop`, `sceSifLoadModule` (the Loader's
  `IOPRP300.IMG` and its six modules) and `sceSifLoadModuleBuffer` succeed
  without loading anything; the Loader treats a negative `sceSifLoadModule`
  result as fatal and loops on `sceSifRebootIop` and `sceSifSyncIop` until
  they return nonzero. The port remembers loaded module names so
  `sceSifSearchModuleByName` and the unload calls behave consistently.

### libcdvd

The game reads everything from the disc through two paths in KERNEL's
`ioscd.c`:

- **The stream** (`iosCdStInit`, `iosCdStRead`, used by MANAGER's sheet file
  system for `NICO.DAT`): `sceCdSearchFile` finds the file once and its LSN is
  kept; reads are `sceCdRead(lsn, 16, buf, mode)` into a 32 KB cache, retried
  while the call returns anything but 1, then `sceCdSync(0)` (blocking) and
  `sceCdGetError()`, retried while it is nonzero.
- **IOP reads** (`iosIopRead`): `sceCdReadIOPm(lsn, sectors, iop_addr, mode)`,
  retried while it returns 0, then the same sync and error check.

Both retry paths, on a failed read, poll `sceCdDiskReady(1)` until it returns 2
and `sceCdStatus()`, and treat status 1 (tray open) or five polls of status 0
(stopped) as a disc swap: they wait for the disc with `sceCdDiskReady(0)` and
re-find the stream file until its LSN matches the one they kept.

The port reads synchronously from the Disc image:

- `sceCdInit(0)` and `sceCdMmode(2)` (DVD) return 1.
- `sceCdSearchFile(file, name)` returns 1 and fills the LSN, size and name
  (the first 32 bytes of the `sceCdlFILE` layout: LSN, size, a 16-byte name,
  8 date bytes, which the port leaves zero), or returns 0.
- `sceCdRead` and `sceCdReadIOPm` read the sectors before returning and
  return 1; the read mode (retry count, speed, data pattern) is ignored.
  A read past the end of the image, or an IOP range outside IOP memory, also
  returns 1 but sets the error that `sceCdGetError` reports (0x30, a read
  error), as a failed read would on the PS2.
- `sceCdSync(mode)` returns 0 (nothing in flight) in both modes.
- `sceCdDiskReady(mode)` returns 2 (ready) and `sceCdStatus()` returns 0x0A
  (paused) while an image is open. The disc-swap loops are never entered.
- `sceCdReadClock(clock)` returns 1 and fills the 8-byte clock: status 0,
  then second, minute, hour, a pad byte, day, month and year since 2000, all
  BCD, in Japan time (UTC+9), as the PS2's clock keeps it. KERNEL's idle
  thread stores it raw, and `iosGetClockSecond` feeds the BCD bytes to
  `mktime` undecoded ([#1575](https://github.com/TheRealestNwah/sotc-decomp/issues/1575)).
  The port keeps that; Reference runs set a fixed clock so replays agree.
- `sceCdPOffCallback` stores the power-off callback; `sceCdPowerOff` reports
  success.

Reads complete before the call returns, so the calling thread doesn't block
where it would on the PS2, and other threads don't run during the read. Same
inputs still give the same run (ADR 0014). Whether boot-to-title depends on
reads taking time is a question for the Reference run (see
[open questions](#open-questions-for-the-owner)).

### libpad2, libvib, libdbc

Only the Loader's `padSys*` code calls libpad2; MANAGER reads the result
through `padSysGet`:

- `padsysInit` calls `scePad2Init(0)` and creates sockets for ports 0 and 1
  with `scePad2CreateSocket({2, port, 0}, buffer)`.
- `padSysTickProc`, every tick, reads `scePad2GetState(socket)` and treats 1
  as ready. On the first ready tick it reads the 4-byte button profile with
  `scePad2GetButtonProfile`; afterwards `scePad2Read(socket, data)`, whose
  first two bytes are the digital buttons, active low, which it masks with the
  profile; bytes 2 to 5 are the sticks, replaced by 0x7F when profile byte 2 is
  0 (no analog sticks).
- `padSysReadForLoader` treats a negative `scePad2Read` result as no pad.
- `padSysVibSetAcrParam` calls `sceVibSetActParam(socket, 1, {3}, 2, data)`:
  profile 3 (both motors), small motor on/off in bit 0 of data byte 0, big
  motor level in the next 8 bits.

The port maps port 0 to the host's input (`pad_map`, `pad_report`) and port 1
to no pad. `scePad2Read` gives the DualShock 2 report without its two header
bytes, 18 bytes: buttons, RX, RY, LX, LY, then the 12 pressures, and returns
18. The profile is `FF FF FF FF`: every button, both sticks and the pressures.
`scePad2GetState` returns 1 for a connected pad and 0 otherwise.
`sceDbcInit` does nothing (DBCMAN is the IOP side of libpad2).

### libgraph, libdma, libpkt

Two parts of the game use them:

- **The Loader's own display** (`ReinitDisp`, `Sync`, `PutFont`,
  `LoaderSysDrawSprite` and the `Set*Environment` functions): a double-buffered
  display (`sceGsResetGraph(0, 1, 2, 0)`, NTSC interlaced field mode)
  with `sceGsSetDefDBuff`, environments built by the `sceGsSetDef*` helpers and
  sent with `sceGsPutDrawEnv`, and sprites and font quads built with libpkt's
  VIF1 packet builders and sent with `sceDmaSend` on the VIF1 channel.
  `sceGsSyncPath(0, 0)` comes before each environment change;
  `sceGsSyncV(0)` waits for vsync and its result picks the field.
- **KERNEL's renderer setup** (`InitGp`, `ClearVRAM`, `iosResetGraph`,
  `iosGsChangeMode`, `bootGPThread`): `sceGsResetPath`, `sceGsResetGraph`,
  a VRAM clear through `sceGsSetDefLoadImage` and `sceGsExecLoadImage`, and
  the GS interrupt mask through `sceGsGetIMR`/`sceGsPutIMR` (the interrupt
  handler masks everything with `isceGsPutIMR(0xFF00)` and restores the old
  mask). KERNEL's frame DMA itself writes the DMA and GS registers directly
  (`iosDmaSendPath1..3`, `*(volatile long *)0x12001000`); that is Game code
  behind the build macro ([ADR 0005](adr/0005-port-in-this-repo-on-the-same-source.md)),
  not an SDK call.

The port gives these routines one GS state shared with the Render translator:

- the GS privileged registers (`PMODE`, `DISPFB`, `DISPLAY`, `CSR`, `IMR`),
  which `sceGsResetGraph`, `sceGsSwapDBuff` and the IMR calls write and the
  translator's display composition reads;
- a sink for GIF data, which `sceGsPutDrawEnv`, `sceGsExecLoadImage` and
  `sceDmaSend` feed (`gs_translator_gif`, PATH 3; a VIF1 chain's DIRECT
  payloads go to PATH 2).

The `sceGsSetDef*` helpers and the libpkt builders only write memory, so the
port implements them as plain C with the GS register encodings, checked by
tests against hand-computed register values. `sceGsSyncPath` and `sceDmaSync`
return 0 because every send is consumed before it returns. `sceGsSyncV` blocks
the thread until the host's next vsync and returns the field
(0 even, 1 odd) the display shows next.

The register values the port's `sceGsSetDef*` helpers choose, where the game's
usage doesn't pin them down:

- Buffers are laid out from page 0: draw buffer 0, draw buffer 1, then depth.
  `disp[id]` shows the buffer `draw<id>` doesn't draw to, so
  `sceGsSwapDBuff(db, id)` shows the frame just finished.
- The drawing offset centres the buffer on (2048, 2048);
  `sceGsSetHalfOffset` takes the buffer size from the environment's scissor
  and moves half a pixel down for the odd field.
- `DISPLAY` starts at (636, 50) interlaced or (636, 25) progressive, with
  `MAGH` = 2560 / width - 1.
- A depth test of 0 means no depth: `ALWAYS` with writes masked.
- `sceGsSetDefTexEnv` always sends `TEXFLUSH` and clamps both directions;
  the game overwrites `TEX1` and `CLAMP` where it wants others.
- `sceGsExecLoadImage` sends the image in GIF tags of at most 0x7FFF qwords
  and pads the last qword instead of reading past the image.

`sceDmaSend(chan, addr)` takes the DMA address the game computes (bit 31 for
the scratchpad, as `PutFont`'s `(pBase & 0x3FF0) | 0x80000000`) and walks the
source chain in the arena, refusing data that isn't committed, a call stack
deeper than the hardware's two, and chains of over 2^20 tags. On the VIF1
channel (with `CHCR.TTE`, which the Loader sets, each tag's upper half too)
a VIF1 decoder passes DIRECT and DIRECTHL data to PATH 2 and skips every
other code by its length; UNPACK, MPG and the microprogram calls are counted
but not modelled, since the game's VU1 work goes through KERNEL's own DMA
code, not libdma. The libpkt builders put the DIRECT code in a qword's last
word so its data starts aligned, set each GIF tag's `NLOOP` from the data
added (padding odd REGLIST data), and set each DMA tag's `QWC` when the next
tag opens or the packet is terminated.

### libmc2

KERNEL's `iosmc.c` is the only caller. `iosMcInit` creates a socket per
memory card slot (`sceMc2CreateSocket` with type 2, port 2 or 3, slot 0) and
calls `sceMc2Sync(0, 0)`; `iosMcEnd` syncs and deletes them. Every other
call is a synchronous one, whose result the wrapper keeps the low 16 bits
of and maps through a 22-entry table (`D_000406E8`) to the game's own
codes: `ENODEV` 1, `ENEW_DEVICE` 2, `EFORMAT` 3, `EFILE_BROKEN` 4,
`EDEVICE_BROKEN` 5, `ENOENT` 6, `EEXIST` 7, anything else 8.
`sceMc2ReadFile`/`WriteFile` count as success when not negative. MANAGER's
`mcManager` thread issues them for the game's requests; GAMECORE's boot
retries `mcGetInfo` while it returns 2 (new card), and looks for Ico saves
with `GetDir("/*ico", offset, 5, ...)` five at a time. The save itself is
`/BASCUS-97472nico/` holding `BASCUS-97472nico` (slots of 0x5800 bytes
after a 0x800 header) and its icon files (GAMECORE names `icon.sys` and
`boy_blk.ico`); MANAGER sizes it in
1 KB clusters (`mcMainNeedCluster`) against `GetInfo`'s free count.

In the Loader, each synchronous call is its `...Async` routine followed by
`sceMc2Sync`; an `...Async` call made while another command's result is
still uncollected fails with `0x81010010` (`EBUSY`), and errors carry the
prefix `0x8101`. The port keeps that structure (`sdk_mc2.c`):

- **Cards are folders** under a save root the host sets
  (`sdk_mc2_set_root`; with SDL, `platform_save_root` gives the platform's
  per-user data folder, `%APPDATA%\sotc` on Windows): `memcard0` for port 2, `memcard1` for port 3. Each
  card directory is a host folder and each file is byte-identical to the
  card's. A card folder that doesn't exist yet reads as a blank formatted
  card; it is created by the first write. An unformatted card is a
  `memcardN.unformatted` marker beside it. `sdk_mc2_insert` puts cards in
  and takes them out; card 0 starts inserted and card 1 out.
- **Names.** Card entry names are up to 31 bytes. Bytes a host can't keep
  in a name (`\ / : * ? " < > |`, `%`, controls, everything over 0x7E,
  such as Shift-JIS), a leading space, a trailing dot or space and the
  first letter of a Windows device name (`CON`, `COM1`, ...) are written
  `%XX`. Host entries whose names that mapping can't have produced (other
  escapes, the `%tmp` temporary files) are not card entries: they are not
  listed or counted. Paths resolve `.` and `..` on the card (`..` at the
  root stays there), so no command reaches outside its card folder.
- **Results.** Commands return 0 or a byte count, or `0x8101xxxx` with
  `ENOENT` (missing entry or parent), `ENOTDIR` (a file as a directory),
  `EEXIST`, `ENOTEMPTY` (deleting a directory with entries), `ENOSPC`,
  `EINVAL` (reading or writing a directory, negative offsets),
  `ENAMETOOLONG` (a path of 128 bytes or more, or a name over 31), `ENODEV`
  (no card or no save root), `EFORMAT` (unformatted card), `EID` (bad
  socket), `EINIT` (before `sceMc2Init`), `ENFILE` (more than 8 sockets).
  Host I/O failures give `EDEVICE_BROKEN`. The first `GetInfo` after a card
  goes in reports `ENEW_DEVICE` (with the info filled), as the game expects.
- **Capacity.** The 8 MB card has 8000 allocatable 1 KB clusters. A file
  takes its size in clusters; a directory takes one cluster per two
  entries, `.` and `..` included, so a blank card has 7999 free and the
  game's directory with one file takes three. `GetInfo` reports the free
  count in its third word (the only one the game reads); `Mkdir`,
  `CreateFile` and `WriteFile` fail with `ENOSPC` when they would need more.
- **Listings.** `GetDir` matches `*` and `?` in the pattern's last part,
  lists `.` and `..` first in a subdirectory but not at the root, and
  returns 56-byte entries (dates in Japan time from the host's times,
  attributes `0x8417` for files and `0x8427` for directories, a
  directory's size being its entry count).
- **Crash-safe writes.** `WriteFile` (which grows a file written past its
  end, zero-filling any gap) and `CreateFile` write a `%tmp` file beside
  the target, flush it, and rename it over the target, so a crash leaves the
  old or the new file. Leftover temporary files are overwritten by the next
  write and removed with their directory.
- **Asynchronous calls.** Every command runs to completion when issued; its
  result waits for `sceMc2Sync` or `sceMc2CheckAsync` (which return 1 with
  it, or -1 when none is pending). As on the PS2, issuing a command (async
  or sync) before collecting the last result fails with `EBUSY`.
- **The request pool of #1219** is Game code, not libmc2: MANAGER's two
  0x30-byte request slots (`B_0014DB50`) in front of `mcManager`. The
  adapter can't change it; the Native port's fix for an exhausted pool
  (an explicit failure before any request store) belongs to the matched C
  at M3, see
  [findings (#1219)](findings.md#memory-card-request-pool-exhaustion-1219);
  the issue stays open until then. libmc2's own limit, one uncollected
  command, is kept and tested.

Deviations from a real card, all invisible to the game's use:

- Entries list sorted by name, where the card lists them in creation order.
- Names that differ only in case are one entry on Windows and macOS (their
  file systems ignore case); the card keeps them apart.
- Format and Unformat erase the card folder outright, as the card does.
- `sceMc2Sync`'s command numbers (`SDK_MC2_CMD_*`) and `GetInfo`'s other
  three words are the port's own; the game reads neither.
- Importing PCSX2 cards or `.psu`/`.max` saves is out of scope; a tool
  could copy their files into a card folder later.

### libc, libm, libgcc

- The Loader's newlib (`memcpy`, `strlen`, `sprintf`, `sscanf`, ...) becomes
  the host C library. `atol` returns a 32-bit `long` on the EE; Game code that
  stores its result in an `int` is unaffected.
- `malloc`, `memalign` and `free` (the Loader's module loader and KERNEL's PCM
  output buffers) must return arena memory, because those buffers end up in
  game structures as 32-bit pointers (ADR 0015). The port gives them an
  allocator over the arena's host region.
- Library code linked into the Game modules is already Matched C and is
  compiled like Game code. That matters for `rand` (newlib's sequence, which
  Reference runs depend on) and `qsort` (the order of equal keys is
  implementation-defined), and keeps fdlibm's float results; ADR 0018's
  tolerances cover the remaining float differences.
- libgcc's soft-double helpers become native `double` arithmetic. A few
  matched functions call them by name (`dpdiv(litodp(x))` in `sg2remote.c`,
  written that way to match), and their declarations disagree: some pass the
  doubles as `long` bit patterns, others as `double`. On x64 those go in
  different registers, so no single stand-in can serve both; that C needs
  plain arithmetic under the build macro instead (open question 3).

## Order of work

Boot to title first; saves last.

1. This inventory.
2. **libcdvd and file I/O** over `port/disc`, with the IOP memory that
   `sceCdReadIOPm` writes into. Done: `sdk_cdvd.c`, `sdk_fileio.c`,
   `sdk_iop.c`, tested by `test_sdk_cdvd`.
3. **SIF and RPC**: IOP heap, SIF DMA, module loading, the RPC server table
   and the Sound driver's server (docs/sound-driver.md, step 6). Done:
   `sdk_sif.c`, `sdk_sg2.c`, tested by `test_sdk_sif` (the driver over RPC
   gives the same libsd calls and status blocks as called directly).
   `sdk_sg2_sdl.c` puts that server on SDL audio (`test_sdk_sg2_sdl`).
4. **The remaining kernel calls**: `DelayThread` on a virtual clock,
   `DIntr`/`EIntr`, the interrupt handler table, `FlushCache`, `sdk_kernel.h`
   with the SDK names, and the arena heap (`malloc`). Done: in `ee_kernel.c`
   and `sdk_kernel.c` (with `sdk_alloc.c`, the range allocator the IOP heap
   now shares), tested by `test_sdk_kernel`.
5. **libpad2 and libvib** over `pad.c`. Done: `sdk_pad.c`, tested by
   `test_sdk_pad` (which replays the Loader's `padSys*` logic). The host loop
   feeds it with `sdk_pad_set` and reads the motors for rumble.
6. **libgraph, libdma and libpkt** into the Render translator. libgraph is
   done: `sdk_graph.c`, tested by `test_sdk_graph` against hand-computed
   register values for the Loader's 640x448 display and through the
   translator (environments, the clear sprite, image transfers, vsync).
   libdma and libpkt are done too: `sdk_dma.c`, tested by `test_sdk_dma`
   (the Loader's `SetPrimColor`/`PutFont` packets word by word and through
   the translator, and hand-built chains of every tag kind).
7. **libmc2** over memory card folders. Done: `sdk_mc2.c` over
   `sdk_hostfs.c` (UTF-8 host paths, crash-safe replace), tested by
   `test_sdk_mc2` and `test_sdk_hostfs`.

## Open questions for the owner

1. **Synchronous disc reads.** `sceCdRead` completing before it returns keeps
   runs deterministic but lets the reading thread run on where the PS2 would
   switch to another thread for the read's duration. If the boot-to-title
   Reference run shows frame-timing differences that trace to loads, reads
   could instead block the thread for a modelled time on the virtual clock.
   Keep synchronous reads until a Reference run says otherwise?
2. **Which Loader Game code runs on the port.** The Loader's xff loader
   (`ResolveRelocation`, `MoveElf`, `loaderLoop`), its IOP reboot and module
   loading, and its exception screen do jobs the port does differently: the
   Game modules are linked in, not loaded. The adapters above let that code
   link and run harmlessly, but deciding which of it the port calls at all is
   a design decision for M3, not an SDK question.
3. **Game code's SDK structure declarations.** Matched C declares SDK
   structures with padding (`char pad0[0x24]; void *serve;` for the RPC
   client), which only fits a 32-bit build. On the port these declarations
   need the adapters' real structures (`sdk_sif.h`), through the build macro
   or Source cleanup headers. The same goes for the adapters' prototypes
   where the port's differ from the SDK's (IOP addresses as `uint32_t`, not
   `void *`) and for matched C that calls libgcc's soft-double helpers by
   name. That is a Game code change for M3: should it go behind the build
   macro in each file, or wait for Source cleanup's shared headers?
4. **The second memory card slot.** Card 1 (port 3) starts out of its slot,
   so a player sees one card unless the host inserts the second. Should the
   port offer a second card at all (an option, or always present)?
5. **Erasing saves.** Format and Unformat delete the card folder, as on a
   PS2. Should the port keep a backup of the folder (for example a dated
   copy beside it) before erasing, in case the game's format prompt is
   accepted by mistake?
