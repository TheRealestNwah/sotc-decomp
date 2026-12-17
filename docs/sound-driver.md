# Sound driver

The game plays sound through its own program on the I/O processor,
`SG2IOPM1.IRX` (the Sound driver), commanded by the `Sg2*` Game code in
KERNEL. The Native port gets a working C version of that driver feeding an
SPU2-style voice mixer that outputs through SDL3
([ADR 0012](adr/0012-audio-via-a-working-port-of-the-sound-driver.md)).

This page is the inventory of the driver and the plan for porting it. It
describes behaviour and layouts in our own words; no driver bytes or
disassembly are committed. The tools below read the driver from the owner's
Disc image when they need it.

## What the driver is

`SG2IOPM1.IRX` sits in the Disc image's root (27,661 bytes). KERNEL loads it
after `MODULES\LIBSD.IRX`, Sony's low-level SPU2 library, whose routines it
calls. It's an ordinary IRX: an ELF of type `0xFF80` for the R3000, module
name `sg2iop_driver`, version 1.0, with its code, read-only data, data and
bss all loaded from offset 0 and relocated at load time.

| Section | Size | Contents |
| --- | ---: | --- |
| `.text` | 0x4680 | 61 functions (0x4540 bytes) and four import stub tables |
| `.rodata` | 0x510 | Module name, two channel constants, the pitch table, one jump table |
| `.data` | 0xB0 | Module info, the default thread priority, the command table |
| `.bss` | 0xA4C0 | Queues, state tables, the RPC receive buffer, stream staging |

It was compiled without optimisation (every variable lives in the stack
frame), so control flow and data flow are easy to read from the binary. It
imports only:

- `libsd` 1.5: `sceSdInit`, `sceSdSetParam`, `sceSdGetParam`,
  `sceSdSetSwitch`, `sceSdSetAddr`, `sceSdGetAddr`, `sceSdSetCoreAttr`,
  `sceSdVoiceTrans`, `sceSdBlockTrans`, `sceSdVoiceTransStatus`,
  `sceSdBlockTransStatus`, `sceSdSetEffectAttr`, `sceSdSetTransIntrHandler`;
- `sifcmd`: `sceSifInitRpc`, `sceSifRegisterRpc`, `sceSifSetRpcQueue`,
  `sceSifRpcLoop`;
- `sysclib`: `memcpy`, `memset`, `strtol`;
- `thbase`: `CreateThread`, `StartThread`, `GetThreadId`, `SleepThread`,
  `WakeupThread`, `DelayThread`.

No interrupt handlers of its own, no timers, no file I/O and no direct
hardware access: everything reaches the SPU2 through `libsd`.

**The driver is thin.** The sequencer, MIDI handling, voice allocation,
envelopes over time, LFOs, portamento and bank parsing are all EE Game code
(`Sg2Sep*`, `Sg2Smfp*`, `Sg2Mod*`, `Sg2Slot*`, `Sg2Vab*`), already matched C
that the Native port compiles. Each tick, `Sg2SlotTickProc` turns the slot
state into register-level commands (volume, pitch, ADSR, key on and off) and
the driver writes them to the SPU2. Its own logic is limited to the pitch
calculation, the deferred effect changes, voice transfers, and the two
streaming engines.

## Threads and timing

- **Start** (`argv[1]`, if numeric, is the RPC thread priority; default 32):
  initialises SIF RPC and starts the RPC thread.
- **RPC thread** (priority P): clears the queues and effect state, starts the
  transfer thread, registers RPC server `0x11223344` with a 0x2000-byte
  receive buffer, and serves requests.
- **Transfer thread** (priority P+1, so it runs only when the RPC thread
  waits): sleeps, and each wakeup takes one entry off a 64-entry queue and
  performs it with blocking `libsd` calls: voice data to or from SPU2 memory
  (`sceSdVoiceTrans` on DMA channel 1 followed by a waiting
  `sceSdVoiceTransStatus`), an effect change that clears the reverb work area
  (`sceSdSetEffectAttr`), or a stream block upload.

