# VU1 microprograms

The game draws almost everything through VU1: the Game code builds DMA chains
of VIF packets (vertex data, matrices, GIF tags), VU1 microprograms transform
and light the vertices and send the finished GS primitives over PATH1 with
XGKICK. The Native port keeps that Game code unchanged and runs each
microprogram as hand-written C ([ADR 0007](adr/0007-render-by-translating-the-games-packets.md)),
whose output feeds the Render translator (`port/render/gs_translate.c`).

This page is the inventory of the microprograms and the plan for checking the
C. It describes behaviour and data layouts in our own words; no microcode or
disassembly is committed. The tools below read the microcode from the owner's
`MANAGER.XFF` when needed.

## Where the microcode lives

All of it is in `MANAGER.XFF`'s `.vutext` section (0x1AE70 bytes). The
`.DVP.ovlytab`, `.DVP.ovlystrtab` and `.DVP.overlay..*` sections around it are
the DVP assembler's overlay metadata (one entry per 256-instruction MPG chunk,
see [xff2.md](xff2.md)); the game never reads them.

Each set is exported as a global `MC_<NAME>` and is a single DMA packet with a
`ret` tag (ID 6): the tag's upper half carries a VIF NOP and the first `MPG`,
and the packet continues with `MPG` codes of up to 256 instruction pairs until
the whole program is in VU1 micro memory, always from address 0. Each set is
therefore a complete program image that replaces the previous one.

`MicroCode[]` in MANAGER's `.data` lists the 13 sets, and `mcname[]` their
names. `transMicroCode(i)` (and `transMicroCodeWithFlush`) appends a DMA
`call` to `MicroCode[i]` to the current display-list layer, after a small
flush packet, unless that layer already has set `i` loaded;
`resetMicroCodeManager` forgets what each layer has (called from
`graphFrameInit`). The roadmap's "roughly 14" overlay sets are these 13.

| Index | Set | Pairs | Used by (MANAGER unless noted) |
| ---: | --- | ---: | --- |
| 0 | `MC_SOLID` | 1678 | `modelDisp`, `shadowDisp`, `func_0001DA30`, `func_000BCCB0` (rigid models) |
| 1 | `MC_SOLID_WATER` | 687 | `modelDisp` |
| 2 | `MC_SOLID_WATER_REFRACT` | 584 | `modelDisp` |
| 3 | `MC_SOLID_DISSOLVE` | 1206 | no constant-argument call; presumably chosen at run time by `modelDisp` |
| 4 | `MC_SOLID_POINTLIGHT` | 849 | `modelDisp` |
| 5 | `MC_SKIN` | 1917 | `modelDisp`, `shadowDisp`, `func_0001DA30` (skinned models) |
| 6 | `MC_SKIN_DISSOLVE` | 1386 | `modelDisp` |
| 7 | `MC_PARTICLE` | 1180 | `ptclman` and its users; GAMECORE `dischargeMain`, `dispVuColiDispWork`, `func_00053650`, `func_00053AE0` |
| 8 | `MC_SOLID_SHADOW_VOLUME` | 564 | `shadowDisp` |
| 9 | `MC_SKIN_SHADOW_VOLUME` | 594 | `shadowDisp` |
| 10 | `MC_MESH` | 1515 | `func_000BCCB0`; GAMECORE `func_00049198` |
| 11 | `MC_LINE` | 874 | `lineObject*`, `debugLineObjectSetup` |
| 12 | `MC_COLLISION` | 638 | no direct call found yet (debug collision display) |

13,672 instruction pairs in all. The `.DVP.overlay` names show that two
source files are shared between sets (overlays named `515068334` and
`1004252284` appear in seven and eight sets): the common entry points and the
clipper below.

## How the game calls a program

Every set begins with an entry table: one `B` (and its delay slot) per
two-pair slot, so the VIF `MSCAL`/`MSCALF` operand is an even pair address
(`0x00` to `0x2A`). Entries end their work with the E bit and often leave the
program parked in a loop, so the next batch of vertices is processed with
`MSCNT` (continue where the last run ended): the C must keep that resume
point as state. Registers persist between calls too (for example the matrices
an entry computes are used by every later batch).

