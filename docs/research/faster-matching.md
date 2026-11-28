# Faster matching: permuter, tools, automation, agents, throughput

Research note, 2026-11-28. Every claim below cites a primary source: upstream code or docs pinned to a commit, a paper's abstract, or this repo's own files and notes. Claims I could not verify from a primary source are marked **unverified**. Nothing was run to produce this note (no permuter, compiler or ninja runs), so every performance number is either a measurement quoted from the repo's notes or an estimate labelled as one.

Pinned upstream sources used throughout:

| Short name | Repository and commit |
|---|---|
| PERM | https://github.com/simonlindholm/decomp-permuter/blob/860b6d95b5350c2677c89b0c195c7bf3bb6bad0b (local copy at `D:/Modding/decomp-tools/decomp-permuter` is 8556c81, 3 commits behind, none relevant: "Add profiling timer for ipc", an import.py fix, a mypy fix) |
| M2C | https://github.com/matt-kempster/m2c/blob/c632946b8cfbe8fce442b522dba92dfa72f1f317 |
| ASMD | https://github.com/simonlindholm/asm-differ/blob/0dd09af8f8008f1f880327cf0aca3b26d2562ea2 |
| DME | https://github.com/decompme/decomp.me/blob/9f7859f5c52a65faa84f44ba7ac349a409092f51 |
| OBJD | https://github.com/encounter/objdiff/blob/9aeec9cbab1a056ade7dc1f1625aacc41b0f8511 |
| P2 | https://github.com/parappadev/parappa2/blob/45694de3b6ed8d8bb0514e27bcaf091198698faf |
| SK2 | https://github.com/cdlewis/snowboardkids2-decomp/blob/15bbeac7a2a6472aaff25e6536c70c5f15105165 |
| CODDOG | https://github.com/ethteck/coddog/blob/a72e89e43500d5c90e6744265a423c65112e5e4a |

Local files are cited at this repo's `a0e89c01` (for example, `tools/permute.py:190-199`).

## Summary

1. **The permuter scores the whole object, not just the target function.**
   - Our objdump wrapper dumps every function in the candidate object (`tools/permute.py:342-348`). Upstream `simplify_objdump` does not filter by function.
   - The scorer charges each candidate instruction that has no counterpart in the target 100 points as an insertion (PERM `src/scorer.py` L212-218 and L273-281).
   - In about 217 of the 445 parked files, the file has more than one function. There, every sibling function the compiler emits inflates the base score.
   - This matches the notes: "baseline is broken for these alabel functions (scores ~28k for 7-19 diffs)" and "scored base 16710 regardless of 7 vs 14 diffs" (`docs/handoff.md` around lines 3936 and 2805).
   - Unverified for each case: texScaleClut is a single-function file today, so its 16710 needs a separate `--debug` look.
   - The fix is cheap: filter objdump to the target with `--disassemble=<func>`.
2. **Our search keeps passes that break semantics.** We ship no `weight_overrides`.
   - The default passes include `perm_remove_var`, `perm_randomize_function_type`, `perm_randomize_external_type` and `perm_remove_ast` (PERM `default_weights.toml` L15-40).
   - These match the junk outputs recorded in the notes: a fabricated `volatile int` prototype and an uninitialized `new_var`.
   - Zeroing those weights is a one-line change in `setup`.
3. **The cost per candidate is mostly process overhead, not cc1.** Each candidate pays for:
   - Git bash, then Windows Python (`tools/ee_cc.py`), then one `wsl.exe` launch;
   - a copy over 9P;
   - Windows Python again, then `objdump.exe` (`tools/permute.py:190-199`, `342-348`).
   - Measured `wsl -e true` takes 236-330 ms, and Python startup takes 138-214 ms (my measurements on the loaded machine). That puts the fixed cost at roughly 0.7-1.2 s per candidate (estimate).
   - Observed rates are about 0.1-0.5 iterations/s.
   - The remedy: run the whole permuter inside WSL on ext4, or keep a persistent compile server. Microsoft recommends keeping files in the WSL filesystem when working from Linux tools.
