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
13 (RSQRT) cycles and P after the EFU's latency, the I bit (loaded after
the upper instruction beside it has read the old I, as in PCSX2), branch
delay slots, the old-VI rule for a branch right after an integer write, and the E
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

## Translations

The port runs these, not the interpreter: at start it reads each set's image
from `MANAGER.XFF`, and the VIF calls the translation of whichever image
micro memory holds (`sdk_vif_set_programs`), falling back to the interpreter
for anything else.

Each translation is a C file `port/render/vu1_mc_<set>.c` with two calls,
one for VIF MSCAL (start at an entry) and one for MSCNT (resume where the
last call ended). It works on the same `struct vu1` as the interpreter: data
memory, the VF registers that live across calls, the clipping flag and the
resume address (`tpc`), all left exactly as the microcode leaves them, so
the game's VIF packets can drive either one. Building blocks that spell out
the VU's rounding order (transforms, conversions, CLIP) are in
`port/render/vu1_mc_util.h`. The pieces several sets were built from (the
data memory map, the constant and matrix entries, the end of a batch with
the triangle clipper, the reflection passes) are translated once, in
`port/render/vu1_mc_common.c`, with parameters for what the sets do
differently.

The local check (`test_vu1_mc_<set>` with the owner's `MANAGER.XFF`) runs
generated scenes through every entry and resume point on both the
translation and the interpreter, and compares every kicked packet, all of
data memory, the live registers, the clipping flag and `tpc` after each
call. The generator places strips across the view volume so that triangles
are drawn, culled, clipped by one or several planes, or clipped away. The
CI check uses hand-computed scenes.

### MC_SOLID (rigid models)

Entries set up per-model state (constants, the local matrix multiplied into
the screen, clip-test, clipping and light matrices) or pick a draw mode; the
draw modes then take one batch of vertices per MSCNT. Modes: prelit or lit
(three directional lights and ambient), textured or not, with an optional
second pass that either takes a second set of texture coordinates or draws
a reflection (texture coordinates from the normal in one of four ways). The
output is a triangle strip with ST, RGBAQ and XYZF2 per vertex; triangles
with a vertex outside the clip-test box get ADC, and those not wholly
outside one plane are clipped against five planes (not the far plane) in a
guard band and sent as a triangle fan after an empty EOP tag. Textured
triangles are back-face culled before clipping (unless the triangle crosses
the near plane or culling is off), and their texture coordinates are
shifted by their truncated mean first so they stay small.

Microcode details the translation reproduces on purpose:
- the lit second-texture pass multiplies by the batch's GIF tag z word
  instead of Q (a denormal, so 0 on the console);
- the sphere-map reflection adds VF24 without loading it, so it depends on
  what the preceding lit batch or its clipper left there;
- the untextured clip passes clip against the clip-test matrix, the textured
  ones against the clipping matrix;
- the clipped polygons' ST.w is never rewritten, and stays at the last
  value the clipper loaded.

Dump shape check: frame 0 of the title dump has 7,854 PATH1 packets with the
strip's register list (ST, RGBAQ, XYZF2), and 1,233 empty EOP tags each
followed by a triangle fan with that register list and 3 to 5 vertices,
the clipper's output.

The data memory map above, the end of a batch, the clipper and the
reflection passes are shared with MC_SKIN and MC_SKIN_DISSOLVE, and the
entries for constants and matrices and the textured clipper with MC_MESH
(`vu1_mc_common.c`).

Writing this translation found interpreter bugs, fixed with it: IADDI
decoded its immediate from the wrong bits, the upper instruction paired with
WAITQ read Q before the wait (WAITQ stalls the whole pair), and the old-VI
rule applied to flag reads (FCAND and the like) and to branches whose pair
stalled, which PCSX2 exempts.

### MC_SKIN (skinned models)

Same data memory map and entry layout as MC_SOLID; the entries for
constants and matrices are the same code. A batch vertex is 5 qwords:
position, normal and texture coordinates (4.12 fixed point), colour, and a
bones qword. Its x, y and z each hold a bone's index in the integer part
(the bone's matrix is at data memory qword 4 * index, sent by the Game
code) and its weight in the fraction; its w is a plain integer, the number
of extra bones. The position goes through every bone's whole matrix, the
normal through the first three rows, each weighted and summed. Modes: lit
(0x10, 0x18, 0x1A, 0x2A), lit with alpha scaled (0x14), not lit (0x1C), lit
with a morph offset (0x1E: a sixth qword times 0x3E4 x, added before the
blend), the two-texture versions of lit and alpha-scaled (0x12, 0x16) and
lit followed by one of MC_SOLID's four reflection passes (0x20-0x28).
Clipped triangles go through MC_SOLID's clipper.

Microcode details the translation reproduces on purpose:
- the bone loop runs `w` times plus one more bone, with the bones taken in
  x, y, z, w, x... order; `w` = 0 runs it 65536 times, and a fourth bone
  takes its index and weight from w read as a float (a denormal, so bone 0
  with weight about 0);
- the alpha-scaled mode multiplies alpha by 0x3F8 w once per loop pass,
  that is once per extra bone, not once per vertex;
- the blended position's w is 1 plus every bone's unweighted w (stored in
  the batch, later overwritten by the near flag for vertices outside);
- the lit modes reload the light colour matrix into VF09-12 for every
  vertex and use those registers as temporaries;
- clipping uses the clip-test matrix (no switch to the clipping matrix) and
  leaves texture coordinates as they are; the microcode still sums them and
  multiplies the sum by I, which only shows in VF26;
- the second texture pass moves the second coordinates (no arithmetic), and
  the reflection passes use an identity matrix built from VF00, alpha
  scaled by the constants' y in all four, and send the whole RGBA;
- entry 0x2A copies the GIF tag for clipped polygons from VF26 on the
  MSCNT, after the register that held the tag has been reused: every batch
  after the first gets whatever the previous batch and its clipper left in
  VF26 as that tag.

The local check compares VF18, VF24 and VF26 too, since entries (here or
in MC_SKIN_DISSOLVE) read them without loading them. Checked: 1,348 calls
over every entry and resume point and every mode, with bone blends of two
to four bones, 0 differences.

### MC_SKIN_DISSOLVE (skinned models fading out)

MC_SKIN with fewer modes and alpha scaled by a fade factor; it is
translated in the same file (`vu1_mc_skin.c`), with its own table of entry
and resume points. Modes: lit (0x0A-0x10, 0x2A with the late tag copy),
lit with two textures (0x12), lit with a morph offset (0x13-0x1E) and lit
followed by a reflection pass (0x20-0x28). There is no unlit mode and no
0x3F8 alpha scale.

Microcode details the translation reproduces on purpose:
- every vertex's alpha is multiplied by 0x3E4 w as its colour is loaded,
  and the colour is written back to the batch as integers before the
  clamped float colour replaces it. The batch loop also loads and fades the
  vertex after the last one, so that write lands in the qword past the end
  of the batch;
- the morph mode fades only its first vertex by 0x3E4 w; every later
  vertex (and the one past the end) is multiplied by the unweighted w that
  the previous vertex's last bone gave its position, the value left in the
  register the lit mode reloads 0x3E4 into;
- textured triangles are back-face culled before clipping even when 0x3F3 z
  turns culling off (MC_SKIN's check of it is gone);
- the facing reflection scales alpha by the constants' z instead of y, and
  maps the normal to texture coordinates with 0.4 instead of 0.5;
- the sphere reflection never loads its first vertex's position: it uses
  VF18's x, y and z as left by the lit batch or its clipper (the batch's
  prefetch of the vertex past the end, or the clipper's last transformed
  vertex).

Checked: 1,078 calls over every entry and resume point and every mode, 0
differences.

### MC_MESH (meshes)

Same data memory map; the entries for constants and matrices (0x02-0x08)
are MC_SOLID's code, at other addresses, and so is the textured clipper.
A batch vertex is 4 qwords of floats: position, normal, texture
coordinates, colour. A mesh is drawn as strips of two rows of vertices, of
which the batch sends only the new row (its odd vertices): every batch
first copies its even vertices from the previous row, kept in data memory.
A mode's entry runs with the first row at 0x000 (header with the count,
then the vertices); batches then alternate between TOP 0x1A6 and 0x000 and
copy from the other buffer (0x3F0 holds the sources, 0x005 and 0x1AB,
rotated with MR32 after each batch). Modes: not lit (0x09-0x10), textured
(0x12), lit (0x14) and lit and textured (0x16). The lit modes light the
first row's odd vertices once at the entry, and each batch's odd vertices
as it draws them, writing the lit colours back for the next batch to copy.

