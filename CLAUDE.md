# sotc-decomp

Private, machine-specific notes (agent workflow, handoffs) live in `CLAUDE.local.md`, which is gitignored. If it exists, read it before starting work.

Matching decompilation of Shadow of the Colossus (PS2, NTSC-U `SCUS-97472`), with a Native port to PC as the long-term goal.

## Autonomous work

Unless the owner specifies a task or another stopping condition, a request to work autonomously means to continue through the backlog until usage is exhausted. Follow any requested issue order, record phase or evidence blockers before advancing, and continue to the next actionable item after each investigation or merge. An arbitrary batch boundary is not a stopping condition.

All Game code is matched and the owner has started the port: autonomous work follows the phases under M3 in `roadmap.md`. For any matching or cleanup that remains, pick work by Source group, in the order `docs/unmatched.md` lists them: the groups with the fewest unmatched functions first, then the groups the port needs first to boot. Within a group, start with the Parked attempts with the fewest diffs. Once every function in a group is matched, its Source cleanup PR comes next (see "Source cleanup").

At usage exhaustion, save a resumable handoff. Resume automatically when the five-hour usage window resets, provided no successor agent is active; do not track or self-limit against weekly usage totals.

## Goals

1. Rebuild the Original byte-for-byte from source in this repo.
2. Replace assembly with C, one Matched function at a time, keeping the build matching at every step.
3. Once all Game code is Matched functions, build the Native port on top of the matched source.

1.0 is a playable Native port on Windows (32-bit, ADR 0022), reached through milestones M1 to M6 (ADR 0019, `roadmap.md`). Platform layer work (no Game code compiled) may run alongside matching when the owner asks for it (ADR 0003).

Current phase:
- The Native port (M3) has started; see its phases in `roadmap.md`.
- The Loader `SCUS_974.72` splits with splat and rebuilds byte-for-byte from assembly.
- The three Game modules (`KERNEL.XFF`, `MANAGER.XFF`, `GAMECORE.XFF`, xff2 format in `docs/xff2.md`) split into assembly that reassembles to objects whose sections and relocations match the Original exactly.
- `ninja check` covers all of it.
- The complete Game modules rebuild byte-for-byte through `tools/xff_rebuild.py`, using original table-layout and loader metadata. `ninja check` verifies the complete files as well as sections and relocations; see `docs/xff2.md` for the metadata dependency.
- The compiler is identified (see Matching rules), and the C build works: `src/xff/<MODULE>/*.c` is compiled and spliced into the Game module (see "Matching a function").

## Matching rules

- **Never edit generated assembly to force a match.** If something doesn't match, fix the split config, the build flags or the C, never the asm by hand.
- **C must compile to identical bytes.** A function counts as a Matched function only when the compiled output matches the Original exactly, with no hand-written asm patching around it.
- **No game files in git.** Everything from the disc (`iso/`), everything splat generates (`asm/`, `*.ld`, `undefined_*_auto.txt`) and all build output stay gitignored.
- **Compiler: Sony `ee-gcc` 2.96 (`2.96-ee-001003-1`), `-O2 -G0`, assembled with that package's own `ee-as`.** Chosen by evidence (with the user's OK), recorded in `docs/findings.md`. The Loader's Game code is the exception: it uses `-O2 -G8` (globals through `$gp`, see "Loader function map" in `docs/findings.md`). Don't switch compilers or flags without new evidence. Modern binutils expands `move` and jump-table loads differently from the original assembler, so C must go through the package's `ee-as`.
- Handwritten asm (functions gcc 2.96 couldn't have shaped: nonstandard prologue/epilogue, registers against gcc's conventions, hand-laid `di`/`ei` or `sync.p`, delay slots gcc never fills) is classified, not matched from C. Record it in `config/handwritten_asm.txt` with its evidence (ADR 0017). VU0 instructions through inline asm in a gcc-shaped function don't qualify.
- SDK routines (from the Sony SDK 3.0.x libraries listed in `docs/findings.md`) get identified by signature, not decompiled by hand. Record each one in `config/sdk_routines.txt` (names and signatures only, never SDK library files or code); `tools/progress.py` leaves them out of the Game code totals.

## Toolchain (native Windows)

- Python 3.11+ with a venv: `python -m venv .venv`, then `.venv\Scripts\pip install -r requirements.txt` (installs splat, pyelftools, ninja, pytest, ruff)
- PS2 EE binutils from PS2DEV (`mips64r5900el-ps2-elf-as` / `-ld`, tested with v2.0.0 / binutils 2.45.1) on `PATH`. On this machine it's at `D:\Modding\ps2dev\ps2dev\ee\bin`. To use another prefix, pass `--cross` or set `SOTC_CROSS`.
  - The Windows build is 32-bit and needs a **32-bit** `libzstd.dll`, which it doesn't ship. Put one (from the official zstd `win32` release) next to the `.exe`s in `ee\bin`. A 64-bit copy on `PATH` (e.g. Git's) makes it fail with exit code `0xC000007B`.
  - The linker must run with `-m elf32lr5900` (set in `configure.py`). Its default `n32` mode rejects our EABI objects with "ABI is incompatible".