Entries shared by the solid and skinned sets (MSCAL operand):

- `0x00`: kick the GIF packet at VIF1 `TOP` unchanged (state setup through PATH1).
- `0x02`: load the per-frame constant vector (VF17) from data memory.
- `0x04`: copy a GIF tag template into the output area.
- `0x06`: read a local matrix from the input buffer and premultiply it by the
  camera matrices in the constant area (0x3C0 onwards), keeping the products
  in VF01-VF16 and data memory.
- `0x08` and up: set up the GS state for a draw mode (kick a register packet
  from the constant area), end, then on each `MSCNT` transform one batch from
  the input buffer with that mode's routine, clip what needs clipping and
  kick the strip.

The game picks the draw-mode entry from the model's flags in `func_0001B340`
(MSCAL `0x10` to `0x28` for `MC_SOLID`), and writes it into the model's
packet as `MSCAL` (VIF command 0x14).

Data memory layout used by `MC_SOLID` (qword addresses):

- `TOP` (double-buffered by VIF1): the batch. Its first qword is the GIF tag
  for the strip (NLOOP in x, the output buffer address in w), followed by
  three qwords per vertex.
- `0x3A0`: GIF tag template; `0x3C0`-`0x3DF`: camera matrices and constants
  (written by VIF unpacks from the Game code); `0x3E8`-`0x3EF`: matrix
  products; `0x3F0`-`0x3FF`: GIF tags and GS register packets for the
  draw modes.

## What the dumps can and cannot check

A PCSX2 GS dump records what reached the GS, so its PATH1 packets are VU1's
output. The NTSC-U title screen's dump (`refruns/gsdumps/title.gs`) has
11,840 PATH1 transfers in its first frame; most are PACKED GIF packets with
registers `ST, RGBAQ, XYZF2` and triangle-strip PRIMs `0x5C`, `0x7C`, `0xFC`,
`0x27C`, `0x2FC` and fans `0xFD`, which is `MC_SOLID`'s output shape. The dump
does not contain VU1's input (the VIF packets), so a dump alone cannot replay
a microprogram. The checks are therefore:

1. **The reference interpreter** (`port/render/vu1.c`) runs the original
   microcode from the owner's `MANAGER.XFF` on the same input as the C
   translation. Output (every XGKICK packet), data memory and the registers
   that live across calls must agree bit for bit. This runs locally only; the
   test skips when the file is missing.
2. **Synthetic CI tests** for each translation check its output on hand-built
   inputs against values worked out independently (no game data).
3. **Dump shape checks**: the GIF tags a translation produces must have the
   PRIM, flags and register lists seen in the dump's PATH1 packets.

A full replay check against a dump would need VU1's input as well, for
example from a Reference run that records VIF1 packets; that is future work.

## The reference interpreter

`port/render/vu1.c` executes one instruction pair per cycle and models the
timing scheduled VU code relies on: 4-cycle FMAC results with stalls on use,
flags that arrive 4 cycles late without stalling, Q after 7 (DIV, SQRT) or
13 (RSQRT) cycles and P after the EFU's latency, the I bit, branch delay
slots, the old-VI rule for a branch right after an integer write, and the E
bit's delay slot. Floats are native ([ADR 0018](adr/0018-native-floats-compared-with-tolerances.md)),
with VU-style MAX/MINI, FTOI saturation and division by zero
(`port/render/vu1_ops.h`, shared with the translations). It counts
branches that took the old-VI path (`vi_branch_old`), so code that depends
on that rule is easy to spot.

`vu1dis` prints a set's listing for the owner to read while translating:

```
build/port/vu1dis iso/MANAGER.XFF --list
build/port/vu1dis iso/MANAGER.XFF MC_SOLID -o solid.txt
```

The listing is game code: keep it outside the repository.

`test_vu1` checks the interpreter on hand-assembled programs, and with the
owner's file (CMake cache variable `SOTC_PORT_MANAGER_XFF`, default
`iso/MANAGER.XFF`) that all 13 sets load and every instruction decodes.

## Status

| Set | Translated | Checked against the interpreter |
| --- | --- | --- |
| all 13 | not yet | |
