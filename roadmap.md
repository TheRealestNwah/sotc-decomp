# Roadmap

Last reviewed: 2026-12-23.

Planned work before 1.0 lives here. Keep this file current as plans change and
work lands. Community requests come in as feature-request issues on GitHub
and stay there; this roadmap can link to them when relevant. Discovered bugs
also get issues. Planned build tasks do not need individual issues. Unchecked items are future
work, not a release-date or feature commitment.

## Completed foundations

- [x] Verify the hash of the Original NTSC-U Loader.
- [x] Split the Loader with splat and rebuild its loaded bytes exactly.
- [x] Reverse the xff2 format and reproduce Game module sections and relocations.
- [x] Rebuild all three complete Game modules byte-for-byte, retaining original
  table-layout and loader metadata from the owner's disc.
- [x] Identify Sony ee-gcc 2.96 with `-O2 -G0` and its original assembler, and
  establish the matching-C compile, splice and verification workflow.
- [x] Run Python lint, format checks and synthetic tool tests in PR CI.

## The road to 1.0

1.0 is a playable Native port on Windows: a new game through all 16
colossi to the credits, with audio, saves and controller input, 16:9 and a locked
60 FPS, agreeing with the gating Reference runs ([ADR 0019](docs/adr/0019-one-point-zero-is-a-playable-port.md)).
Two tracks run side by side: matching and Source cleanup (the default for
autonomous work), and Platform layer groundwork (when the owner asks for it).
See the [README](README.md#status) for Matched function counts and
[binary findings](docs/findings.md) for evidence. CI has no disc files or PS2
toolchain, so passing CI alone does not prove matching.

### M1: all Game code matched

Work goes Source group by Source group: the groups with the fewest unmatched
functions first, then the groups the port needs first to boot. Within a group,
Parked attempts with the fewest diffs come first. The full list of unmatched
functions is generated in [docs/unmatched.md](docs/unmatched.md) (refreshed
with the README progress table); the closed issues formerly listed here keep
their investigation notes, so search the issue tracker for a function's name
before retrying it.

- [ ] Report matched, parked and fresh counts per Source group in
  `docs/unmatched.md`, sorted in work order.
- [x] Add the Handwritten asm class ([ADR 0017](docs/adr/0017-handwritten-asm-class.md)):
  `config/handwritten_asm.txt`, checked by `tools/handwritten_asm.py` and left
  out of the totals, starting with MANAGER `func_0001E9C0` and the Loader's `setCop0Epc`.
- [ ] Sort MANAGER's and GAMECORE's functions into SDK routines, Handwritten asm
  and Game code (`config/sdk_routines.txt`; MANAGER's `rand` and `srand` are identified).
- [ ] Match the Loader's remaining Game code. C data isn't supported by the
  Loader splice yet.
- [ ] Match the remaining Game code in KERNEL, MANAGER and GAMECORE, including
  their data, constants, original interfaces and Source groups.
- [x] Identify KERNEL's SDK routines by signature, and count only Game code in
  the README progress table ([#2285](https://github.com/TheRealestNwah/sotc-decomp/issues/2285)).
- [x] Sort the Loader's functions into SDK routines and Game code
  (`config/loader_functions.csv`, [ADR 0004](docs/adr/0004-finish-line-and-source-cleanup.md)).
- [x] Add a C build path for the Loader (`tools/loader_splice.py`, `src/loader/`,
  built with `-G8`).

Parked attempts (`NONMATCHING` C) stay uncounted until verified with the
original compiler and assembler, full local binary checks and passing PR CI.

### M2: Source cleanup

Starts per Source group as soon as the group is fully matched
([ADR 0004](docs/adr/0004-finish-line-and-source-cleanup.md)). One PR per group,
no matching changes mixed in, `ninja check` byte-identical.

- [ ] `include/common.h` with the base types.
- [ ] Merge each fully matched Source group into one C file with its own
  `include/<module>/<group>.h`; move structs to `include/<topic>.h` once two
  groups share them.
- [ ] Grow `config/refrun/state.toml` (game mode or scene, player and camera
  positions) as structs are decoded.
- [ ] Replace Placeholder names with descriptive ones as purposes become known
  (runs alongside the rest).

### M3: the port boots to the title screen

The port replays the boot-to-title Reference run, matching the state map frame
by frame, and its title-frame screenshot is visually close to PCSX2's. Floats
are compared with tolerances ([ADR 0018](docs/adr/0018-native-floats-compared-with-tolerances.md)).

Phases, in order. Every change to `src/` or `include/` still passes the local
byte-for-byte `ninja check`.

**Phase A: foundation** (one worker, since it touches shared files)

- [x] Prototype the address space of
  [ADR 0020](docs/adr/0020-port-memory-below-2gb.md): low image base, EE RAM and
  scratchpad at PS2 addresses, fiber stacks below 2 GB. Accept or replace the ADR.
- [x] A CMake target that compiles all Game code with `TARGET_PC`, and reports
  how many files compile.
- [x] Shared headers for what every module needs: SDK structures, register pins
  and compiler barriers that vanish on the port, and the VU0 helper interface.
- [x] Prototype loading one module's data from the Disc image and binding the C
  `extern`s to it ([ADR 0021](docs/adr/0021-module-data-from-the-owners-disc.md)).

- [x] Make the port 32-bit ([ADR 0022](docs/adr/0022-port-is-32-bit.md)), so Game
  code's structures keep their PS2 layout.

**Phase B: everything compiles and links** (up to three workers, one per module)

- [x] VU0 inline assembly rewritten as C helpers with tests.
- [x] Direct hardware register access behind the build macro.
- [x] Every Game code file compiles.
- [x] All three modules link, with stubs that stop loudly for anything missing.

**Phase C: boot to the title screen**

- [x] The port's main program: start the Game code directly (no module loader,
  IOP reboot or exception screen), with the adapters in `port/sdk/`.
- [ ] A window, audio output and input from the host (the frame is drawn by the
  CPU reference backend; `--screenshot` saves it). `sotc` built with
  `SOTC_PORT_SDL` has all three; sound and controls still need a check by hand.
- [ ] Owner records the boot-to-title Reference run (can happen during A and B).
- [ ] Fix until the run agrees. Original bugs are fixed only where they crash or
  break the port; the rest keep behaving as they did.

### M4: the first colossus is playable

The port agrees with the new-game-to-first-colossus and first-fight Reference runs.

### M5: full playthrough

The port agrees with all 20 gating Reference runs.

- [ ] Investigate original error-path contracts and address confirmed defects
  deliberately, with regression coverage. Current tracked concerns include the
  [sheet lookup missing-header read (#492)](https://github.com/TheRealestNwah/sotc-decomp/issues/492),
  [AI damage checks reading before a null guard (#490)](https://github.com/TheRealestNwah/sotc-decomp/issues/490),
  and [sequence stop using uncaptured interrupt state (#708)](https://github.com/TheRealestNwah/sotc-decomp/issues/708).
  Preserve exact original behavior during the matching phase.

### M6: 16:9 and 60 FPS (1.0)

The original timing and picture stay selectable, so Reference runs still compare.

- [ ] Game logic at a locked 60 FPS; find and fix code that assumes 30. The game
  mostly times movement by elapsed time, but this is untested.
- [ ] 16:9 through the game's own widescreen option, drawn at the window's
  resolution.

## Native port

Decisions are recorded in [ADRs 0005 to 0019](docs/adr/). In short: one source
tree with a build macro, a 32-bit Windows program first, SDL3 and SDL_GPU, CMake and Clang,
SDK routines replaced by a Platform layer, a Render translator for the game's
GS packets and VU1 microprograms, the game's own Sound driver ported to C, saves
as memory card folders, EE threads as fibers, game memory at its PS2 addresses with 4-byte pointers, native floats compared with tolerances, and Reference runs against
PCSX2 as the main check. Assets come from the owner's own Disc image; no
Original game binaries or assets are distributed. Scope is NTSC-U only for now,
and network and `host0` debug code is compiled out of the port.

### Platform layer groundwork

These don't compile the game's own C, so they run alongside matching
([ADR 0003](docs/adr/0003-match-everything-before-porting.md)). Next in order:
the runtime core, then the Render translator, then the Sound driver.

- [x] Owner dumps a full Disc image into `iso/` (needed for `NICO.DAT` and
  `SG2IOPM1.IRX`). Its executables match the NTSC-U hashes in
  [docs/findings.md](docs/findings.md).
- [x] Disc image reader and `NICO.DAT` archive parser, with asset-free tests on
  synthetic data (`port/disc/`, format in [docs/nicodat.md](docs/nicodat.md)).
- [x] Check the `NICO.DAT` header layout against the owner's Disc image with
  `nicoinfo`, and name the fields still marked unknown. The layout held; tex
  segs and special fs entries are now named. Kinds 3 and 4 of special fs key
  remain open (see the doc).
- [x] Reference run recording: capture inputs and per-frame game state from the
  Matching build in PCSX2 (`tools/refrun.py`, see `docs/reference-runs.md`).
- [ ] Owner records the inputs for the 20 gating Reference runs (checklist in
  [docs/reference-runs.md](docs/reference-runs.md#runs-that-gate-10)). State is re-recorded
  later from the same inputs as `config/refrun/state.toml` grows.
- [x] Render translator prototype fed from PCSX2 GS dumps: dump parser, GIF
  translator to API-neutral draw batches, and a CPU reference backend that
  draws one frame to a PNG (`port/render/`, `gsframe`; see
  [docs/render-translator.md](docs/render-translator.md)).
- [x] Check the Render translator against a real GS dump of the title screen:
  it matches PCSX2's screenshot once the dump is replayed 300 frames (the
  game's double-buffer copy and temporal sky glow need it; see
  docs/render-translator.md).
- [x] Runtime core: the 4 GB memory arena ([ADR 0015](docs/adr/0015-game-memory-in-a-4gb-arena.md)),
  EE threads as fibers ([ADR 0014](docs/adr/0014-ee-threads-as-fibers.md)) and an SDL3 window
  and input ([ADR 0009](docs/adr/0009-sdl3-platform-library.md)), tested with synthetic data
  (`port/runtime/`, `port/platform/`).
- [x] SDL_GPU backend for the Render translator's draw batches, with the
  reference backend as its test oracle (`port/render/gs_gpu.c`,
  `test_gs_gpu`, `gsframe --gpu`; DXIL shaders, so D3D12 only for now).
- [x] Hand-translate the roughly 14 VU1 microprogram overlay sets into C and
  check their output against the PATH1 packets in GS dumps. All 13 sets are
  in `port/render/vu1_mc_*.c`, checked bit for bit against a reference
  interpreter running the original microcode
  ([docs/vu1-microprograms.md](docs/vu1-microprograms.md)). A replay against
  GS dumps needs VU1's input recorded too, and is future work.
- [x] SDK adapters: a tested Platform layer stand-in for every SDK routine the
  Game code calls, so the matched C links and runs on the port at M3
  (inventory, contracts and order in [docs/sdk-adapters.md](docs/sdk-adapters.md);
  `port/sdk/`): libcdvd and file I/O, SIF/RPC with the Sound driver's server,
  the remaining kernel calls and the EE heap, libpad2/libvib, and
  libgraph/libdma/libpkt into the Render translator. Left for M3: the Game
  code side (its padded SDK structures and the libgcc helper calls, open
  questions in the doc).
- [x] Memory cards (libmc2) as folders ([ADR 0013](docs/adr/0013-saves-as-memory-card-folders.md);
  mapping in [docs/sdk-adapters.md](docs/sdk-adapters.md); `port/sdk/sdk_mc2.c`):
  one folder per card under the platform's data folder, the 8 MB card's
  cluster accounting, crash-safe writes. Left for M3: the host loop sets the
  save root, and the #1219 request-pool fix in the matched C.
- [x] Port the Sound driver to C ([ADR 0012](docs/adr/0012-audio-via-a-working-port-of-the-sound-driver.md);
  inventory and plan in [docs/sound-driver.md](docs/sound-driver.md)), with
  the SPU2 model, SDL3 output and its RPC server (`port/sdk/sdk_sg2_sdl.c`).
  Left for M3: the port's main program opens it.

### After 1.0

- [ ] Linux, then macOS, then Port features.

The port ships as source only until 1.0. After that, prebuilt binaries may go
on GitHub Releases, each with the maintainer's explicit permission and never
with Original game files.

### Listing in launchers (at 1.0)

The goal is to list the port in [RecompLauncher](https://recomplauncher.com/sdk)
and [Quiver Launcher](https://quiverlauncher.com). Both install and update apps
straight from a project's GitHub Releases. Both let the player bring their own
copy of the game. Neither hosts game files. A few of their rules shape the port
now, so it fits them without rework:

- **Portable build.**
  - Ship one zip per system, with the system and processor in the file name
    (`<name>-v1.0.0-Windows-x86.zip`).
  - No installer, no administrator rights, and no self-updater.
  - One program starts the game.
- **One data folder.** Saves, settings and caches all go under a single data
  path:
  - the path in `RECOMPLAUNCHER_DATA` when that variable is set;
  - otherwise a folder beside the program, or the user's usual per-user
    folder.

  Nothing is written to the registry or anywhere else outside the data folder.
  Caches go in their own `cache/` folder, so save backups skip them.
- **The Disc image as an input.** The game takes the path to the owner's Disc
  image on the command line. A `recomplauncher.json` in each release describes:
  - that input, checked as an NTSC-U disc by its `SCUS_974.72` hash, which is
    what earns the launcher's verified badge;
  - where the saves are;
  - the video settings it offers, which the launcher writes to the port's
    settings file.

  Quiver needs no file of its own. It reads the same releases.
- **Getting listed.** The maintainer submits the repository on each site:
  - RecompLauncher: a free developer account, signed in with the GitHub account
    that owns the repository.
  - Quiver: sign in, then use "Submit an app".

  Submit after the first release that plays (1.0). The RecompLauncher launcher's
  developer tools check a local build's `recomplauncher.json` before then.

### Community proposals awaiting scope decisions

[Feature request #498](https://github.com/TheRealestNwah/sotc-decomp/issues/498)
asks for Xbox-style controls, keyboard/mouse input, improved textures and
anti-aliasing, FSR, uncapped frame rates, and a launcher section for patches and
mods. Apart from the controller input, 16:9 and 60 FPS already in 1.0, these are
Port features, considered only after 1.0.

A release or tag still requires explicit maintainer permission.