EE side, `Sg2RemoteInit` binds to the server and registers
`Sg2RemoteTickProc` as tick procedure 4. Every tick it sends all commands
queued since the last tick in one call and receives the 0x190-byte status
block. On the IOP that request runs completely before the transfer thread
gets to run, so the status block always describes the state before this
call's transfers.

## Command interface

One RPC call (function 0) carries `n` commands of 16 bytes,
`{command, arg1, arg2, arg3}` (EE queue: `Sg2RemoteSend`, 512 entries, see
`src/xff/KERNEL/sg2remote.c`). The driver appends them to its own 512-entry
ring and then runs, in order:

1. every queued command through a 36-entry table;
2. builds the status block (below);
3. the ADPCM stream monitor;
4. one step of the ADPCM stream request queue.

Voice numbers in commands run 0 to 47: core `v / 24`, voice `v % 24`. Masks
come as two words, core 0 and core 1, one bit per voice.

| Cmd | Sent by (EE) | Driver action |
| ---: | --- | --- |
| 0x00 | - | nothing |
| 0x01 | `Sg2SlotTickProc` | voice volume L = arg2, R = arg3; a negative value is stored as `0x7FFF + v` (the phase-inverted range, one short of the exact negation) |
| 0x02 | `Sg2SlotSetAdsr` | voice ADSR1 = arg2, ADSR2 = arg3 |
| 0x03 | `Sg2SlotSetSsa` | voice start address = arg2 |
| 0x04 | `Sg2SlotTickProc` | voice pitch from a note: see "Pitch" |
| 0x05 | `func_00023DD0`, `Sg2ChipSetDigitalOutputMode` | arg1 0: noise clock of core `arg2 / 24` = arg3; arg1 1: S/PDIF output mode = arg2 |
| 0x06 | `Sg2DspSetMasterVolume` | master volume of core arg1, L = arg2, R = arg3 |
| 0x07 | `Sg2SlotTickProc` | key on, masks arg2/arg3 |
| 0x08 | `Sg2SlotTickProc` | key off, masks arg2/arg3 |
| 0x09 | `Sg2DspEffectSetSwitch` | reverb send L and R (`VMIXEL`, `VMIXER`), masks arg2/arg3 |
| 0x0A | `Sg2SlotTickProc` | noise on, masks arg2/arg3 |
| 0x0B | `Sg2DspEffectChange` | effect end address of core arg1 = arg2 |
| 0x0C | `Sg2DspEffectChange` | effect mode of core arg1 = arg2, applied at once |
| 0x0D | `Sg2DspEffectChange` | effect mode of core arg1 = arg2 with a work-area clear, deferred to the transfer thread |
| 0x0E | `Sg2DspEffectChange` | effect depth L/R of core arg1 (stored for the next mode change) |
| 0x0F | `Sg2DspEffectChange` | effect delay (stored) |
| 0x10 | `Sg2DspEffectChange` | effect feedback (stored) |
| 0x11 | `Sg2ChipInit`, `Sg2ChipInitHot` | arg1 0: `sceSdInit(0)`, then zero master, effect-return and input volumes of both cores; arg1 1: `sceSdInit(1)`. Either way, enable effects on both cores |
| 0x12 | - | remove the channel 1 transfer handler |
| 0x13 | `Sg2DmaTransVoice` (through `Sg2RemoteSendDmaCom`) | voice transfer IOP to SPU2: IOP address arg1, SPU2 address arg2, size arg3 (transfer thread) |
| 0x14 | - | voice transfer SPU2 to IOP (transfer thread) |
| 0x15 | - | effect return volume of core arg1, L = arg2, R = arg3 |
| 0x16 | `Sg2StAdpcmInit` | ADPCM streams: clear all state and queues |
| 0x17 | `Sg2StAdpcmQuit` | nothing |
| 0x18 | `Sg2StAdpcmOpen` | open an ADPCM stream voice (packed parameters, see below) |
| 0x19 | `Sg2StAdpcmClose` | close a stream voice: drop its queued requests, clear its state |
| 0x1A | `Sg2StAdpcmSetVolume` | volume of every voice in the masks, L = arg3 >> 16, R = arg3 & 0xFFFF |
| 0x1B | `Sg2StAdpcmSetPitch` | pitch of every voice in the masks = (arg3 << 12) / 48000 (arg3 in Hz) |
| 0x1C | `Sg2StAdpcmPlay` | queue a first-half upload per voice in the masks, then a key on |
| 0x1D | `Sg2StAdpcmStop` | queue a key off for the masks |
| 0x1E | `Sg2StPcmInit` | PCM stream: zero its buffer, mute core 0 input, send one block of silence |
| 0x1F | `Sg2StPcmQuit` | PCM stream: remove the handler, mute the input, stop the transfer |
| 0x20 | `Sg2StPcmStart` | PCM stream from IOP ring arg1 of arg2 bytes: prime, set input volume, start the looping block transfer |
| 0x21 | `Sg2StPcmStop` | PCM stream: remove the handler, mute the input, stop the transfer |
| 0x22 | `Sg2StPcmSetVolume` | PCM stream input volume L = arg1, R = arg2 (kept for the next start) |
| 0x23 | `Sg2StPcmSetEffect` | arg1 0: both cores' mixer routing without the input in the reverb; arg1 1: with it |