Microcode details the translation reproduces on purpose:
- the output goes to TOP + 0xF1, whatever the batch's GIF tag says, and
  the strip loop and the entry's lighting loop handle two vertices a pass,
  counting down two at a time (an odd count runs on through 16 bits);
- the lit entries take the count from qword 0, not from TOP; the first lit
  entry also transforms each position and divides by its w, and uses
  neither;
- the not-lit entry reloads the constants, the others do not;
- textured strips send VF25 w as every vertex's ST w without loading it,
  so it is whatever the previous batch, its clipper or another set left;
- a triangle is kept from the clipper only when wholly outside one plane,
  the far plane included (MC_SOLID checks five planes), and there is no
  back-face culling;
- the mark for the clipper goes to the output qword three back: with
  texture the vertex's ST w, but without it the previous vertex's XYZF2 w,
  which becomes exactly 0x8000 (ADC, fog 0). The clipper then looks for
  the mark in each vertex's RGBAQ w, so untextured triangles are only
  clipped when a colour's alpha is 32768;
- the clipper always takes the textured layout (position, ST, colour), even
  for the untextured modes, and recentres ST with a 1/3 of 0.333332986
  (MC_SOLID: 0.333333313);
- lit colours are clamped to 255 in all four fields, alpha included.

Checked: 290 calls over every entry and resume point and every mode, with
some vertices past the far plane and some texture coordinates near 2^20,
0 differences.

