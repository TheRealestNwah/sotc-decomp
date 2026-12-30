# Render translator prototype

The first piece of the Render translator ([ADR 0007](adr/0007-render-by-translating-the-games-packets.md)):
it reads a PCSX2 GS dump of the game, translates the GIF packets in it into
API-neutral draw batches, and draws them with a CPU reference backend so one
frame can be compared against PCSX2's own screenshot. Everything lives in
`port/render/`, with the `gsframe` tool in `port/tools/` and tests (synthetic
data only) in `port/tests/`.

```
GS dump --gsdump.c--> packets --gs_translate.c--> batches / transfers / vsync --gs_ref.c--> RGBA frame --gsframe--> PNG
```

The translator is the part the Native port keeps. The reference backend is a
test oracle and a stand-in until the SDL_GPU backend ([ADR 0009](adr/0009-sdl3-platform-library.md))
exists: it is a slow per-pixel loop, written for clarity over speed.

## Capturing a GS dump (needs the owner)

GS dumps hold frames of the game, so they stay local like everything else from
the disc (`*.gs`, `*.gs.zst` and `*.gs.xz` are gitignored; never commit one).

1. In PCSX2's graphics settings, set the GS dump compression to Uncompressed
   (`GSDumpCompression` in `PCSX2.ini`), or decompress afterwards with
   `zstd -d` or `xz -d`. `gsframe` refuses compressed dumps with a message
   saying which format it found.
2. Boot the game and get to a scene worth checking (the title screen first).
3. Press **Shift+F8** for a one-frame dump (Ctrl+Shift+F8 records several).
   PCSX2 writes it to its snapshots folder (`D:\Emulation\PCSX2\snaps` here).
4. Run it through the translator:

   ```
   build/port/gsframe snaps/<name>.gs -o frame.png --screenshot shot.png
   ```

   `frame.png` is what the Render translator drew; `shot.png` is the screenshot
   PCSX2 stored in the dump. `--frame N` stops at the Nth vsync instead of the
   first; past the end of the dump the packets replay from the start, as
   PCSX2's dump player does, so N can exceed the frames recorded (see the
   title-screen findings below for why SotC needs `--frame 300`). The tool
   also prints counts (GIF tags per path, primitives by type, batches,
   transfers) and how often an approximation below was hit.

   For debugging, `--trace` prints every batch (frame and texture addresses,
   formats, blend, alpha and depth tests, first vertex) and every transfer,
   and `--targets rt/f_` writes each render target as `rt/f_<FBP>.png`
   (targets at one base with different widths share a file).

## Dump format

As written by PCSX2 1.7/2.x (`GSDump.cpp`), little-endian:

- **Header.** New dumps start with `0xFFFFFFFF`, then a header size and nine
  u32 fields: state version, state size, serial offset/size, CRC, screenshot
  width/height and offset/size. The serial and an RGBA screenshot follow in the
  header's extra bytes. Old dumps have no marker: just the CRC and state size.
- **Freeze state** (`state size` bytes): GS register state and the whole 4 MiB
  GS local memory, as PCSX2's GS freeze. `gsdump.c` reads the version, the
  per-context registers and the memory.
- **Privileged registers**: 0x2000 bytes (PMODE, DISPFB, DISPLAY, BGCOLOR...).
- **Packets**, each a type byte then data:
  - 0 transfer: path byte, u32 size, then GIF data. Path 0 is the old PATH1
    encoding, 1..3 are PATH2, PATH3 and PATH1 (mapped to GIF paths 2, 3, 1).
  - 1 vsync: one field byte.
  - 2 readfifo: u32 size (a readback; no data).
  - 3 registers: a fresh 0x2000-byte privileged register block.

## Translator design

`gs_translator` owns a copy of GS memory and the GS registers. It accepts GIF
data per path (`gs_translator_gif`), single register writes
(`gs_translator_write`) and vsyncs, and reports to a `gs_sink` with three
callbacks:

- **draw**: a `gs_batch`, which is a `gs_pipe` key plus a `gs_vertex` array.
  Consecutive primitives with byte-identical keys share one batch, so a backend
  can bind one pipeline per batch. Strips and fans are expanded to triangle
  lists and sprites to two triangles (6 vertices), so a batch is always plain
  triangles or plain lines.
- **transfer**: a finished host-to-local or local-to-local image transfer,
  already applied to the translator's GS memory. A backend uses it to drop or
  refresh any texture or render target that covers the rectangle.
- **vsync**: the privileged registers and GS memory, for presenting a frame.

The GIF front end handles PACKED (including A+D, ST/Q pairing, XYZF and the ADC
bit), REGLIST (with the odd-count padding qword) and IMAGE tags in every GS
storage mode, and keeps each path's state across packet boundaries, so a tag
split across two dump packets still decodes.

`gs_vertex` positions are in render-target pixels with XYOFFSET removed, and
texture coordinates are normalised and projective (sample at s/q, t/q), so
UV-mode (FST) and STQ primitives look the same to the backend.

`gs_blend_map` turns the GS blend equation `((A - B) * C >> 7) + D` into
fixed-function source and destination factors with an add, subtract or
reverse-subtract op, and says whether the mapping is exact.