Commands 0x00, 0x12, 0x14 and 0x15 have no sender in the Game modules.

### Status block

The reply is 0x190 bytes; the EE reads it through `Sg2RemoteGet*`.

| Offset | Contents | EE reader |
| ---: | --- | --- |
| 0x000 | 48 words: each voice's current envelope level (`ENVX`) | `Sg2RemoteGetSlotReleaseLv` |
| 0x0C0 | 48 words: each ADPCM stream voice's position in its IOP ring | `Sg2RemoteGetAdpStmAdr` |
| 0x180 | PCM stream read offset in its IOP ring | `Sg2RemoteGetPcmStmTransOffset` |
| 0x184 | voice transfer busy: 1 from the call that queues a transfer until the call after it finished | `Sg2RemoteTickProc` (`busy`) |
| 0x188 | two words never written by the driver (always 0) | `Sg2RemoteGetDspChangeStatus` |

`Sg2RemoteSendDmaCom` relies on the busy word: it sends a queued transfer
only when the previous one has reported done.

### Pitch (command 0x04)

arg2 packs the sample's base note (bits 24-31), the played note (16-23), a
signed fine tune (8-15) and the pitch bend (0-7, centre 0x40); arg3 the bend
range (24-31) and a 4.12 pitch scale (0-15). The driver indexes a 608-entry
table of 1/16-semitone steps (entry 208 is 0x1000, one octave is 192 entries)
with the semitone offset, fine tune and bend, shifts by octaves, converts
from 44.1 kHz to the SPU2's 48 kHz (`* 441 / 480`) and applies the scale.
Two table entries break the otherwise monotonic curve (indices 64 and 172);
the port keeps them, since the game's pitch depends on them.

### Effects

The driver keeps one `sceSdEffectAttr` per core. Commands 0x0E to 0x10 only
store depth, delay and feedback; 0x0C applies the stored attributes with
`sceSdSetEffectAttr`. 0x0D sets the clear flag (0x100) on the mode unless the
stored mode already equals the new one, and the transfer thread applies it:
it saves the master volume, zeroes the master and effect-return volumes,
adds 0x200 to the mode (clear through DMA channel 1), applies, and restores
only the master volume. The flags stay in the stored mode, so a later 0x0C
or 0x0D with the same mode value behaves differently from the first.

## Data formats

The driver never parses the game's sound files. What it moves:

- **SPU2 ADPCM**: 16-byte blocks of 28 samples (a shift/filter byte, a flag
  byte with loop end, loop and loop start bits, then 14 bytes of 4-bit
  samples). Bank bodies (`Sg2VabBdOpen`) are uploaded whole with command
  0x13; the bank header (magic `SShd`, parsed by `func_0002D5A8` and
  `vab_get_seseq`) stays on the EE.
