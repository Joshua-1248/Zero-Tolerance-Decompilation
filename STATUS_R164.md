# Zero Tolerance RE #7 R164 status: complete original program, original audio

Base: `da6bdc3` (R163 Quick Turn). Branch: `claude/zt-r164-audio-frontend`.
Linux builds: `build/zt_pc` (GCC) and `build/zt_pc_clang` (Clang). Supply
your own retail ROM. No ROM, ROM capture or reference trace is distributed.

## What changed

### 1. The complete original program runs natively, from the reset vector

A normal launch no longer uses the R148–R163 staged native intro/character
path with its `$0E10` hand-off. It runs the register-level C reconstruction of
the **whole original 68000 program** from `$000200`: legal screen, SEGA,
Accolade, Technopop, the title scroll with the original **START / OPTIONS**
menu, the original **OPTIONS** screen (password, players, music, voice, sound
test), the attract cutscene, briefing, character dossier, map, gameplay, game
over and back. Nothing in the frontend is invented: every screen is drawn by
the original code through the native VDP model.

* `tools/m68k2c/discover.py` (new) scans the ROM for every 32-bit value that
  points at valid, terminating 68000 code. The scan found 1,918 entry
  candidates. They are added as *optional* entries: if one does not translate,
  it is dropped and reported, never forced (153 were misaligned data). This
  independently finds computed targets that randomized play never reached.
  One such target is `$0117C4`, the Bridge actor callback that R160 had added
  by hand.
* `tools/m68k2c/m68k2c.py` changes:
  * `hook_at` host hooks at labels. `$1442` is the original main-loop head,
    observed for ticks, poses and R161 pacing, instead of R158's
    return-at-loop-head. `$DBE2` holds the Modern motion hook, which was
    previously hard-coded.
  * USP moves.
  * Continuation entries for the `moveal (sp),An; jsr (An)` coroutine idiom.
* `tools/m68k2c/game_r164.json` covers 2,528 functions and 50,502
  instructions.
* `ZT_R163_STAGED_FRONTEND=1` still selects the old staged path, for
  regression only. The R148–R163 X11 tests now pin it.

### 2. Audio: the original Z80 sound driver and native YM2612 / PSG / DAC

* **Z80 driver as register-level C, not emulated.** `tools/z80tc/` (new)
  translates the original Zero Tolerance Z80 driver (ROM `$058F78..$05A803`,
  uploaded by the original 68000 code at `$0C5C30`) and the Genesis Z80 init
  stub into `src/native_z80_r164_gen.c`, the same way m68k2c treats the 68000
  code.
  * Every original instruction is one labelled C block with its T-states,
    inside a re-entrant function that runs to a time target.
  * The code was found from the reset/INT roots plus 1,618 PCs observed
    executing in reference runs.
  * Self-modifying code is reconstructed. Opcode sites (`$02B7`, `$02B8`,
    `$02C4`, `$02C5`, `$02CF`, `$0302`) dispatch at run time over
    pre-translated variants. Two rewritten index displacements (`$15FB`,
    `$1618`) are read from RAM at run time. A scan of every Z80 write in all
    reference traces found no other code writes.
  * The Z80 program is identified when the 68000 releases Z80 reset, by
    comparing its RAM with the ROM. There is no opcode fetch and no
    interpreter.
* **Timing.** Everything runs on the Genesis master clock:
  * Z80 = 68000 × 7/15. The Z80 INT is held for one line at each VBlank.
    The `$8000` bank window costs +3 T and is backed by the 68000 ROM/RAM.
  * The Z80 is brought up to the 68000's time whenever the 68000 touches
    something they share (bus request, reset, Z80 RAM, YM), and at each
    VBlank.
  * The 68000's position inside a frame is its share of the active frame
    budget, so the opt-in R161 stabilisation never changes pitch or tempo.
* **Chip models** (`src/native_sound_chips_r164.c`, written for this project
  from the documented chip behaviour):
  * YM2612: 6 channels × 4 operators, all 8 algorithms, feedback, envelope
    generator, SSG-EG, LFO AM/PM, channel 3 special mode, DAC on channel 6,
    9-bit output truncation, pan.
  * Timers A/B and status are evaluated at the exact access time, including
    the busy flag (bit 7) after data writes. The original driver paces DAC
    playback by polling Timer A, and its register writes wait on busy.
  * SN76489 PSG: 3 tones and noise with the Sega LFSR taps.
* **Output** (`src/native_audio_r164.c`):
  * Writes are applied at the exact YM sample (53,267 Hz). The PSG is
    averaged per YM sample.
  * A light low-pass and a DC blocker follow, then the result is resampled
    to 48 kHz stereo.
  * ALSA is loaded with `dlopen` at run time; with no device, the game runs
    silently. Device selection: `ZT_AUDIO_DEVICE`.
  * A ±0.5% rate steer keeps about 60 ms of latency even though the host
    presents VBlanks at exactly 60.000 Hz.
  * `ZT_AUDIO_WAV=file.wav` captures headless. `ZT_Z80_TRACE=file` logs the
    Z80's YM/PSG writes with T-state timestamps.