4. **Our tricks are scriptable.** The recorded hand-tuning tricks (register pins, empty asm barriers, statement and declaration order) are discrete choices.
   - The permuter's PERM macros (`PERM_GENERAL`, `PERM_LINESWAP`, `PERM_ONCE`) enumerate such choices exhaustively.
   - Our wrapper encodes every `__asm__` to base64 before the permuter parses PERM macros (`tools/permute.py:405-429`), so macros that wrap asm or pins probably break (unverified).
   - A small sweep driver that compiles N variants per WSL call is the robust route.
5. **Agent-driven matching is established practice in other projects.**
   - SK2 ships a task runner that hands Claude one candidate function at a time, together with similar already-matched functions found by n-gram and Levenshtein similarity (SK2 `task-runner/decompile-unmatched/task.yaml`, `tools/find_similar_functions.py` L277-331).
   - Academic matching-decompilation systems (Echo, arXiv:2609.18706) use the same recompile, score and repair loop.
   - Our workflow already does this by hand. The missing pieces are a "similar matched function" finder and a candidate scorer.

## 1. decomp-permuter internals

**How a run proceeds.**
- `main.py` reads `settings.toml`: `compiler_type`, `weight_overrides`, `func_name` and `objdump_command` (PERM `src/main.py` L333-371).
- It then calls `c_source = preprocess(base_c)` before building the `Permuter` (L373).
- A candidate is built by deep-copying and randomizing only the target function. The full TU source is still written out and compiled (PERM `src/candidate.py` L45-91).
- Each compile is one subprocess: `bash compile.sh in.c -o out.o` (PERM `src/compiler.py` L25-76).
- Scores are cached by candidate source hash, up to 100000 entries (PERM `src/permuter.py` L199-221).

**Search strategy.**
- Each iteration applies one weighted random pass inside the `PERM_RANDOMIZE` region (PERM `src/randomizer.py` L2694 and L155-177; pass list L2627-2665).
- With probability `keep_prob` (default 0.6, PERM `src/main.py` L61 and L710-717), the next candidate keeps mutating the previous one. Otherwise it restarts from the base (PERM `src/permuter.py` L165-185). So the default is a random walk that often drifts away from the base.
- Non-random PERM macros are enumerated exhaustively in shuffled order (PERM `src/perm/eval.py` L7-34).
- If any multi-choice PERM macro is present, randomization is disabled unless `PERM_RANDOMIZE` is also present (PERM `README.md` L68).

**Scoring.**
- The scorer compares the mnemonic sequence of the target object with that of the candidate, using difflib by default or `--algorithm levenshtein` (PERM `src/scorer.py` L197-203; `src/main.py` L703-708).
- Penalties: register-only difference 5, stack difference 1, branch difference 1, reordering 60, insertion 100, deletion 100 (PERM `src/scorer.py` L12-19).
- Reorderings are counted as matched insertion and deletion pairs (L273-281).
- Stack differences are ignored unless `--stack-diffs` is given (PERM `README.md` L96-102).
- The `simplify_objdump` step skips symbol header lines and trailing nops. It does not restrict output to `func_name` (PERM `src/objdump.py` L594-690). The candidate object is dumped by `objdump_command + [o_file]` (PERM `src/objdump.py` L709-730).

**Useful flags** (PERM `src/main.py` L636-785):
- `--debug` compiles and scores only the base, and prints the aligned diff and the penalty list (`src/scorer.py` L220-285). This is the tool for checking a baseline.
- `--show-timings` prints the split between permuting, compiling and scoring.
- `--speed 1-100` throttles resource use.
- Others: `--better-only`, `--best-only`, `--stop-on-zero`, `--only-if-below N`, `--no-context-output`, and the hidden `--seed`.

**Weights.**
- The defaults come from `[base]`, with a `[gcc]` overlay (PERM `default_weights.toml` L4-73). The overlay downweights IDO-oriented passes to 0.5 and raises `perm_alias_array` to 3.
- These passes change semantics:
  - `perm_randomize_function_type` changes prototypes (PERM `src/randomizer.py` docstring L955).
  - `perm_remove_var` replaces "all its instances with a randomly chosen variable" (L2577).
  - `perm_remove_ast` (L2096) and `perm_randomize_external_type` (default 5, `default_weights.toml` L15).
- No pass inserts register-asm pins or empty asm statements. The pass list at `src/randomizer.py` L2627-2665 has nothing of the kind.