### MC_PARTICLE (particles)

A memory map of its own and no entry table. MSCAL 0 loads the camera:
the screen matrix (qwords 8-11, VF01-VF04), the clip-test matrix (12-15,
VF05-VF08), fog constants (25, VF12: x scale, w base) and the camera
rotation (rows 0-2, each column times qword 23, into VF09-VF11), and sets
VI06 to 0x8000. Every MSCNT then draws the packet at TOP: GIF tag (count
in w), clip tag, then particles of 3 qwords, in the mode qword 22 x names:

| Mode | Particle | Drawn as |
| ---: | --- | --- |
| 1 | position (w size), colour, size | quad turned by the camera rotation |
| 2 | the same | quad turned by the world matrix (qwords 18-21) |
| 3 | one end (w width), colour, other end | quad across the line, facing the eye (qword 16) |
| 4 | as 2 | fan around the position, lit by direction |
| 5 | as 3 | fan around the corners' mean |
| 7 | as 2, size z w = texture coordinates | quad with those coordinates, colour clamped |

Each particle is written to one of two buffers after the packet (TOP +
0x5D and TOP + 0x70, in turn) and sent. A particle with any corner outside
the clip-test volume goes instead, a triangle at a time, through the rigid
sets' clipper (`vu1_mc_emit_polygon_with` takes the fog register and EOP
bit, VF12 and VI06 here), and the quad itself is not sent. Only VF01-VF12
live across calls; every other register is written before it is read.

Microcode details the translation reproduces on purpose:
- a mode it lacks stops the program at the start of mode 1's loop, so the
  next MSCNT draws the same packet as mode 1 sprites;
- the count is TOP w's low 15 bits and the loops count down to 0 after
  each particle, so a count of 0 runs on through 16 bits;