* **F12 → Audio volume**: Left/Right sets the level, Enter mutes. The setting
  is stored in `zt_audio.cfg` and is presentation only.

### 3. Quick Turn view fix

When there was no other turn input, the original only rebuilds the
`$0E00/$0E02` direction vectors at `$DC84..$DC94`. The `$DC78 BEQ` depends on
the smoothed turn amount. As a result, Quick Turn changed the angle that the
raycast uses but not the vectors that wall/actor projection uses, so the view
kept the old facing.

The Modern Quick Turn now performs exactly the original `$DC84` lookup (ROM
`$8124 + 4*angle`). `test_r163_quick_turn_game` now requires all of these:

* the vectors match the ROM table;
* the VDP view raster changes by more than 2,000 bytes;
* the raster equals `render(pose)`;
* the exact and the Smooth viewports both change.

It fails on the R163 code and passes now.

### 4. Crouch + damage crash

There is still no positive reproduction. This round's evidence:

* No fault in 32 runs × 6,000 VBlanks from the private `$0E10` capture with
  Modern crouch held while firing and moving.
* No fault in 48 runs × 9,000 VBlanks through the **full original boot
  path**. These used both Modern crouch and random Original-scheme pad input
  (A+Down crouch, fire, movement), with enemy contact.
* The headless and X11 runs that fire while crouched (A+Down) show no fault.

Two R164 changes remove the most likely causes:

* The default path no longer uses the staged native hand-off. That hand-off
  was the one place where level RAM was prepared by host code instead of the
  original.
* Whole-ROM entry discovery adds computed targets that play testing had not
  reached.

The native fault report (`zt_native_fault.txt`) remains enabled and now also
records the boot mode, gameplay flag and Z80 driver state. Damage handling is
unchanged.

## Verification (this machine; GCC and Clang)

| check | result |
|---|---|
| Z80 YM/PSG write stream, native vs reference (power-on, 600 VBlanks: SEGA/Accolade/Technopop music) | **3,496 / 3,496 writes identical** in value and order. 3,378 of 3,495 inter-write intervals are within 8 Z80 T. The rest are at command boundaries, where 68000 timing decides. The stream starts 3.8 frames early (68000 boot cycle estimate) |
| Native boot WAV vs reference audio, same 600 VBlanks | envelope correlation **0.996**; level ratio 1.09 |
| Native chip models fed the reference gameplay write stream (DAC effects, 72 s) | 20 audible seconds: mean 1/3-octave band distance **0.37 dB**, worst 0.90 dB, band correlation 0.93–1.00 |
| DAC effect in native gameplay | 177 samples per frame (identical to the reference); 2,765 of 3,073 sample bytes align with the reference stream |
| `make test-r164-chips` (ROM-free: FM pitch/peak/pan/9-bit, release, DAC, Timer A, PSG tone/noise, busy flag, pipeline rate; GCC, Clang, ASan+UBSan) | **PASS** |
| `make test-r164-audio ROM=… R164_AUDIO_REF=…` | **PASS** (both compilers) |
| `make test-r164-x11 ROM=…`: intro → title menu → OPTIONS → Sound Test → Exit → START → gameplay → walk / fire / crouch-fire → quit; WAV + ALSA `null` device | **PASS** `zt_pc` and `zt_pc_clang`; driver identified, 0 Z80 faults, ~105k YM writes, 56 s non-silent of 59 s |
| `make test ROM=…` | **PASS**, exit 0 |
| `make test-r158-differential` / `test-r158-game-ticks` / `test-r160-modern-game` / `test-r161-game` / `test-r163-quickturn-game` | **PASS** (142 scenes byte-exact; 143 passes; Modern; pacing; Quick Turn) |
| Native boot → gameplay, 6,000 VBlanks headless | no 68000 or Z80 fault, no unsupported I/O; 1.7 s wall time (audio and Z80 included) |

The reference captures come from the offline harness in
`tools/reference_harness/` (see "R164 audio captures"). It is never linked
into the port.

## Known limits

* The 68000 cycle model is an estimate. Sound commands can be issued up to
  about a frame away from the original's timing, so musical events can shift
  by a frame. The Z80's own timing is cycle-counted per instruction.
* YM2612 LFO phase modulation is a close approximation of the chip's table,
  in cents. The music tested does not use it audibly.
* The YM2612 "ladder" DAC distortion of model-1 consoles is not modelled;
  output is clean, like a model-2.
* The post-game-over flow is now the original code. It has only been tested
  as far as the boot path exercises it.
* Native audio output is ALSA only. PulseAudio/PipeWire systems use ALSA's
  default device through their ALSA plugins.
* ChatGPT's `REFERENCE_UNTESTED_AUDIO_WIP/native_audio_r165.*` was not used;
  this implementation replaces it.