**Upstream advice** (PERM `README.md` L104-116): the permuter is best at the end, for register allocation. It "finds nonsensical changes", and you should re-permute from improved bases.

**permuter@home (`-J`).**
- It distributes compiles to remote workers. It is not available on native Windows; WSL works (PERM `README.md` L70-79).
- The worker image (`decompals/pah-docker`) ships only N64 compilers: IDO 5.3/7.1 and GCC 2.8.1 (unverified beyond its README). So `-J` would not help with ee-gcc 2.96 without our own worker image.

**How it applies here.** Our `tools/permute.py` differs from the upstream flow in three ways that matter.
- (a) `setup` keeps every function of the C file in `base.c` (`only_target`, `tools/permute.py:114-125`). The `objdump` wrapper then runs `objdump -drz` over the whole object (`tools/permute.py:342-348`), while `target.o` holds only the target's words.
  - Each sibling function's instructions are therefore charged as insertions at 100 each, which yields large base scores that don't follow the real diff count.
  - The upstream manual setup prunes other functions instead (`strip_other_fns.py`, PERM `USAGE.md`; `import.py` L625-697).
  - We shouldn't prune, because same-file callees change codegen (memory note "same-file callee fixes likely-branch"). Filtering at objdump is the right fix.
  - binutils documents that with `--disassemble=symbol` "disassembly will stop at the end of the function" (https://sourceware.org/binutils/docs/binutils/objdump.html, anchor `index-disassembling-object-code`).
  - The wrapper can read `func_name` from `settings.toml` in the working directory.
  - Unverified: ee-gcc 2.96 objects carry ELF function sizes. If they don't, objdump stops at the next symbol, which is still correct for our purpose.
- (b) `settings.toml` (`tools/permute.py:195-199`) writes no `weight_overrides`. Adding a block that sets the semantics-breaking passes to 0 removes a known class of junk outputs (`docs/handoff.md` around lines 1867 and 2391).
- (c) `preprocess` is replaced. cpp0 runs under WSL, then `protect_inline_asm` base64-encodes every asm statement and register-asm declarator (`tools/permute.py:284-340`, `405-429`). This happens before PERM macros are parsed.
  - Upstream already implements `PERM_IGNORE` by emitting the same `#pragma _permuter b64literal` (PERM `src/perm/perm.py` L151; `src/ast_util.py` L73).
  - So `PERM_GENERAL(__asm__(...);, )` probably ends up with a pragma line inside the macro arguments. Unverified: test it on a toy file with `--debug` before relying on it.

## 2. Alternatives and complements

**decomp.me (cromper).**
- ee-gcc 2.96 is defined as `GCCPS2Compiler(id="ee-gcc2.96", cc='"${COMPILER_DIR}"/bin/ee-gcc -c -B "${COMPILER_DIR}"/bin/ee- $COMPILER_FLAGS ...')` (DME `cromper/cromper/compilers.py` L711-714). It runs natively on Linux (`cromper/compilers/compilers.linux.yaml` L153, with no darwin entry).
- The PS2 platform assembles and diffs with `mips-ps2-decompals-as -march=r5900` (DME `cromper/cromper/platforms.py` L183-190). The diff engine is asm-differ (DME `cromper/pyproject.toml` L16).
- decomp.me gets the package assembler through `-B`, but not our `tools/ee_asm.py` delay-slot barriers and indexed-load rewrite. So its scratches can disagree with our build on the exact functions where those rules matter (inference from CLAUDE.md "How it builds"; not tested).
- Self-hosting is documented in DME `docs/COMPILER.md` and `docs/CONTRIBUTING.md`.
- The permuter's `import.py --decompme` can upload a scratch (PERM `src/import.py` L699-765, L898).

**asm-differ** (ASMD `diff.py`):
- object diffing `-o` (L143-148);
- per-symbol ELF diff `-e SYMBOL` (L167-173), which requires objdump 2.33+;
- watch mode `-w` (L296-303), recommended together with `-m/--make` (L232);
- a three-way diff against the previous build `-3` (L328-335);
- `--algorithm levenshtein|difflib`, where Levenshtein is the default and "gives the minimum diff" (L354-361).
- It has an `mipsee` arch using `-m mips:5900` (L2964).

**objdiff** (OBJD `README.md`):
- a GUI and `objdiff-cli` (L179-182);
- MIPS PS2 support (L23);
- a project `objdiff.json` with units (`target_path`, `base_path`), `custom_make: "ninja"`, and `watch_patterns` that rebuild and re-diff on save (L56-66, L80-153);
- progress reports (L16).
- parappa2 generates `objdiff.json` with a decomp.me `scratch` preset per unit (P2 `configure.py` around L395-420).

**m2c** (M2C `m2c/main.py`):
- `-t mipsee-gcc-c` (L600-615; README L38-46);
- `--valid-syntax`, whose output is "likely to directly compile without edits" and feeds the permuter (README L222-236);
- `--reg-vars REGS`, which uses single variables for the given registers instead of temps and phis (L690-695);
- `--goto PATTERN` (L697-705), `--no-andor` (L660-664), `--deterministic-vars` (L581-586), `--stack-structs` (L429), and `--passes N` (L617-625).
- Our `tools/m2c.py` already passes unknown arguments through (`tools/m2c.py:270-281`).

**Other PS2 decomps.**
- parappa2 uses `ee-gcc29` for the build but writes a `permuter_settings.toml` pointing at ee-gcc 2.96 with `mips-linux-gnu-as -march=r5900 -mabi=eabi` (P2 `configure.py` L41-57, L103-115).
- The ICO decomp builds with ee-gcc 2.9-991111-01 and uses the SCE ee-as 2.10-ee-001003-1 only for SDK archives (https://github.com/nathanialf/ico/blob/5ebb9a4bd285ff63dac17ad5689a41c1a8663442/README.md L254-256).
- Neither has a permuter-throughput setup we could reuse.

**Assembler shims and settings files.**
- maspsx is the PS1 analogue of our `ee_asm.py`: it "massages" gcc output so GNU `as` reproduces the original assembler's object (https://github.com/mkst/maspsx/blob/2ef6e9cdd32a08d63955bd1982cb07d2c9e912fc/README.md L1-8). It validates our approach; it isn't a replacement.
- decompals/old-gcc ships native builds of many old GCC versions, but no ee-gcc 2.96 (https://github.com/decompals/old-gcc/blob/cf70ec58bce58128732062bc9930045c82904cbb/README.md L7-21).
- coddog reads a project `decomp.yaml` (decomp-settings) to find similar functions (`match`), clusters of duplicates (`cluster`), shared runs of instructions (`submatch`) and functions shared across binaries (`compare2`, `compare-n`) (CODDOG `README.md`; configuration section around L96-97).

**How it applies here.**
- For interactive work, asm-differ `-o -w -3` or objdiff with `custom_make: "ninja"` would give an on-save diff, replacing repeated `try_compilers.py --diff` runs.
- Both need a per-function object pair. Our `tools/permute.py setup` already produces `target.o`, and `tools/ee_cc.py` produces the candidate.
- decomp.me's ee-gcc 2.96 lacks our `ee_asm.py` preparation, so a scratch there isn't authoritative. Use it for sharing, not for verification.
- m2c `--reg-vars` and `--valid-syntax` are worth adding to drafts for register-heavy parks.
- coddog `match`/`submatch` would need either a `decomp.yaml` describing the XFF modules or an ELF from `tools/xff2.py to-elf` (unverified whether coddog accepts our layout).

## 3. Automating our hand-tuning patterns

The tricks recorded in memory and the handoff fall into a small set of discrete edits:
- an empty `__asm__ volatile("" ::: "memory")` or clobber-free barrier at a chosen statement;
- `register T x __asm__("$N")` pins, assigned right before use;
- declaration order and block scoping;
- statement order;
- `goto` loop forms and case order;
- stores through a union;
- moving a float parameter in a cast prototype;
- `-fno-strict-aliasing` per file (memory notes "Match tricks", "Clobber-free asm flushes CSE", "Union blocks load hoist", "Float arg position", "Pinned register reuse").

SK2 records the same family of controls for KMC GCC 2.7.2 (SK2 `DECOMPILATION_LEARNINGS.md` sections "Statement order", "Fixed-register locals", "Variable lifetime and scope").

There are three ways to automate them.

1. **PERM macros, exhaustively.**
   - `PERM_LINESWAP` permutes whole statement lines.
   - `PERM_GENERAL(a, b, ...)` picks among alternatives.
   - `PERM_ONCE` places a statement at exactly one of several marked spots, which is ideal for "where does the barrier go".
   - `PERM_INT` covers small constants (PERM `README.md` L45-66).
   - They are enumerated without repetition (PERM `src/perm/eval.py` L7-34).
   - The limit is our pre-parse asm encoding (section 1c). For pins and barriers this needs either a wrapper change, so that encoding skips text inside PERM macro arguments and upstream's `PERM_IGNORE` encoding handles it, or a test showing the current behavior is fine (unverified).
2. **A sweep driver.** A script generates N variants from a small spec, such as "barrier at each of statements 3-9" or "pin `$a2`/`$a3`/`$t0` on var x". It compiles them all in one WSL call with a loop around cc1, `ee_asm.py` and ee-as, then scores each with `tools/functions.py`'s `compare`.
   - It costs about 1 WSL launch per batch instead of per variant (section 5), and it scores with exactly the splice rule, avoiding the permuter's scorer and asm encoding.
   - Search spaces are small (tens to hundreds of variants), so exhaustive search beats random walk.
3. **Random passes, constrained.** Keep the permuter for its strength, register allocation at the end:
   - zero the semantics-breaking weights;
   - raise `perm_reorder_decls` and `perm_reorder_stmts` relative to `perm_temp_for_expr`, if the notes keep showing order fixes (judgment, not measured);
   - try `--keep-prob 0.2` to stay near the base;
   - try `--algorithm levenshtein`;
   - restart from the best output, as upstream advises.

**How it applies here.**
- Option 2 is the best fit. It reuses `tools/ee_cc.py`'s pipeline (`compile_and_assemble`) and `tools/functions.py` unchanged, needs no permuter changes, and counts diffs in the same units the handoff uses.
- Option 1 becomes usable after a ten-minute test of the `protect_inline_asm` interaction.
- Option 3 is mostly the settings changes in section 1.

## 4. LLM and agent-assisted matching

- **SK2 (N64, KMC GCC 2.7.2).**
  - `task-runner/config.yaml` runs `claude` per task, verifies with `./tools/build-and-verify.sh`, commits on success and runs `git reset --hard` on failure.
  - `task-runner/decompile-unmatched/task.yaml` picks candidates with `tools/score_functions.py --by-similarity`. It prompts with the function plus "several similar functions that have been matched", on Opus with a 3 h timeout.
  - Supporting tools:
    - `find_similar_functions.py` scores with 3-gram Jaccard plus Levenshtein over normalized instructions, plus control-flow and data-offset similarity (L277-406), and can use coddog output (L469);
    - `score_functions.py` is a difficulty model over instruction, branch, jump and label counts;
    - `promising_functions.py` ranks parked functions by best match percentage.
  - The repo keeps a compact `DECOMPILATION_LEARNINGS.md` of compiler behaviour, separate from work logs.
- **Echo** (Bi et al., arXiv:2609.18706, https://arxiv.org/abs/2609.18706).
  - A matching-decompilation system: a model proposes code plus compile configuration, each candidate is recompiled and scored for assembly similarity, and the mismatches are repaired by rule-based rewriting and then by neural and reasoning refinement.
  - It reports 2.43x more exact matches than the strongest baseline.
  - The abstract names no old compilers or game targets.
- **Decaf** (Shypula, Bastani, Schwartz, arXiv:2605.11501, https://arxiv.org/abs/2605.11501).
  - Uses compiler feedback plus search over neural decompiler outputs, raising decompilation rate on ExeBench Real -O2 from 26.0% to 83.9%.
  - The abstract gives no byte-match figures (the search snippet claiming byte-wise reporting is unverified).
- **LLM4Decompile** (Tan et al., arXiv:2403.05286) measures re-executability, not byte identity, so it is less relevant to matching.

**How it applies here.**
- Our coordinator and worker setup is already an agent loop. The pieces SK2 has that we lack:
  - (1) a similar-matched-function finder over `asm/xff/<MODULE>/text.s` against matched `src/xff/` files, to hand a worker the C of the nearest matched sibling (the texScaleClut/texScaleClutAlpha pair in the handoff is the pattern);
  - (2) a candidate ranker for `docs/unmatched.md` that combines parked diff counts with a size and branch score.
- The Echo-style "rule-based rewriting first" step is exactly the sweep driver in section 3.
- Our memory notes play the role of SK2's learnings file. Consolidating them into one tracked compiler-behaviour doc would let every worker load the same rules.

## 5. Throughput

**Measured here** (loaded machine, 16 cores, WSL2 kernel 6.18):

| Step | Time |
|---|---|
| `wsl -e true` | 236 / 288 / 330 ms |
| Windows Python startup | 214 ms |
| venv Python startup | 138 ms |

**Chain per candidate.**
- Git bash runs `compile.sh`, which `exec`s Windows Python on `tools/ee_cc.py` (it imports `try_compilers` and `ee_asm`).
- That makes one `wsl -e ... bash -c` call (`compile_and_assemble`), which runs `mktemp`, copies the source from `/mnt/d` over 9P, stages includes, runs cc1 through the private `ld-linux.so.2`, runs `python3 ee_asm.py` and ee-as, and copies the object back to `/mnt`.
- Then Windows Python runs `permute.py objdump`, which spawns `objdump.exe` (`tools/permute.py:190-199`, `342-348`).
- Estimated fixed overhead is 0.7-1.2 s before cc1 does any work (estimate from the measurements above, not profiled).

**Observed rates.**
- "permuter 30 min (168 iter, loaded box)" (about 0.09 it/s), "225 permuter iterations", "~700 iterations" (side-session notes; `docs/handoff.md`).
- Roughly 0.1-0.5 it/s per worker.
- `--show-timings` would split this precisely (PERM `src/main.py` L655-659).

**Microsoft guidance.** "For the fastest performance speed, store your files in the WSL file system if you are working in a Linux command line" (https://learn.microsoft.com/en-us/windows/wsl/filesystems, section "File storage and performance across file systems", source commit `7b28cc1e`). The repo already notes that old 32-bit tools fail on `/mnt` (CLAUDE.md, Toolchain).

**Options, cheapest first:**
1. **Measure.** Run `--show-timings` on one existing park.
2. **Run the whole permuter inside WSL.** Use Linux `python3` with `pycparser`, `toml` and `Levenshtein`. Put the work dir on ext4 (`~/permuter/<fn>`). `compile.sh` then calls cc1, `ee_asm.py` and ee-as directly, with no `wsl.exe`, Windows Python or 9P.
   - objdump needs a Linux binutils that knows `mips:5900`. asm-differ's `mipsee` arch already relies on stock objdump with `-m mips:5900` (ASMD `diff.py` L2964). Unverified for Ubuntu's `binutils-mips-linux-gnu` package.
   - Preprocessing (`cpp0`) is already in WSL.
3. **Persistent compile server.** One long-lived WSL process reads source on stdin or a socket and returns the object. This keeps the Windows-side permuter but removes the WSL launch and Python startup from every candidate.
4. **Cheaper compile input.** cc1 compiles the whole preprocessed TU for every candidate (PERM `src/candidate.py` L45-91). Trimming unused declarations from `base.c` (not other functions, see section 1) shortens each compile. Size of the gain is unverified.
5. **Parallelism.**
   - `-j` sets threads (PERM `src/main.py` L720-725). With three workers sharing 16 cores, `-j4`/`-j5` each is about the ceiling, and `--speed` can throttle.
   - The score cache already dedups identical sources (PERM `src/permuter.py` L199-221).
   - `-J` needs our own ee-gcc worker image (section 1).
6. **A native compiler.** decompme/compilers ships only a Linux `ee-gcc2.96.tar.xz`. old-gcc has no EE 2.96. A native Windows or 64-bit Linux rebuild from the GPL sources is possible in principle, but the sources for `2.96-ee-001003-1` and the build effort are unverified.

**How it applies here.** Option 2 changes only `tools/permute.py` (a `--wsl-native` mode that writes a Linux `compile.sh` and objdump command) and needs a Linux Python venv in WSL. Option 3 would also speed up `tools/try_compilers.py` and the sweep driver, which pay the same per-call WSL launch.

## Ranked recommendations

Status (2026-11-28): 1 and 2 landed in #4339, 3 in #4340 (in-process compile and objdump plus a persistent WSL server, about 3.9x the candidates per second on `AddSortObj`), 4 as `tools/sweep.py` and 6 as `tools/similar.py` (mnemonic similarity through difflib rather than n-grams plus Levenshtein). 5 found and fixed one bug: a register pin inside a `PERM_` macro was encoded together with the macro name (#4339).

| Rank | Recommendation | Effort | Expected gain | Tools touched |
|---|---|---|---|---|
| 1 | Filter the permuter's objdump to the target symbol (`--disassemble=<func_name>` read from `settings.toml`); verify on one multi-function park with `--debug`. | S | Scores that track real diffs on about half the parks; the permuter becomes usable where its baseline was "broken" | `tools/permute.py` (`objdump`) |
| 2 | Write `weight_overrides` in `setup` that set `perm_remove_var`, `perm_randomize_function_type`, `perm_randomize_external_type` and `perm_remove_ast` to 0. | S | Fewer semantically wrong "improvements"; less review time | `tools/permute.py` (`setup`) |
| 3 | Measure with `--show-timings`, then add a WSL-native permuter mode (Linux python3, ext4 work dir, direct cc1/ee_asm/ee-as/objdump). | M | Likely several times more iterations/s (estimate; overhead today is about 0.7-1.2 s per candidate) | `tools/permute.py`, `tools/ee_cc.py` (pipeline reuse) |
| 4 | A sweep driver for barriers, pins, statement/declaration order and union stores, compiling N variants per WSL call and scoring with `functions.compare`. | M | Exhaustive coverage of the recorded tricks at about 1 WSL launch per batch | new `tools/sweep.py`, `tools/ee_cc.py`, `tools/functions.py` |
| 5 | Test PERM macros with asm under `protect_inline_asm`; if broken, skip encoding inside PERM arguments and use `PERM_IGNORE`. | S | Exhaustive `PERM_ONCE`/`PERM_GENERAL` placement of barriers and pins inside the permuter | `tools/permute.py` (`protect_inline_asm`) |
| 6 | A similar-matched-function finder (n-gram plus Levenshtein over `text.s`, as in SK2) that feeds workers the closest matched C. | M | Faster first drafts for sibling functions | new tool, `tools/xff_tus.py` data, `src/xff/` |
| 7 | Run parks with `--algorithm levenshtein` and `--keep-prob 0.2-0.4`, and restart from the best output. | S | Less drift; better alignment on reorderings (unmeasured) | `tools/permute.py run` args only |
| 8 | A persistent WSL compile server shared by try_compilers, the sweep driver and the permuter. | M | Removes the WSL launch from every compile everywhere | `tools/ee_cc.py`, `tools/try_compilers.py` |
| 9 | asm-differ `-o -w -3` or objdiff watch on the `setup` object pair for interactive work. | S | Faster edit-diff loop than repeated `try_compilers --diff` | `tools/permute.py setup` outputs, docs only |
| 10 | Add m2c `--reg-vars`/`--valid-syntax` to drafts of register-heavy parks. | S | Drafts closer to final register usage | `tools/m2c.py` (pass-through, no change) |

## Unverified claims

- The ~28k and 16710 baselines come from whole-object scoring. This holds for multi-function files by construction of the scorer, but texScaleClut is single-function now, so its baseline may have another cause (for example relocation normalization). Check with `--debug`.
- ee-gcc 2.96 objects carry function `st_size`, so `--disassemble=sym` stops at the function's end.
- PERM macros that wrap `__asm__` or register pins break under `protect_inline_asm`.
- Ubuntu's `binutils-mips-linux-gnu` objdump accepts `-m mips:5900` and matches the PS2DEV output after `normalize_objdump`.
- The pah-docker worker image has only N64 compilers (README only).
- The size of the speedups from WSL-native runs, a compile server or context trimming. These are estimates from launch-time measurements, not profiles.
- Whether coddog can read our XFF layout.
- Whether source for a native rebuild of `2.96-ee-001003-1` is available.