- the colour scale (255, 255, 255, 128) relies on an upper instruction
  reading I in the same pair as the LOI that changes it (#4980);
- every particle first writes VI06 into each output vertex's XYZF2 w and
  saves the other buffer and its return address at 0x3F9; unclipped
  vertices overwrite the marks (the first two with their own w ORed with
  VI06, for ADC), clipped particles leave them;
- the ST qwords leave w as memory held it, except through the clipper,
  where quads and fans send ST w 1 and mode 7 sends 0;
- the fans' clipped triangles take their colours back from the output
  buffer as integers;
- a beam's length check is dead code: its branch compares a 0-or-1 flag
  result with 0x80, so it always skips the code that would move the near
  end;
- the beams' sides come from an unnormalised cross product scaled by
  half the width over its length (RSQRT), the fans' directions from
  RSQRT with 1.

Checked: 216 calls over the entry, every mode and resume point (missing
modes included), with particles across the sides and the far plane, 0
differences.

### MC_SOLID_DISSOLVE (rigid models fading out)

MC_SOLID's entries for constants and matrices and its clipper, with fewer
modes and every vertex's alpha multiplied by 0x3E4 w, the fade. Modes:
prelit (0x09-0x10), prelit with two textures (0x11-0x12), lit (0x13-0x14)
and lit followed by a reflection pass (0x15-0x20 local, 0x21-0x22 facing,
0x23-0x26 sphere, 0x27-0x28 view), all textured, with MC_SOLID's batch
layouts. The reflection passes are MC_SKIN's, on an identity matrix built
from VF00, with MC_SOLID's alpha constants and RGBA masks. The entries
leave 0x3F3 w alone.

Microcode details the translation reproduces on purpose:
- the prelit mode fades alpha before anything else and writes the faded
  colour (floats) and the converted ST back to the batch; the loop does it
  for the vertex after the last one too, past the end of the batch. The lit
  mode writes only that vertex's ST there;
- the lit mode clamps the lit colour to 255, alpha included, before it
  fades alpha, so an alpha above 255 fades from 255;
- there is no back-face culling at all (0x3F3 z is never read, and nothing
  stores a near flag), and the clipper keeps the clip-test matrix;
- the clipper recentres texture coordinates in wrap mode 0 with MC_MESH's
  1/3 of 0.333332986;
- the sphere reflection builds VF24 = MR32(VF00) = (0, 0, 1, 0) and its
  matrix from that, one MR32 further than the other passes: the rows are
  (0, 0, 0, 1), (1, 0, 0, 0) and (0, 1, 0, 0), so normal and position go
  to (y, z, 0) before (0, 0, 1) is added to the position;
- the second texture pass moves the coordinates through VF25, which keeps
  the last ones and the z and w of the output qword after the last.

Checked: 876 calls over every entry and resume point and every mode, with
fades above and below 1 and some texture coordinates near 2^19, 0
differences. The comparison fills every register the translation does not
keep with garbage before each call, so it would notice a register read
before it is written.

### MC_SOLID_POINTLIGHT (rigid models lit by a point light)

MC_SOLID's entries for constants and matrices, and one textured mode
(0x09-0x14), alone or followed by the second texture pass (0x15-0x16). A
batch vertex is MC_SOLID's lit layout (position, normal, ST, colour). The
light is where the other sets keep their light matrices: 0x3D8 xyz its
position in model space, w its range, and 0x3DC xyz its colour. For each
vertex, with d the light's position minus the vertex's:

    intensity = max(normal . d / |d|, 0) * max(1 - |d| / range, 0)
    colour    = vertex colour + light colour * intensity * 255

clamped to 255 in all four fields. The clipper is MC_SOLID_DISSOLVE's.

Microcode details the translation reproduces on purpose:
- the mode's entry loads all of 0x3D0 into VF17 (the others take y and z
  from 0x3E4);
- only x and y of the texture coordinates are read; the converted ST
  written back to the batch has z 1 and w 0, so the second texture pass,
  which takes z and w from there, always sends ST (1, 0) times Q;
- every vertex's ST w is VF25 w, which this set never writes except
  through the clipper and the second texture pass;