## Reference backend

`gs_ref` keeps each render target and depth buffer as a linear image keyed by
its base page (FBP/ZBP), loaded from GS memory the first time it is drawn to.
It rasterises with Gouraud or flat colour, perspective
texturing (nearest or bilinear, clamp/repeat/region modes), all four texture
functions, fog, the alpha and depth tests, destination alpha test, the blend
above, the frame mask and colour clamping. A texture whose base matches a
render target is sampled from that target, which is how the game's
post-processing passes read back what it drew. A vsync composes the displayed
frame from PMODE, DISPFB and DISPLAY.

## SDL_GPU backend

`gs_gpu` ([ADR 0009](adr/0009-sdl3-platform-library.md)) draws the same
batches on the GPU, with the reference backend as its test oracle. It is built
only with `-DSOTC_PORT_SDL=ON` (library `sotc_render_gpu`); its SDL-free half,
`gs_gpu_map.c`, is in every build and unit-tested.

- **Same resource model as the reference.** One RGBA8 texture per render
  target and one depth texture per depth buffer, keyed by base page and width,
  1024 lines tall and loaded from GS memory on first use (depth through a
  full-screen pass that writes `SV_Depth`). Textures, CLUT lookups included,
  are decoded on the CPU by `gs_vram.c` and cached.
  A texture whose base matches a target samples that target; one being drawn
  into is copied first (a snapshot), as is the target of a DATE draw.
- **Shaders do the per-fragment GS arithmetic** in GS units, as `shade()` in
  `gs_ref.c` does: texel fetch with every CLAMP mode, nearest or bilinear,
  the four texture functions, fog, the alpha test, DATE against the
  snapshot, FBA and CT16 rounding. Blending, the depth test, the scissor and
  the colour mask are fixed-function state, mapped by `gs_gpu_plan` with
  `gs_pipe` as the pipeline cache key.
- **Encodings.** A target stores RGB as value / 255 and alpha as
  min(A, 0x80) / 0x80, so the stored alpha is the GS blend factor Ad / 128
  and the shader's output alpha the factor As / 128. Depth is Z / 2^bits for
  the ZBUF format, exact in a 32-bit float buffer for Z24 and Z16. Vertices
  move half a pixel, because the GS samples at integer coordinates and a GPU
  at pixel centres.
- **Floor bias.** The GS floors its blend, `((A - B) * C >> 7) + D`, where a
  GPU's blend unit rounds. Over the game's 2%-a-frame glow history that is
  tens of levels: the converged glow was white before this. The shader moves
  the source colour by just under half a level, divided by the source blend
  factor it knows (1, As, 1 - As, FIX or 1 - FIX), so the GPU's rounding
  gives the floor.
- **Passes.** A failing alpha test that still writes something (AFAIL other
  than KEEP) and PABE each draw the batch twice, the shader keeping the
  fragments that belong to each pass.
- **Recording.** Draws are recorded and submitted at each vsync, before a
  transfer that refreshes a target, and every million vertices or 64 MiB of
  pixels; all uploads of a submission share one transfer buffer, and at most
  two submissions are in flight. A transfer makes stale only the cached
  textures whose pages it may write. A stale texture, or one not seen under
  its registers, is looked up by a hash of the blocks its texels and CLUT lie
  in, and decoded only if no cached one matches: the game streams many
  textures through the same GS memory every frame.

Shaders are HLSL (`port/render/shaders/gs_draw.hlsl`), compiled ahead of time
to DXIL by `port/render/shaders/compile_shaders.py` with the Windows SDK's
`dxc.exe`, and checked in as `port/render/gs_gpu_shaders.h`, so building the
port needs no shader compiler. Rerun the script after editing the HLSL;
`tests/test_port_shaders.py` fails while the header's recorded source hash is
stale. DXIL is what SDL_GPU's D3D12 driver takes, enough for Windows
([ADR 0022](adr/0022-port-is-32-bit.md)). SPIR-V for the Vulkan driver
(Linux) needs a DXC built with SPIR-V code generation, such as the Vulkan
SDK's, plus SDL's descriptor-set layout for HLSL; it waits for the Linux
target, so a non-Windows build compiles the backend but finds no device.