- No `objcopy` needed: `tools/elf2rom.py` flattens ELFs in Python (`tools/objcopy.cmd` wraps it for `splat create_config --objcopy`).
- **Original compilers** (from decomp.me's archive, `gh release download compilers --repo decompme/compilers`) are extracted under `D:\Modding\compilers\<name>` (override with `SOTC_COMPILERS`).
  - The 2.96 (and 2.9/3.2) builds are 32-bit Linux programs: they run under WSL (Ubuntu, with `python3`) with a private 32-bit libc unpacked from Ubuntu's `libc6:i386` package into `~/i386libs/root` (no `sudo`; override with `SOTC_I386_LIBS`).
  - Old 32-bit programs can't read files on `/mnt/<drive>` ("Value too large for defined data type"), so always copy inputs into WSL's `/tmp` first. `tools/try_compilers.py` does this.
  - The 2.95.x builds are Windows `cc1.exe` and run natively.
- `tools/try_compilers.py <file.c> --module GAMECORE`: compiles every function in a C file with each candidate compiler and flag set, and reports differing words against the original functions of the same name, by the same rule as the splice step (`tools/functions.py`). Useful for any matching work, not just compiler ID.
- **Decomp tools** (open source, cloned outside the repo into `D:\Modding\decomp-tools`):
  - m2c (`SOTC_M2C`) needs the `graphviz` Python package.
  - decomp-permuter (`SOTC_PERMUTER`) needs `toml`.
  - Both packages are installed in `.venv`; neither is in `requirements.txt`, since CI doesn't use them.
  - The permuter runs from Windows Python with Git's bash (`SOTC_BASH`), ee-gcc 2.96's `cpp0` under WSL, and the PS2DEV objdump. `tools/permute.py` sets that up.

## Build and check

The Original Loader must be at `iso/SCUS_974.72` (copied from the owner's own disc).

```
.venv\Scripts\python configure.py     # splits with splat if asm/ is missing or stale, writes build.ninja
.venv\Scripts\ninja                   # assemble, link, flatten -> build/SCUS_974.72.rom
.venv\Scripts\ninja check             # compare build/SCUS_974.72.rom with the Original
```

- `configure.py` re-splits the Loader by itself when `SCUS_974.72.yaml` or `symbol_addrs.txt` changed since the last split (hash in `asm/cod/.split-inputs`). Game modules are re-split when their Original XFF or the splitter changes. `configure.py --split` forces a fresh split of the Loader and the Game modules.
- Game modules: `ninja check` compares assembled sections/relocations, rebuilds complete containers with original metadata, and compares the full Game module files. `python tools/xff_split.py iso/KERNEL.XFF --check` performs only the section/relocation comparison for one module.
- `check` compares the flattened code and data images (every loaded byte). It doesn't compare ELF headers.
- `python tools/check_baserom.py` checks that `iso/SCUS_974.72` is the expected Original (SHA1 in `config/baserom.json`).

## Matching a function (Game modules)

1. Find the function in `asm/xff/<MODULE>/text.s` (`glabel <name>`). Small functions, and functions in a Source group with known ones from `tools/xff_tus.py`, are good starting points.
2. Write it in `src/xff/<MODULE>/<name>.c`. When `tools/xff_tus.py` has identified the Original source file, use one C file for it (e.g. `src/xff/GAMECORE/sword.c`), with its statics in the original order and functions in original order; otherwise one file per function. Use struct layouts with explicit padding until real headers exist.
   `python tools/similar.py <function> --module <MODULE> --show 1` lists the Matched functions whose instructions look most like it (all three modules) and prints the closest one's C, often a better start than a fresh draft.
   `python tools/m2c.py <function>` prints a first draft from m2c. Add `--through func_XXXXXXXX` when spimdisasm split the function at a tail call. Expect to fix types and structure by hand.
   For native EE type declarations, use `--ee-context types.c` (repeatable, self-contained declarations without preprocessor directives). Native `long` is 8 bytes; m2c's ordinary `--context` interprets it as 4. The wrapper adapts integer `long` to `long long` in temporary context files. Existing `--context` remains unchanged for declarations already written for m2c. Plain contexts are loaded before adapted contexts. Review the resulting draft's calls, pointer offsets and buffers; context conversion does not prove a match.
3. Iterate with `python tools/try_compilers.py src/xff/<MODULE>/<name>.c --module <MODULE> --only ee-gcc2.96 --flags "-O2 -G0"` until it says MATCH. `MATCH?` means every word matches but a same-file (section-relative) target wasn't checked, because that needs the splice step's placement; `ninja check` confirms it. `--diff` prints a side-by-side listing of each mismatch (`*` differs, `?` unchecked).
4. Run `python configure.py` (picks up new C files), then `ninja check`.
   Don't run `tools/progress.py` or touch the README progress table in a matching PR: every PR would edit the same lines and conflict with the others. The table is refreshed on main periodically, in its own PR.
5. If it's close but stuck on register allocation or instruction order, keep it as a Parked attempt in `#ifdef NONMATCHING` (with an `#else` declaring it extern if other C calls it). Then let the permuter search:
   - Before the permuter, `python tools/sweep.py <file.c> <function> --module <MODULE>` tries the usual hand edits in every combination and ranks them by differing words: `--pin VAR` (register pins), `--barriers` (an empty `asm` after each statement), `--decl-order`, and choice markers in the C (`/*@{*/ a /*@| b @}*/`) for statement order, union stores or casts. The best variant goes to `build/sweep/<function>/best.c`.
   - `python tools/permute.py setup <file.c> <function>`
   - `python tools/permute.py run build/permuter/<function> -j5 --best-only --stop-on-zero`
   - Improvements land in `build/permuter/<function>/output-<score>-*/`. A score of 0 is a match.
   - Branch targets count in the score, as offsets from the function start, so a wrong target is a difference and 0 means the same as try_compilers' MATCH (#4677). Scores from runs before this can be 1 lower per wrong target.
   - Only the target function is scored (objdump `--disassemble=<function>`), and `setup` turns off the passes that change meaning (`SEMANTIC_PASSES` in `tools/permute.py`, written to `settings.toml` as `weight_overrides`). Rerun `setup` for directories made before this, whose scores counted every function in the file.
   - Each worker compiles and disassembles candidates in-process (no Git bash or second Python per candidate) and sends its compiles to one long-lived `tools/wsl_exec_server.py` instead of starting `wsl.exe` each time, about 4x the candidates per second. `SOTC_PERMUTER_WSL_SERVER=0` turns the server off; a `compile.sh` that `setup` didn't write takes the upstream path.
   - `PERM_GENERAL`/`PERM_ONCE` can wrap register pins and barrier `asm`, for example `PERM_GENERAL(register int x asm("$16") = a;, int x = a;)`.
   - Copy the useful change back by hand, then check with try_compilers.

How it builds:
- `tools/ee_cc.py` compiles each C file with `ee-gcc` 2.96 + `ee-as` in one WSL invocation. The standard-library-only `tools/ee_asm.py` applies the same assembly preparation in WSL and in standalone compiler comparisons. Before assembling, empty `.set noreorder`/`.set reorder` pairs go before every jump or branch gcc leaves to the assembler (and around volatile accesses), because the original assembler never filled a delay slot itself (see `docs/findings.md`). The exception is the KERNEL Sg2 sound code, whose Original assembler did fill them (#3068): a file listed in `config/ee_cflags.json` with `--asm-fill-delay-slots` skips the jump and indexed-`la` barriers (volatile barriers stay). `ee_cc.py`, the permuter and `try_compilers.py` read the option from there; for a copy outside `src/`, pass it in `--flags`. List only files with that evidence. Keep the file sorted, one entry per line (`python tools/ee_cflags.py` rewrites it, and a test fails otherwise), so PRs adding entries don't conflict. Indexed `lw`, `lhu`, `lbu`, `l.s` (`lwc1`) and `sw` symbol accesses are also written out as `lui`/`addu`/load or store with `%lo` in -G0 code, since `ee-as` sometimes mis-encodes that `lui` (issues #2343, #2265, #5104 and #5935).
- Headers: `ee_cc.py`, `try_compilers.py` and the permuter copy `include/` into the WSL work dir next to the C file and pass `-I`, so `#include "common.h"` and `include/<module>/<group>.h` resolve. `ee_cc.py` writes a depfile, so editing a header rebuilds every object that includes it (#4235).
- `tools/xff_splice.py` writes `build/xff/<MODULE>/spliced/`, which is the Game module's asm with each Matched function replaced by the compiled words. Relocated words become explicit `.reloc` directives.
- The Game module is assembled from that copy and checked as usual.

The splice step refuses any C function that doesn't match the Original exactly, so a wrong function fails the build instead of slipping in. For named functions with an explicit Original symbol size, the compiled size must also match; a matching prefix is insufficient.

Inline assembly that enters `.set noreorder` must restore `.set reorder` before returning control to compiler-generated code. Leaving it enabled can omit the final return's delay-slot instruction (issue #2391).

C data (string literals, `switch` jump tables, constants and statics in `.rodata`/`.data`/`.bss`):
- Each C data section is placed where the original references it (the original relocation paired with each C reference, or an original symbol of the same name). All anchors must agree, so a C file's data has to be laid out like the original's.
- Its bytes and relocations must match there; the matching lines in `rodata.s`/`data.s` are regenerated from the C output.
- Statics have no Original names. Give them their asm label as a Placeholder name (`func_000C5468`, `T_000C5570`, `D_0017B0EC`) and they're placed at that address; a renamed static function is placed by its callers' references instead. `extern` declarations with such names reference statics that aren't Matched functions yet, section-relative like the Original.
- spimdisasm sometimes ends a function at a tail call and labels the rest `func_XXXXXXXX`. The C function replaces both; try_compilers compares the full length.
- gcc 2.96 keeps unused statics and emits them in definition order. `= 0` statics go to `.data`, uninitialized ones to `.bss`.

Splice limitations:
- Whether a reference is section-relative (same Original source file) or by name is taken from the original relocation at that spot, until the C files mirror the Original source files.

## Source cleanup

Starts per Source group as soon as every function in it is matched (ADR 0004). One PR per group, with no matching changes mixed in, and `ninja check` byte-identical.
- The group becomes one C file, named after the Original source file where `tools/xff_tus.py` or strings give one, otherwise descriptively.
- `include/common.h` holds base types; `include/<module>/<group>.h` holds a group's structs and prototypes; a struct moves to `include/<topic>.h` once two groups need it.

## Matching a function (Loader)

1. Pick a Game code row from `config/loader_functions.csv` (SDK routines are identified, not decompiled) and find it in `asm/cod/000000.s`.
2. Write it in `src/loader/<name>.c` under its Original name from the list. Reference data by its asm label as an `extern` (`extern int D_00139E04;`); `%gp_rel` operands need a global of 8 bytes or less so gcc uses `$gp` too.
3. Iterate with `python tools/try_compilers.py src/loader/<name>.c --module LOADER --only ee-gcc2.96` (`-O2 -G8` by default). It reads the Original from `asm/cod/000000.s`, whose relocation targets carry Placeholder names, so a match shows as `MATCH?` and `ninja check` confirms it.
4. `tools/ee_cc.py` builds `src/loader/` with `-O2 -G8`. Run `python configure.py`, then `ninja check`. `tools/loader_splice.py` refuses a function whose words, relocation types or targets differ from the Original, or whose size differs.
5. `switch` jump tables work: the C `.rodata` is placed where the original's `%lo` operands put it, and each entry must equal the original table's word (from `asm/data/cod/036100.rodata.s`), which stays in the build. Other C data (string literals, constants, statics) isn't supported yet, so functions that need it have to wait.
6. For register allocation or ordering differences, the permuter works on Loader functions too: `python tools/permute.py setup <file.c> <name> --module LOADER` reads the original from `asm/cod/000000.s` and compiles candidates with `-O2 -G8` wherever the file is (`tools/ee_cc.py --loader`).

## Tests and lint

- `pytest` covers the Python tools in `tools/` and `configure.py`'s helpers
- `ruff check .` and `ruff format --check .` (fix with `ruff format .`)
- CI (`.github/workflows/ci.yml`) runs both on every PR. CI has no game files and no PS2 toolchain, so it can't run the matching build.
- `python tools/port_compile.py` builds all of `src/xff/` for the port (the `sotc_game` CMake target, `TARGET_PC`, not in the default build) and reports how many files compile; `--errors` lists the rest.
- `python tools/proto_check.py` compares every call in the port's C files with the definition (argument count, order, float/int/64-bit and return classes), since the PS2 ABI forgives orders that x86 doesn't. It needs clang, no game files, and CI's `port-windows` job runs it; run it on Windows, since Linux's ABI and `inline` rules give other answers. There it compiles `src/` for the GNU target the port builds Game code with, which passes structs by value on the stack where the MSVC one passes a pointer. Fix a mismatch under `TARGET_PC` so the PS2 tokens don't change. A call through a stored pointer that passes both ints and floats must use `PS2_CALL(fn, args)` (`include/port.h`): the port reorders them for the callee from the signature table `port_link.py` generates. It also flags a by-value struct declaration called with a pointer through a cast: the compiler still copies the struct, so declare the pointer under `TARGET_PC`.
- On Windows the port builds Game code (and the Loader's) with `--target=i686-pc-windows-gnu -mno-ms-bitfields`, so bit-fields pack as the PS2's gcc packed them; the MSVC target gets about 26 of its structures wrong without any diagnostic. System headers aren't available to it: declare what's needed.
- The port's Game code is built with `-O2` (not under the sanitizers) through `tools/keep_statics.py`. The optimizer exposes what an unoptimized build hid: a callee's result passed through a `void` function, and variables or locals read across their neighbours (give them one struct under `TARGET_PC`). To find such a file, compile half the files without `-O2` and compare `--state` output.
- The PS2 has no NaN or infinity: `0x7FFFFFFF` and `0xFFFFFFFF` are its largest floats, used as "nothing found" sentinels, and NaN on x86. Module data's `extern float` constants are clamped as the port loads them (`tools/module_data.py`); a constant written in a C file uses `PS2_MAX_BITS` / `PS2_MIN_BITS` (`include/port.h`).
- `port/` (Native port) builds with CMake and Clang, and its tests use synthetic data only:
  `cmake -S port -B build/port -G Ninja -DCMAKE_C_COMPILER=clang -DSOTC_PORT_WERROR=ON`, then `cmake --build build/port` and `ctest --test-dir build/port`.
  The port is 32-bit (ADR 0022): CMake picks `i686-pc-windows-msvc` on Windows and `-m32` on Linux, and refuses a 64-bit build folder (delete it).
  CI also runs them with `-DSOTC_PORT_SANITIZE=ON` (ASan and UBSan) on Linux; LLVM for Windows has no 32-bit ASan runtime, so that option doesn't link there.
  - On Windows, Clang is at `C:\Program Files\LLVM\bin` (not on `PATH` by default).
  - `-DSOTC_PORT_SDL=ON` adds the SDL3 window layer, `padview`, the SDL_GPU backend (`sotc_render_gpu`), `gsframe --gpu`, the `test_gs_gpu` oracle test, the SDL3 audio output (`sotc_sound_sdl`), `soundcheck`, `test_sound_out` and `test_sdk_sg2_sdl`. It uses an installed SDL3 or fetches release 3.4.22 (FetchContent, ten minutes to configure the first time on Windows). It's off by default; CI's `port-sdl` job builds it and runs its tests, where `test_gs_gpu` skips (exit 77) for want of a GPU device.
  - GPU shaders are HLSL in `port/render/shaders/gs_draw.hlsl`, precompiled to DXIL and checked in as `port/render/gs_gpu_shaders.h`. After editing the HLSL, rerun `python port/render/shaders/compile_shaders.py` (needs the Windows SDK's `dxc.exe`; `--dxc` or `SOTC_DXC` overrides); `tests/test_port_shaders.py` fails while the header is stale. DXIL only, so the backend runs on D3D12 (Windows); SPIR-V waits for the Linux target.

## Layout

- `SCUS_974.72.yaml`: splat config. Its `sha1` is the flattened image's hash, not the ELF's.
- `symbol_addrs.txt`: named symbols (hand-maintained). `linker_script_extra.ld`: entry point.
- `configure.py`: generates `build.ninja`
- `tools/`: helper scripts; `tests/` covers them with synthetic data (CI has no game files)
  - `elf2rom.py`, `check.py`, `check_baserom.py`: Loader
  - `xff2.py`: XFF reader/writer and XFF <-> ELF converter (`info`, `to-elf`, `from-elf`, `roundtrip`)
  - `xff_rebuild.py`: rebuilds complete Game modules from assembled payloads and original layout metadata, verifying symbol locations and relocations
  - `xff_split.py`: disassembles an XFF with spimdisasm, then post-processes the asm so it reassembles exactly (rules in its docstring)
  - `loader_funcs.py`: sorts the Loader's functions into Game code and SDK routines (`--write` regenerates `config/loader_functions.csv`, `--check` checks it)
  - `xff_tus.py`: infers Source groups from relocations (`--list` prints every group); results summarized in `docs/findings.md`
  - `ee_cc.py`: compiles one C file with the game's toolchain
  - `ee_cflags.py`: keeps `config/ee_cflags.json` sorted, one entry per line (`--check` only reports)
  - `ee_asm.py`: prepares compiler assembly for the Original assembler, on Windows or in WSL
  - `functions.py`: reads a function's words and relocations from an Original Game module or compiled C, and holds the one rule for whether two functions match (`compare`), used by try_compilers, the permuter and xff_splice
  - `xff_splice.py`: splices compiled C functions into a Game module's asm, verifying they match
  - `proto_check.py`: checks calls against definitions for the port (see "Tests and lint")
  - `port_compile.py`: counts the Game code files that compile for the port
  - `module_data.py`: generates the port's binding of a Game module's data (blocks with its symbols, and a relocation map) from the owner's XFF; output stays in the build folder
  - `port_link.py`: generates what linking Game code for the port needs: every module's data binding, stubs that stop loudly for what's missing, and the resolver for pointers in the data; it also exposes statics the data points at, maps the SDK kernel names to `ee_`, and reserves a stand-in address per data-file import
  - `loader_splice.py`: the same for the Loader's asm (`src/loader/`)
  - `try_compilers.py`: compiles C with candidate compilers/flags and diffs against the original functions
  - `progress.py`: refreshes the README progress table from each Game module's symbol table, relocations and the current spliced assembly (run `ninja check` first)
    `--unmatched docs/unmatched.md` lists the real unmatched functions per module (tails split off by spimdisasm excluded)
  - `sdk_routines.py`: checks `config/sdk_routines.txt`, the SDK routines identified in the Game modules by signature, and prints entries for new ones
  - `handwritten_asm.py`: the same for `config/handwritten_asm.txt`, the Handwritten asm in the Loader and the Game modules (ADR 0017)
  - `m2c.py`, `permute.py`: run m2c and decomp-permuter on an XFF function
  - `port_sweep.py`: runs every colossus fight in the built port (needs the Disc image; see `port/game/` under `port/`)
  - `wsl_exec_server.py`: runs commands sent as JSON lines inside one WSL process (the permuter's compile server)
  - `sweep.py`: compiles every combination of hand-tuning edits to one function and ranks them
  - `keep_statics.py`: the compiler launcher for the port's optimized Game code: keeps statics that only address names reach, and claims no alignment the game's pointers don't have
  - `memory_limit.py`: caps each sweep or permuter process at 4 GB, so a runaway one fails instead of taking the PC down
  - `similar.py`: finds the Matched functions most like a given one and prints their C
  - `port_drive.py`: plays the port from a command script (`config/port_drive/`), steering by the game's state through `sotc --drive on`; `--follow` waits for more commands while the game is paused, and each run writes the pads it sent as `inputs.p2m2`
  - `refrun.py`: records and diffs Reference runs from PCSX2 (`docs/reference-runs.md`), with `pine.py` (PCSX2 PINE client), `p2m2.py` (Input Recording files) and `disc.py` (reads files from a Disc image)
- `asm/xff/<MODULE>/`: generated Game module assembly (gitignored like all asm)
- `include/xff_macro.inc`: label macros for Game module asm. Labels are local by default; `.globl` comes from the original symbol table.
- `include/`: `macro.inc`, `labels.inc`, `include_asm.h` (splat helpers) and, later, headers
  - `port.h`: what Game code writes so the Native port can build it: `REGPIN("$n")` for register pins, `ASM_BARRIER`/`ASM_BARRIER_VOLATILE` for empty asm, `ASM_COPY`/`ASM_COPY_F`/`ASM_COPY_LIVE` for copies through asm, `EE_LONG` for the EE's 64-bit `long` (never write `long`). Each expands to exactly the original tokens on the Matching build
  - `vu0.h`: the shared VU0 helpers, inline asm on the PS2 and declarations on the port (`TARGET_PC`)
  - `sce.h`: SDK types Game code shares
- `src/xff/<MODULE>/`: Matched functions for the Game modules, one file per function for now
- `src/loader/`: Matched functions for the Loader's Game code
- `experiments/`: C used to identify the compiler (not part of the build)
- `port/`: the Native port, separate from the matching build (ADRs 0005 and 0010)
  - `disc/disc_image.c`: reads files from the owner's Disc image (ISO 9660, 2048- or 2352-byte sectors)
  - `disc/nicodat.c`: parses the `NICO.DAT` header (format in `docs/nicodat.md`)
  - `tools/nicoinfo.c`: prints a Disc image's `NICO.DAT` table of contents
  - `render/`: the Render translator prototype (`docs/render-translator.md`): `gsdump.c` reads PCSX2 GS dumps, `gs_vram.c` models GS memory layouts, `gs_translate.c` turns GIF packets into draw batches, `gs_ref.c` is the CPU reference backend, `gs_gpu.c` the SDL_GPU backend (`SOTC_PORT_SDL` only) with its SDL-free state mapping in `gs_gpu_map.c` and shaders in `shaders/`; `vu1.c` is the VU1 reference interpreter and disassembler, `vu1_mc.c` loads the microprogram sets from the owner's `MANAGER.XFF`, and `vu1_mc_<set>.c` are the microprograms translated to C (`docs/vu1-microprograms.md`)
  - `tools/vu1dis.c`: prints a VU1 microprogram set's listing from the owner's `MANAGER.XFF` (local use; never commit its output)
  - `tools/gsframe.c`: draws one frame of a GS dump to a PNG, next to PCSX2's screenshot; `--gpu` draws it through the GPU backend too and prints the difference
  - `runtime/`: the runtime core. `fiber.c` switches fibers (Win32 fibers, ucontext elsewhere), `ee_kernel.c` models the EE kernel's threads, semaphores, `DelayThread` (virtual clock) and interrupt handlers on them with deterministic cooperative scheduling (ADR 0014; `ee_`-prefixed SDK names). `lowmem.c` is game memory (PS2 RAM and scratchpad at their addresses, ADRs 0020 and 0022), for programs linked with CMake's `sotc_low_memory()`. `module_data.c` fills those blocks from the XFF on the Disc image and relocates them (ADR 0021; `test_module_kernel` runs when `iso/KERNEL.XFF` and a Disc image exist, `test_module_data` always)
  - `platform/`: the Platform layer on SDL3 (ADR 0009). `pad.c` maps host gamepads and keyboards to a DualShock 2 state and report (no SDL, unit-tested); `sdl_platform.c` is the window, NTSC-paced frame loop, input and the save root for the memory card folders, built only with `SOTC_PORT_SDL`
  - `sdk/`: the SDK adapters, the Platform layer's stand-ins for the SDK routines Game code calls (inventory and contracts in `docs/sdk-adapters.md`). `sdk_kernel.h` maps the SDK kernel names onto `ee_kernel` and `sdk_kernel.c` adds the cache/debug no-ops and the EE heap in the arena (`ee_malloc`), `sdk_alloc.c` is the range allocator behind it and the IOP heap, `sdk_iop.c` is the 2 MB IOP memory, `sdk_cdvd.c` libcdvd over the Disc image, `sdk_fileio.c` the read-only `cdrom0:` file I/O, `sdk_sif.c` SIF RPC (in-process server table), SIF DMA, the IOP heap and module bookkeeping, `sdk_sg2.c` the Sound driver registered as its RPC server, `sdk_sg2_sdl.c` that server on the SPU2 model and SDL3 audio (`SOTC_PORT_SDL` only), `sdk_pad.c` libpad2/libvib over `pad.c`, `sdk_graph.c` libgraph over the Render translator, `sdk_dma.c` libdma and libpkt (DMA chains), `sdk_vif.c` VIF1 (UNPACK, microcode upload and calls, run by their C translations or else the VU1 interpreter, and DIRECT), `sdk_hostfs.c` the host file calls (UTF-8 paths, wide API on Windows, crash-safe replace) for the memory card folders, `sdk_mc2.c` libmc2 over them (one folder per card under a save root, ADR 0013)
  - `tools/padview.c`: opens the window and prints the pad state, to check the mapping by hand (`SOTC_PORT_SDL` only)
  - `tools/soundcheck.c`: plays a synthetic arpeggio through the Sound driver, libsd, the SPU2 model and SDL3 audio, to check the chain by ear (`SOTC_PORT_SDL` only)
  - `vu0/`: VU0 macro mode in C. `vu0.c` is the port's side of `include/vu0.h` and `include/vu0_ext.h`; `vu0_regs.h` holds the registers, ACC, Q and one function per operation (`docs/vu0.md`, "The port")
    `vu0_gpr.h` holds the EE registers and MMI operations Game code's own asm also uses
  - `game/`: the port program itself. `main.c` loads the modules' data from the Disc image and runs KERNEL's entry on an EE thread, one vsync per loop; `loader.c` is the Loader's side (`LoaderSys*`, the modules' exported names, and patching the code to the names the game's data files define); `subthread.c` runs KERNEL's subthreads on fibers; `handwritten.c` is Handwritten asm in C. `--screenshot file.ppm` saves the last frame. `--state file.jsonl` writes the boot-to-title Reference run's fields for `tools/refrun.py diff` (keep them in step with `config/refrun/state.toml`), `--draw off` skips the rasterizing for long runs, and `--pads file.p2m2` replays an Input Recording (`tools/p2m2.py` writes them too, for scripted input). `--saves <folder>` holds the memory card (default `saves`); SDL builds run the GS translator on a second thread (`platform/sdl_gs_thread.c`), and `--gs-thread off` keeps it on the game's; `--tap N` presses Cross every N frames to get past menus (`--button start` presses Start); `--walk N` stops tapping at frame N and holds the left stick down; `--every N` also saves a frame every N. `--drive on` takes each frame's pad from stdin (`game/drive.c`, `tools/port_drive.py`). `cmake --build build/port --target sotc` (needs the XFFs in `iso/`), then `build/port/sotc <Disc image> [--frames N]`; Built with `-DSOTC_PORT_SDL=ON` and run without `--frames`, it opens a window with sound, gamepad and keyboard input, draws with the SDL_GPU backend (the CPU reference backend without a device), keeps saves in the per-user data folder and runs until the window closes (the SDL build links with `/FORCE:MULTIPLE`: the game's libm wins over SDL's copies of the CRT's inline float functions, so its link warns about duplicates). To play, configure with `-DCMAKE_BUILD_TYPE=Release` (the default is a debug build, somewhat slower). `--colossus N` (1 to 16) skips the title and opening (the developers' demo flag) and, at frame `--warp F`, jumps to that colossus's fight as time attack does; `--gpu on` draws on the GPU without a window (SDL builds), far faster than the CPU backend. `tools/port_sweep.py` runs all 16 fights that way with seeded random input, to find crashes and hangs. `tools/port_fight.py N` drives colossus N's fight paths through `--drive` (hit, die and retry, grab a weak point by skeleton node, stab the last of its life). Anything missing stops with `port: <name> is not implemented` (run under `lldb` for a backtrace)
  - `sound/`: the Sound driver port (`docs/sound-driver.md`). `sd.h` is the libsd interface the driver calls; `iop_cpu.c` (R3000 interpreter), `irx.c` (IRX loader) and `sg2_ref.c` (the owner's `SG2IOPM1.IRX` on the interpreter) are its test oracle; `sg2drv.c` is the driver in C; `spu2.c` is the SPU2 model (voices, reverb and core mixer) and `sd_spu2.c` the libsd routines over it; `sound_out.c` (SDL3 audio, `SOTC_PORT_SDL` only) plays the model's output. `test_sg2_ref` and `test_sg2drv` read the driver from the Disc image in `SOTC_PORT_DISC_IMAGE` (default: the first `iso/*.iso`); without one, `test_sg2_ref` passes and `test_sg2drv` runs only its hand-worked checks
  - `tests/`: CTest programs on synthetic data (images, archives, threads, input)
- `docs/findings.md`: what we know about the binaries, the compiler and the SDK
- `config/baserom.json`: expected Original Loader path and SHA1
- `config/refrun/state.toml`: the state map, listing the game state each Reference run frame records
- `refruns/`: local Reference runs (gitignored: they need the disc)
- `config/sdk_routines.txt`: SDK routines identified in the Game modules (name, library, size, signature)
- `config/handwritten_asm.txt`: Handwritten asm (module, name, size, signature, evidence), left out of the totals
- `config/loader_functions.csv`: every Loader function with its Original or Placeholder name, class (Game code / SDK routine) and library

## Gotchas

- The original sections aren't 16-byte aligned, so the splat config sets `ld_align_section_vram_end: False`. Re-enabling it shifts everything after `.text`.
- `.data_nop` (0x39D84) is typed `sdata` in the splat config so it links between `.lit4` and `.sdata`. As `data` it would be linked too early.
- `.text_nop` and `.reginfo` sit in the data blob at `0x31BAC`. That's fine for the image match, but not a real `.reginfo`.
- Windows PowerShell 5 here: `Set-Content -NoNewline` isn't available. Read and write generated asm as latin-1 (some strings are Shift-JIS; never round-trip it through ASCII).
- spimdisasm quirks the XFF post-processing works around:
  - it gets some section-relative addresses wrong in MANAGER (extra VU sections);
  - it drops addends on imported symbols;
  - it decodes some code as `.word`.
  The tool checks every relocated line against the original relocation and falls back to raw bytes plus an explicit `.reloc` when they disagree. Don't remove those checks.
- The Game modules reference a global defined in the same Original source file as section+offset, but a global from another file by name. That's a hint at Original source file boundaries, useful later when splitting into C files.

## Worktrees

- Agent work happens in one worktree per task under `.worktrees/` (gitignored).
- Once a task's PR has merged (or the task is dropped), remove its worktree with `git worktree remove .worktrees/<name>` and delete its local branch with `git branch -D <branch>` (`-D` because squash merges don't look merged to git). Record anything worth keeping in the handoff first.
- Before starting a new task, remove any leftover worktrees whose PRs have merged. Leave alone worktrees with uncommitted changes or unmerged work, since another agent may own them.
- Delete a merged task branch on GitHub with `git -C D:/Projects/sotc-decomp push origin --delete claude/<branch>`, as its own command (no `cd ... &&`). Nick's PC allows exactly that form without a permission prompt; other forms get blocked by auto mode.

## Agent skills

### Issue tracker

Issues live in this repo's GitHub Issues, managed with the `gh` CLI. See `docs/agents/issue-tracker.md`.

- Open and label issues for bugs, including bugs discovered during development, and feature requests explicitly requested by the project owner.
- Track routine development, matching decompilation, maintenance, refactoring and documentation directly through focused PRs. These work items do not need issues.
- Outside contributors must open an issue to discuss their proposed change before opening a PR.
- This project-specific policy replaces the general requirement to file an issue before every work item. Keep one PR per work item and retain the normal verification and CI gates.

### Triage labels

Default five-role vocabulary: `needs-triage`, `needs-info`, `ready-for-agent`, `ready-for-human`, `wontfix`. See `docs/agents/triage-labels.md`.

### Domain docs

Single-context: one `GLOSSARY.md` and `docs/adr/` at the repo root. See `docs/agents/domain.md`.