- the batch uses VF09-VF11, VF13 and VF14 (light colour and light matrix
  registers) as temporaries: VF13 holds the light with w = 1 / range, VF09
  the light colour, VF10 the last colour, and VF11 and VF14 what the loop's
  prefetch of the vertex after the last computed (its screen position times
  Q with the fog unclamped, and its d with |d|^2);
- no back-face culling, as in MC_SOLID_DISSOLVE.

Checked: 368 calls over every entry and resume point and both modes, with
lights whose range ends inside the view, 0 differences (VF25 compared too,
other registers scrambled before each call).

### MC_SOLID_WATER and MC_SOLID_WATER_REFRACT (water)

MC_SOLID's entries for constants and matrices, and one draw mode, in two
flavours: one batch per MSCNT (0x09-0x10), or a batch followed by two
MSCNTs that do nothing (0x11-0x28, and the same code at 0x0BA, which no
entry reaches). The mode's entry loads all of 0x3D0 into VF17 and kicks no
register packet. A batch vertex is 3 qwords: position, an unused qword
and colour (integers). The texture coordinates are screen coordinates for
a texture of what was drawn behind the water: x and y after the divide by
w, minus 0x3D2 x and y, times 0x3D2 z and w, with Q 1 (ST z 1, w 0).

The two sets differ only in the colour:
- MC_SOLID_WATER scales alpha by 0x3F3 w / 128 and by a view-angle term
  0.2 + 0.8 (1 - |n . up|), where n is the direction from the model's
  origin to the vertex in the space of the local matrix kept at 0x3CC, and
  up that matrix's second row. Red, green and blue go out as loaded;
- MC_SOLID_WATER_REFRACT sends every vertex grey (128, 128, 128) with its
  own alpha.

Both write the colour back to the batch as floats for the clipper.

Microcode details the translation reproduces on purpose:
- this is an older copy of the clipper, unscheduled, with position and
  colour only; it does what the shared one does, and is translated with it
  (`vu1_mc_clip_polygon`). Its own output loop sends the screen-space
  texture coordinates and writes the fan's tags into x only;
- MC_SOLID_WATER reloads the local matrix into VF13-VF16 for every vertex,
  so after a batch they hold it instead of the light matrix;
- the near flag goes into the position's w in the batch, and the count
  for culling into 0x3F9 x, though nothing culls;
- the view-angle term's sums run x + z + y, both for |p|^2 and for n . up.

Checked: 420 calls for each set over every entry and resume point, with a
tilted up axis, 0 differences (other registers scrambled before each call).

### MC_SOLID_SHADOW_VOLUME and MC_SKIN_SHADOW_VOLUME (shadow volumes)

A program of its own, not built on MC_SOLID: no entry table, no batch
modes. MSCAL 0 sets up its constants and draws the batch at TOP, and every
MSCNT (resuming at 0x03B, or 0x03C for MC_SKIN_SHADOW_VOLUME) draws the
next. A batch is a GIF tag, whose x is the vertex count and whose y, z and
w are copied into both output tags, and a strip of vertices:
- MC_SOLID_SHADOW_VOLUME: one qword per vertex, a position, moved into view
  space by the local matrix at 0x3CC;
- MC_SKIN_SHADOW_VOLUME: two qwords per vertex, a position and the bones:
  x, y and z hold bone indices in their integer parts and weights in their
  fractions. The bit pattern of w, as an integer, is one less than the
  number of bones. Bone k's matrix is at qword 4 k.

Each vertex makes a near point (in view space) and a far point (the near
point plus the extrusion vector, 0x3D8-0x3DA w). The segment between them:
1. is clipped to z > 0.1;
2. is projected with the screen matrix (0x3C0);
3. is clipped to the square 1024 either side of the screen centre (2048,
   2048).

From the third vertex on, each strip triangle is drawn if its near
points face the right way. The test is the sign of its normal dotted with
the extrusion vector, flipped for every other triangle as the strip's
winding alternates.