- **ADPCM streams** (`Sg2StAdpcm*`, `Sg2ExStAdpcm*`): the EE streams disc
  sectors into an IOP ring. Each 2048-byte sector holds a slice for every
  voice of the stream (`2048 / interleave` bytes each). Command 0x18 packs
  the voice (8 bits), the interleave count (8), the SPU2 buffer size
  (`arg1 & 0xFF00`), the SPU2 buffer address (24), the IOP ring length (24)
  and the IOP ring address (24) across its three words. The SPU2 buffer is
  two halves played in a loop; the monitor reads each voice's `NAX` and,
  when the voice has moved into the other half, queues an upload of the next
  half-buffer: it gathers the voice's slices into a staging buffer, sets the
  first block's flags to loop (second half) or loop + loop start (first
  half) and the last block's to loop + loop end (second half) or loop (first
  half), and transfers it on channel 1. When the upload has finished, the
  voice's ring position advances by half a buffer times the interleave
  count, modulo the ring length, and is reported in the status block.
- **PCM stream** (`Sg2StPcm*`): 16-bit stereo PCM in an IOP ring, played
  through core 0's sound data input with a looping block transfer on DMA
  channel 0 over a 0x800-byte double buffer (0x400 bytes, 256 stereo frames,
  per half). The transfer-complete handler copies the next 0x400 bytes of the
  ring into the half that the transfer status names, and advances the read offset (0x800 on
  the first call). The offset goes to the status block.

## SPU2 features the port needs

From the `libsd` calls above:

- 48 voices on two cores: ADPCM decoding with loop flags, start and loop
  addresses, pitch (with interpolation), ADSR envelopes with `ENVX`
  readback, `NAX` readback, voice volumes (fixed; the driver never writes
  sweep modes), key on and off, noise (with each core's noise clock);
- reverb per core: `sceSdSetEffectAttr` modes with depth, delay and
  feedback, the effect end address, per-voice sends (`VMIXEL`/`VMIXER`; the
  dry mixes keep `sceSdInit`'s defaults), work-area clearing;
- mixer routing (`MMIX`), master volume, effect return and sound-input
  volumes, core 0's output feeding core 1;
- the sound data input on core 0 fed by a looping block transfer (`AutoDMA`)
  with a completion callback;
- voice transfers to and from SPU2 memory (2 MB).

Not used: pitch modulation, IRQs and the IRQ address, sweep volumes,
`sceSdProcBatch`, the external input on core 0.

## How the port works (ADR 0012)

The port runs the driver's logic as C, not the driver on an interpreter:

- **Driver** (`port/sound/`): the command handlers, status block, transfer
  queue and both streaming engines as plain C, with the same queues and the
  same order of `libsd` calls. Threads become ordinary calls: an RPC call runs
  the request, then the transfer queue drains, matching the IOP's priorities.
- **`libsd` replacement**: the 13 routines the driver imports, implemented
  over the SPU2 model rather than hardware registers
  ([ADR 0011](adr/0011-replace-sdk-routines-not-hardware.md)).
- **SPU2 voice mixer**: SPU2 memory, 48 voices, envelopes, reverb, the sound
  data input and the core chain, producing 48 kHz stereo PCM.
- **Output**: SDL3 audio, only in the `SOTC_PORT_SDL` build.
- **IOP memory**: the addresses in commands (bank bodies, stream rings) are
  IOP addresses. The port gives the driver a 2 MB IOP memory, which the
  port's SIF replacement fills when the Game code sends data to the IOP.

The driver carries its constants and its pitch table as C source, the same
way the matched Game code carries its data; nothing is read from the driver
at run time.

### Checking it

The driver has no matching standard, so it is checked against the original
the way the VU1 translations were ([vu1-microprograms.md](vu1-microprograms.md)):

- a small R3000 interpreter runs the owner's `SG2IOPM1.IRX` (read from the
  Disc image) with the imports answered by the same `libsd` interface and a
  recording of every call;
- the C driver and the interpreted driver get the same command streams,
  scripted and random, and their `libsd` call sequences, status blocks and
  IOP memory writes must be identical;
- the local test skips when the Disc image is missing; CI tests use
  hand-computed expectations on synthetic data only.

The SPU2 mixer has no original code to compare with: its tests use
hand-computed ADPCM blocks, envelopes and mixes, and later Reference runs
([ADR 0016](adr/0016-verify-the-port-with-reference-runs.md)) and recordings
from PCSX2.

The oracle is in `port/sound/`: `iop_cpu.c` (the interpreter), `irx.c`
(loads an IRX, applies its relocations, turns each import stub into a
`syscall` the host answers) and `sg2_ref.c` (the driver with its imports:
libsd calls go to an `sd_ops` table, `sd.h`; threads run cooperatively in
priority order; blocking calls return at once). `test_sg2_ref` checks it
against the commands above, worked out by hand.

The driver in C is `port/sound/sg2drv.c`. It keeps the original's queues and
their order: an RPC call runs its commands, builds the status block, then
the ADPCM stream monitor and one request, and the transfer thread's queued
jobs last (the RPC thread outranks it). `test_sg2drv` runs the same
hand-worked scenario on it as `test_sg2_ref` does on the original (in CI),
then, with the Disc image, 40,000 random RPC calls on both side by side:
every `libsd` call, status block and PCM buffer after the transfer
interrupts must be identical. Half of the calls mix every command, the other
half hammer the ADPCM stream commands on a few voices, so stream requests
queue up and get cancelled. Each of the driver's quirks below was checked to
make that comparison fail when it is changed.

The SPU2 model is `port/sound/spu2.c`. Its voice rules are the
PlayStation SPU's, which each SPU2 core repeats at 48 kHz, as psx-spx
documents them ("Sound Processing Unit"): ADPCM decoding (five filters,
shifts 13-15 acting as 9), the pitch counter (capped at 0x4000) with the
4-point Gaussian interpolation table, the ADSR envelope's step and counter
rules, loop start/end/repeat flags with `ENDX`, and the noise generator.
Each core then sums its voices into dry and effect sends, adds its sound
data input (`BVOL`) and, on core 1, core 0's output (`AVOL`), gates the
three sources with `MMIX` (bits per source, wet and dry, left and right)
and applies its master volume. Sums are clamped to 16 bits at each stage.
`test_spu2` checks it on hand-computed blocks, envelopes, noise sequences
and mixes.

The reverb is psx-spx's formula (same and different side reflections, a
four-tap comb, two all-pass filters, saturating stores, products divided by
0x8000) on each core's work area from `ESA` to `EEA`, one step per two
output samples. The effect sends (voices, input and, on core 1, core 0's
output, each through its wet `MMIX` gate) are filtered down to that rate
with psx-spx's 39-tap half-band filter, and the output is zero-stuffed and
filtered back up with the same filter at double gain, then scaled by
`EVOL` and added to the dry mix before the master volume. Work-area writes
follow the core's effect enable (`ATTR` bit 7); reads always happen.

`port/sound/sd_spu2.c` is `libsd` over the model: the 13 routines as an
`sd_ops` table writing the model's registers. `sceSdInit`'s defaults,
the address encodings (byte addresses to 16-byte-aligned words; `EEA`
keeps only its top bits) and the block transfer bookkeeping follow ps2sdk's
open-source `libsd`, which reimplements Sony's:

- voice transfers copy whole 64-byte DMA blocks at once and are complete
  when the call returns;
- a block transfer feeds core 0's sound data input in 0x400-byte chunks
  (256 left samples, then 256 right) through the SPU2's two-chunk input
  buffer; a chunk moves in when there is room and plays over 256 samples.
  A looping transfer toggles between its halves (bit 24 of the status) and
  raises the transfer interrupt after each one, calling the driver's
  handler from inside `spu2_render`; a one-shot transfer interrupts once
  and closes the input's dry `MMIX` gates, as ps2sdk's does;
- `sceSdSetEffectAttr` loads one of ten reverb presets (ps2sdk's tables,
  which are byte for byte those in the game's `LIBSD.IRX`, checked
  locally), places the work area below `EEA`, sets `EVOL` from the depth
  and, for echo and delay, derives the delay addresses and feedback; with
  the clear flag (0x100) it zeroes the previous mode's area (when effects
  were on) and the new one, in 1 KB voice transfers whose odd remainder
  gets a single 64-byte transfer, as ps2sdk's does. 0x200, the driver's
  "clear through channel 1", changes nothing observable;