`test_gs_gpu` draws synthetic scenes (Gouraud and sub-pixel triangles, every
CLAMP mode, CLUT and bilinear textures, six blend shapes and PABE, depth
tests, each AFAIL, masks, scissor, fog, FBA, render targets sampled across and
in place, DATE, the display) through both backends and compares every target
and the displayed frame. It exits 77 (CTest's skip) without a GPU device, as
on CI. To compare a dump by eye:

```
build/port/gsframe title.gs --frame 300 --gpu -o gpu.png --ref ref.png
```

## Approximations and known gaps

Each of these is counted in `gsframe`'s output so a dump shows how much it
leans on them.

- **Blends with no fixed-function form.** When A equals D but B differs (for
  example `(Cs - Cd) * As + Cs`), the result has a (1 + C) factor no blend unit
  has; it is approximated and counted as `blend_approx`. A shader backend can
  do these exactly.
- **Alpha is scaled by 1/128**, so GS alpha above 0x80 would mean more than 1.0
  in a real GPU blend; the reference backend computes in floats and floors.
- **Partial frame masks** (not whole bytes) are applied per bit in the
  reference backend but have no fixed-function equivalent (`fbmsk_partial`).
- **No colour clamp** (COLCLAMP off, wrapping) is counted; most blend units clamp.
- **CLUTs are read from GS memory at draw time** rather than from the GS's
  CLUT buffer, and CSA (the CLUT offset) is ignored. Games that reload the
  buffer between draws without rewriting memory would differ.
- **Mipmaps are ignored**: level 0 is always sampled (`mip_ignored`).
- **Render-target aliasing** is per base page only. A texture or target that
  overlaps another one at a different base sees GS memory, not the newer
  target (`rt_overlaps`).
- **No dithering, interlace or circuit merge**: the display reads circuit 1
  (or 2 if only it is on) and forces alpha to 0xFF.
- **PATH1 is translated as given.** A GS dump records what reached the GS,
  which already includes VU1's output, so this prototype does not run any VU1
  microprograms.

The GPU backend shares all of the above, and adds a few of its own (counted
on `gsframe --gpu`'s `GPU:` line):

- **Alpha above 0x80 saturates in a target**, so a later blend by Ad, DATE
  and a texture read of the target see 0x80. In a draw it is exact.
- **A blend factor above 0x80** (source alpha or FIX) means more than 1.0,
  which a blend unit clamps. Where the destination's factor is one (additive
  and subtractive blends, as the game's glow composite) the shader multiplies
  and floors itself; other blends still saturate the factor at 1.0.
- **Some blends round** where the reference floors: those whose source
  factor is zero or destination alpha, and those whose source term is under
  half a level (the floor bias would need a negative colour, which the target
  clamps). A level of difference is normal.
- **COLCLAMP off** wraps only for `Cs + Cd` blends (shadow volumes, #6412):
  they add into a float target that is folded back into the colour target
  modulo 256. Other blends with wrapping still clamp.
- **Bytes of FBMSK only partly masked are written** (`partial masks`).
- **FBA with a source-alpha blend** stores the unforced alpha (`FBA blends`),
  and a CT16 target rounds colours before the blend, not after
  (`CT16 blends`): in both, the output alpha is also the blend factor.
- **Within one batch**, DATE and a texture read of the target being drawn
  see the target as it was before the batch, and a batch split into passes
  draws all fragments of the first pass before the second.
- **Lines** follow the GPU's rasteriser rule, not the reference's stepping.

## Title-screen findings

A one-frame Shift+F8 dump of the NTSC-U title screen (zstd-compressed by
default; decompressed with the venv's `zstandard`) renders with no renderer
changes once it is replayed long enough:

```
build/port/gsframe title.gs -o frame.png --frame 300
```

`frame.png` then matches PCSX2's screenshot to within about 6/255 per
channel on average (most of that is PCSX2 scaling 512x448 to 640x480).
Two things in the game's frame need the replay:

- **Double buffering through a copy.** The game draws each frame at FBP 0xE0
  (CT32, width 512) and, before drawing, copies last frame's 0xE0 to FBP 0,
  which DISPFB1 shows. The dump's state freeze holds GS memory, and PCSX2's
  hardware renderer keeps 0xE0 in a GPU texture it never wrote back, so the
  first pass copies stale memory and shows a flat green frame. The second
  pass shows the real frame.
- **A temporal sky glow.** After the scene, the game builds a white sky mask
  in 0x150 (from depth), downsamples it through 0x1C0, 0x1E0 and 0x1E8 at
  quarter, eighth and sixteenth size, and blends each frame's result into a
  history buffer at 0x1FE at about 2% (alpha 0x7D keeps 98% of the old
  value). The blurred history is scaled back up into 0x1C0 and added to 0xE0
  with vertex colour (0x6E, 0x78, 0x5A), then a flat (0xE6, 0xEB, 0xC8)
  overlay. That history starts black in the dump, so the glow needs about
  250 frames to converge; at `--frame 2` the sky is purple-grey and dark.

The SDL_GPU backend starts from the same state, so it replays the same way:

```
build/port/gsframe title.gs --frame 300 --gpu -o gpu.png --ref ref.png --targets rt/f_
```

At frame 300 its frame is within 0.83/255 per channel on average of the
reference's; 0.04% of pixels differ by more than 8 (at most 78, at edges of
the scene's triangles, where the GPU's rasteriser and the reference's edge
rule disagree). Every render target, the glow history at 0x1FE included,
agrees to within 0.4 on average (`--targets` with `--gpu` prints each). Before
the floor bias the history converged tens of levels brighter and the glow
washed the frame out (mean difference 36). The run takes about 25 minutes,
almost all of it in the reference backend; the GPU backend adds about 0.3 s a
frame, mostly decoding textures again after transfers.

## Next steps

1. The VU1 side: hand-translate the game's VU1 microprogram overlay sets into C
   and check their output against the PATH1 packets in a dump, so the port can
   feed the translator from the Game code's own VIF packets instead of a dump.