A drawn triangle is 10 vertices of a triangle strip: its sides and both
caps. They go into one of two buffers at 0x360 and 0x380, which swap for
every triangle, and are kicked from there. Each vertex pair is coloured
(1, 1, 1) or (255, 255, 255), alpha 128, by the winding on screen of one
of the strip's triangles.

A vertex that fails a clip hides the three triangles it belongs to.

Microcode details the translation reproduces on purpose:
- the batch's vertex count in TOP x is overwritten with 0x8000. MSCAL 0
  also copies 0x3D8 to 0x3BF, which nothing reads;
- the projection takes the point's w as 1 (MADDw by VF00), whatever the
  local matrix made of it;
- a vertex whose near and far points are both behind the near plane is
  given up before projection. Its screen registers (VF18, VF21) keep the
  last vertex's values, and the strip history shifts them along with
  everything else;
- the trivial rejects before the screen clipper (FCOR 0xDF7, 0xEFB, 0xF7D
  and 0xFBE) were written for a 12-bit clipping flag. FCOR tests all 24
  bits, so they also ask for every bit of the two judgements before (the
  z > 0.1 test), and never fire. A segment wholly off one side is given up
  a little later, by the interpolation's check that 0 < q <= 1. The only
  trace of the difference is in the clipping flag;
- the colours come from the signs of five screen-space cross products (the
  status flag after MSUBy). The first two vertex pairs are always bright.
  Three of the five tests pick bright on a negative result and two on a
  positive one, and even strip triangles swap them all;
- MC_SKIN_SHADOW_VOLUME's bone loop is a do-while on a 16-bit count, so a
  count of 0 runs 65536 bones. The weight of a fourth bone comes from w,
  the count's bit pattern minus its integer part, so it is a denormal and
  the bone adds nothing. The microcode also scales the extrusion vector by
  -0.003 and never uses the result.

Checked: 112 calls for each set over every entry and the resume point,
with the strip history carried across batches and 65536-bone vertices,
0 differences (other VF and VI registers scrambled before each call).

### MC_LINE and MC_COLLISION (debug lines and collision triangles)

These two sets don't use the shared triangle clipper. They share one of
their own: a segment clipper and a polygon clipper. Both work on positions
in model space and test each point against the clip-test matrix
(VF05-VF08), one plane at a time.

MC_LINE has MC_SOLID's entries for constants and matrices: the same code,
0x14 pairs earlier, at MSCAL 0x00-0x08 (0x15 is the TOP kick again). Its
other entries:
- 0x09-0x10 loads the local matrix from TOP with its w column forced to (0,
  0, 0, 1), then the constants. It makes the screen and clip-test matrices
  only, without MC_SOLID's stores to 0x3E8-0x3EF;
- 0x11, 0x12 is the line mode and 0x13, 0x14 the triangle mode, one batch
  per MSCNT.

A batch is a GIF tag and one position per vertex. The tag's x is the
vertex count and its w is where the output goes: relative to TOP for
lines, an absolute address for triangles. The tag is copied there,
followed by one screen position (12.4 fixed point) per vertex, and kicked
last. Vertices are handled as follows:
- A vertex whose clip-test judgement, or the one before it (for triangles,
  the two before it), is outside gets ADC.
- From the second vertex on (the third for triangles), that line or
  triangle is also marked in the batch's w: the integer 1 for lines, 0x8000
  for triangles.
- After the loop, each marked one is clipped and drawn on its own from 0x3A0,
  with the tag that MSCAL 0x04 copied there. Lines are clipped by six planes;
  triangles by five, as a polygon.

MC_COLLISION draws one triangle per call. MSCAL 0x00 (and 0x05) loads twelve
qwords from TOP: the fill and outline GIF tags (VF09, VF10), the clipped
fill and edge tags (VF23, VF24), and the screen and clip-test matrices.
MSCAL 0x02 loads the fill and outline colours (integers, kept as floats).
MSCAL 0x04 and every MSCNT draw the triangle at TOP. When it is inside,
three kicks follow from TOP + 3:
- the filled triangle;
- the outline's tag alone, with NLOOP 0;
- the outline, closed back to the first vertex.