- a busy channel answers -0xD2, the code the driver waits on;
- `NAX` reads as the word holding the sample playing (the header is
  word 0 of a block).

Where it simplifies: stopping a block transfer also drops the queued input,
and the transfer interrupt runs on the thread that renders audio, so the
wiring step has to serialise it with RPC calls. A block transfer started
while the input buffer is full waits for playback; the driver's wait loops
(as in the original) then rely on audio being rendered meanwhile.
`test_sd_spu2` checks the mapping, the defaults and the transfers by hand,
then runs the C driver over the layer and the model: an ADPCM voice from
upload to key off, and the PCM stream from start to stop, sample for
sample.

Output is `port/sound/sound_out.c`, in the `SOTC_PORT_SDL` build only: an
SDL3 audio stream on the default playback device at the SPU2's own 48 kHz
16-bit stereo, which renders the model from SDL's audio thread whenever the
device wants samples. The SPU2's transfer interrupts, and so the driver's
PCM stream handler, run on that thread; `sound_out_lock` holds rendering
off around anything else that touches the model, the layer or the driver.
`test_sound_out` checks on SDL's dummy audio driver that samples are pulled
and that the lock stops them. `tools/soundcheck.c` plays a synthetic
ADPCM sine as a C major arpeggio through the C driver, the layer, the model
and SDL, with the hall reverb (`--dry` without), to check the chain by ear.

### Order of work

1. This inventory.
2. The R3000 interpreter and IRX loader, with `libsd` call recording, as the
   oracle.
3. The driver in C, checked call for call against the oracle.
4. The SPU2 model: ADPCM decoding, envelopes, pitch and interpolation,
   volumes and mixing, then reverb and the sound data input, with
   `libsd` on top.
5. SDL3 audio output.
6. Wiring to the port's SIF replacement once Game code runs on the port.
   The server side is done: `port/sdk/sdk_sg2.c` registers the driver as
   RPC server `0x11223344` on the SDK adapters' SIF layer, over the shared IOP
   memory, with optional lock callbacks for `sound_out_lock`
   (docs/sdk-adapters.md). `port/sdk/sdk_sg2_sdl.c` (SDL build) starts it
   next to the SPU2 model and the SDL output, locking calls against the audio
   thread; nothing is needed per frame. `test_sdk_sg2_sdl` checks it on SDL's
   dummy audio driver. Left: the port's main program calling it, once there is
   one that runs Game code (M3).

## Odd behaviour to keep

- Negative voice volumes become `0x7FFF + v`, one below the exact
  phase-inverted value.
- Effect mode flags 0x100 and 0x200 stay in the stored mode after a clear
  (see "Effects"). The driver zeroes the effect-return volume before a
  clear and does not restore it; `sceSdSetEffectAttr` sets it from the
  stored depth.
- Two pitch table entries are out of sequence (see "Pitch").
- The status words at 0x188 are never written.
- The ADPCM stream request queue handles at most one request per RPC call,
  and none while a stream upload is in flight.
- Closing an ADPCM stream voice cancels its queued requests by its voice
  number within the core (0-23), not the driver's number (0-47): closing
  voice 30 cancels voice 6's uploads, and voice 6's queued key on.
- Cancelling a voice's queued stream key on clears only its bit in the
  core 0 mask, shifted by the voice number modulo 32: key off of voice 33
  drops voice 1's queued key on.

## Where the port differs

Only where the original fails or reads memory it does not own; no game data
reaches these.

- Pitch table indices outside the table (extreme bends or fine tunes) read
  the driver's other data in the original; the port clamps them to the
  table.
- Opening a stream on voices 48 and up writes past the stream table in the
  original; the port only makes the `libsd` calls.
- Playing or keying on a stream voice that is not open divides by its zero
  interleave count: the original stops with a divide exception, the port
  copies nothing.
- IOP addresses outside the 2 MB IOP memory are ignored rather than read.