Otherwise, unless it is wholly off one side, its three edges are clipped
and drawn, then the filled polygon with interpolated colours. Every screen
z is scaled by 1.08.

Microcode details the translation reproduces on purpose:
- every clipped piece is kicked twice from 0x3A0. The first kick sends the
  tag alone (x 0x8000); the second sends it with the vertices.
  MC_COLLISION stores its tag at 0x3A0 only between the two kicks, so the
  first one sends whatever tag the last piece left there;
- the line mode's trivial rejects (FCOR 0x7DF ... 0xFBE) were written for
  a 12-bit clipping flag, so like MC_SOLID_SHADOW_VOLUME's they never
  fire. Every line with a vertex outside is marked and clipped, even when
  it is wholly off one side;
- the triangle mode's and MC_COLLISION's rejects have no +z, and their
  polygon clipper has no +z plane either: only -z, -y, +y, -x and +x;
- the line mode tests bit 0 of the batch's w and never clears it, so a
  vertex whose w happens to have bit 0 set has its line drawn a second
  time, clipped, whenever anything in the batch was marked. The triangle
  mode clears w for every vertex before marking;
- the first vertex's ADC test includes the last judgement before the
  batch, and MC_COLLISION tests each vertex together with the two
  judgements before it. After a triangle that was wholly off one side,
  even a triangle wholly inside is clipped and drawn as edges and a
  polygon. Neither case is limited to this batch;
- MC_COLLISION's clipped vertices keep x, y and z from the projection, but
  w from the register they are built in (MULq.xyz). The first vertex's w
  is the 1 of a loaded position. Every later one is the bit pattern of the
  first's 12.4 conversion read as a float, which converts to 0. The polygon
  clamps that w to 0..255 first, which changes nothing;
- in the line mode the output's w low 16 bits get ADC and its high 16 bits
  are cleared (ILW/ISW). The microcode saves its output address, the
  number of marked pieces and its own return address at 0x3F9 y, z and w
  around the clip pass.

Checked: 250 calls of MC_LINE and 252 of MC_COLLISION over every entry and
resume point, with near and far planes, 0 differences (other registers
scrambled before each call).

## Status

| Set | Translated | Checked against the interpreter |
| --- | --- | --- |
| MC_SOLID | `vu1_mc_solid.c` | yes: every entry and resume point, all draw modes with clipping, bit for bit |
| MC_SKIN | `vu1_mc_skin.c` | yes: every entry and resume point, all draw modes with clipping, bit for bit |
| MC_SKIN_DISSOLVE | `vu1_mc_skin.c` | yes: every entry and resume point, all draw modes with clipping, bit for bit |
| MC_MESH | `vu1_mc_mesh.c` | yes: every entry and resume point, all draw modes with clipping, bit for bit |
| MC_PARTICLE | `vu1_mc_particle.c` | yes: the entry, every mode and resume point, with clipping, bit for bit |
| MC_SOLID_DISSOLVE | `vu1_mc_solid_dissolve.c` | yes: every entry and resume point, all draw modes with clipping, bit for bit |
| MC_SOLID_POINTLIGHT | `vu1_mc_solid_pointlight.c` | yes: every entry and resume point, both draw modes with clipping, bit for bit |
| MC_SOLID_WATER | `vu1_mc_solid_water.c` | yes: every entry and resume point, with clipping, bit for bit |
| MC_SOLID_WATER_REFRACT | `vu1_mc_solid_water.c` | yes: every entry and resume point, with clipping, bit for bit |
| MC_SOLID_SHADOW_VOLUME | `vu1_mc_shadow_volume.c` | yes: every entry and the resume point, with clipping, bit for bit |
| MC_SKIN_SHADOW_VOLUME | `vu1_mc_shadow_volume.c` | yes: every entry and the resume point, with clipping, bit for bit |
| MC_LINE | `vu1_mc_line.c` | yes: every entry and resume point, both modes with clipping, bit for bit |
| MC_COLLISION | `vu1_mc_line.c` | yes: every entry and resume point, with clipping, bit for bit |
