# Zero Tolerance (Genesis, 1994) — RE #7 R158: the original game, running natively

**Branch:** `claude/zt-r158-renderer`, rooted at R157 `f8922a9`.
**Reference ROM:** retail, 2,097,152 bytes, SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. Not distributed.

## Summary

R157's provisional DDA view is no longer used. After the original character
selection, the executable now runs **the original game's own code**: the
`$102C` play routine (level start), the `$1442` main loop and the `$0AA2`
VBlank handler. These are reconstructed as native C. The result is the
original first-person renderer, the HUD, the actors and AI, pickups, weapons
and firing, the in-game map, and level progression. The screen is composed
from the VDP state that this code builds.

The work started on the P0 renderer and was checked against original-ROM
execution. The original renderer reads about 4 KB of level-start state
(RAM-resident sprite graphics, column tables and actor lists) that no earlier
revision built. The same verified technique was then extended to the level
start and the main loop, because the original renderer can't be shown
faithfully without the original game state.

## How the code was reconstructed

1. **Original-ROM reference execution, offline only.** `tools/reference_harness/zthar.c`
   drives an unmodified Genesis Plus GX core, linked from its object files.
   It captures RAM, registers and VDP state at chosen original PCs, traces
   writes and indirect calls, and takes screenshots. It is never linked into
   the port.
2. **Register-level C reconstruction.** `tools/m68k2c/m68k2c.py` follows the
   original control flow from the ROM disassembly (GNU objdump, 68000). It
   emits one C function per original entry point and one statement block per
   original instruction, each annotated with its ROM address and mnemonic.
   The statements use explicit 68000 semantics from `src/native_m68k_rt_r158.h`:
   X/N/Z/V/C flags, word/byte merges, shift/rotate edge cases, DIVS/DIVU
   overflow and zero-divide, big-endian RAM and odd-address faults.
   Computed JSR/JMP go through a private dispatcher over the reconstructed
   entry points. An unknown target is a reported fault and is never guessed.
   - `src/native_view_r158_gen.c`: `$B9A6` view renderer closure, 479 entry
     points. Used for presentation-only re-renders.
   - `src/native_game_r158_gen.c`: `$102C`/`$1442`/`$0AA2`/`$0BAC` closure,
     936 entry points, about 39k instruction blocks.
   - The generated files are committed source. The ROM supplies **data tables
     only** at run time, the same way R154 reads wall textures. The
     executables contain no instruction decoder, no fetch of ROM code, no JIT
     and no emulator.
   - This is a machine-generated, register-level reconstruction, not
     hand-structured C. It is reviewable (every block names its original
     instruction) and verified against the original, but it isn't idiomatic
     C. Hand-structuring individual routines can proceed incrementally, with
     the differential tests below as the safety net.
3. **Hardware boundary** (`src/native_game_r158.c`): VDP control/data/status
   and HV counter, with **DMA** (68000→VDP, VRAM fill, VRAM copy) added over
   the R140+ port decoder. Also the 3-button pad TH protocol, Z80 bus
   request/reset, and 8 KiB Z80 RAM.
4. **Pacing.** Original code accumulates an estimated 68000 cycle count:
   base timing per opcode plus register-count shifts, MOVEM transfers,
   untaken branches and DBcc expiry. DIVS/DIVU/MULS/MULU use representative
   costs. When virtual time crosses an NTSC frame (128,005 cycles), the
   original VBlank handler is entered at that instruction boundary. A 68000
   exception frame is pushed and RTE restores SR, and the SR interrupt mask is
   honoured. The game thread then parks, the host presents that VBlank and
   supplies the pad, and the game continues. The host supplies one VBlank per
   60 Hz period, so the **original loop's own CPU cost** decides how many
   VBlanks each pass takes, as on hardware. The original busy-waits on
   `$FF0000`/`$FF0002` therefore behave as the original's do.

## Findings about the original that correct R157 assumptions

* **No polygon scheduler.** The view is a 4-quadrant, dual-intercept **grid
  raycaster**: 65 rays from the angle table at `$9124`, `$BC90` per ray. A hit
  tile's face is then **projected as a whole wall segment** (`$C9A8`/`$CA04`
  endpoint transform, `$CA3A..$CCB2` near-plane clipping, `$CCB6..$CF2E`
  column stepping with a per-column occlusion word buffer at `$FFE126`).
  Columns are drawn by about 80 height-specific unrolled scalers (ROM table
  `$4392`, code `$4766..$7E9E`) through shading remap tables (`$FF0E9A`/`$FF0E9E`).
* Walls and actors are depth-sorted and drawn **back to front, interleaved**
  (`$1329A`, queues at `$FF10A2`). Actor sprites are drawn **in software into
  the raster** (blitter `$F104..$F6E6`, entry table `$F142`), not as VDP sprites.
* The **floor** is not dither and not untextured. A per-level banded gradient
  template column (`$FF6226`) is copied under every wall column (`$482E`/`$4CF2`
  families). The **ceiling** is palette index 0, so plane A shows through:
  the star field and sky, scrolled by angle and pitch at `$1470..$15E6`.
* The raster at `$FF3926` **is** VDP tile data: one byte is two 4-bit pixels,
  in 10-tile columns. The VBlank handler DMAs it to **VRAM `$0020`** (tiles
  1–320) in two halves on consecutive VBlanks, so an original 3D frame needs
  at least 2 VBlanks.
* **There is no 15 Hz cap.** `$15E8` waits for a single VBlank-counter change.
  Game logic advances once per loop pass with no delta time, so the pace is
  the original CPU load: about 25 passes per 120 VBlanks in Docking Bay 1.
  The native cycle model reproduces the original's pass count: 286 passes in
  1,500 VBlanks in the comparison run, the same as the original.
* The RNG at `$0A5C` (LCG, state `$FF0006`) is stirred 10,000 times from the
  HV counter during level start, so its value is genuinely timing-random on
  hardware.

## Verification (actual results in this environment)

| Test | Result |
|---|---|
| `make test ROM=…` (full inherited R157 suite) | **PASS**, exit 0, the same 93 PASS lines as the R157 baseline |
| `make test-r158-runtime` (ROM-free 68000 semantics, GCC+Clang) | **PASS** 44/44 |
| `make test-r158-differential` view renderer vs original-ROM execution | **PASS** 476 scenes, all 48 level selectors, random walking/turning/firing: full 10,240-byte raster byte-exact, GCC and Clang. The 4 captures that ended early are reported as skipped |
| Same, full work RAM after `$B9A6` | identical except IRQ-owned bytes (`$FF0000-3`, `$08CC-D`, `$2916-7`) and stack residue below SP |
| `make test-r158-game-ticks` game state vs original, from the `$0E10` state, no input | **PASS** 143 compared passes (286 total) over 1,500 VBlanks, GCC and Clang: raster identical every pass. RAM identical apart from VBlank-counter phase (±1) and the RNG seed |
| Compositor vs reference emulator video (6 gameplay scenes, 6 levels) | **0** structural pixel differences after the R158 sprite fix. Colour values within 17/255 (DAC level curve) |
| `make test-r158-x11` (normal launch → original intro → character select → native game; walk, turn, fire, F12 smooth toggle, Escape) | **PASS** `zt_pc` and `zt_pc_clang`. The run picked up the shotgun and fired |
| `make test-r156-x11` (inherited F12 timing/menu test; two expected strings updated for stage 2) | **PASS** both binaries |
| `make test-r158-sanitizers` (GCC ASan+UBSan, `-fno-sanitize-recover`, build of the real executable through the X11 gameplay test) | **PASS**: no reports through boot, intro, character select, native gameplay, walk, turn, fire, F12 and exit |
| ASan+UBSan builds of the tick and view differential runners | **PASS**: 143 game passes and 476 view scenes, no reports |
| `original_c/` | 59 files unchanged (`git diff f8922a9 -- original_c` empty). `UNCHANGED_R91_SOURCE_SHA256.txt`: 49/49 OK |

The differential and tick tests need private original-ROM captures. These are
ROM-derived and are not shipped. `tools/reference_harness/` regenerates them,
and without them the targets print `SKIP`.

## Files

New:
`src/native_m68k_rt_r158.h`, `src/native_view_r158_gen.{c,h}`,
`src/native_game_r158_gen.{c,h}`, `src/native_game_r158.{c,h}`,
`src/native_present_r158.{c,h}`, `tests/test_r158_m68k_rt.c`,
`tests/test_r158_view_differential.c`, `tests/test_r158_game_run.c`,
`tests/test_r158_game_ticks.py`, `tests/test_r158_game_x11.py`,
`tools/m68k2c/{m68k2c.py,rd.py,build_game_cfg.py,game_r158.json,view_r158.json,cycles68000.bin}`,
`tools/reference_harness/{zthar.c,make_captures.py,README.md}`.

Changed:
* `src/gui_x11.c`: at the original `$0E10` the port's RAM and VDP are
  snapshotted, and stage 2 runs the native original game. The R150–R153
  staging still runs as an informational cross-check. The provisional world
  proxy was removed from the live path.
* `src/native_menu_vdp.c`: per-scanline sprite resolution (link order,
  20 sprites and 320 pixels per line in H40, X=0 masking).
* `Makefile`: R158 objects at `-O1`, `-pthread`, and new targets.
* `tests/test_r156_timing_x11.py`: stage-2 window title and startup message.

The R154–R157 development renderer modules stay in place and keep passing
their tests. They are no longer on the live path.

## ROM addresses referenced

`$0AA2` VBlank, `$0BAC` HBlank, `$0BAE` CRAM upload, `$0E10`/`$0E14` play call
and return, `$102C` play/level start, `$1062` level selector read, `$1442` main
loop head, `$15E8` VBlank wait, `$16C8`/`$16D4` render call, `$1A34` VBlank
wait helper, `$0A5C` RNG, `$4392`/`$4766..$7E9E` column scalers, `$8124`
angle→direction table, `$9124` ray angle table, `$923A` tile property
handlers, `$AB0C..$AC62` actor descriptors, `$B9A6`/`$B9D2` view entry,
`$BC90..$C512` ray quadrants, `$C70E..$C97C` face handlers, `$C9A8..$CF2E`
projection, clipping and columns, `$D0C4`/`$D186`/`$D49A..$D73E` variants,
`$E420`, `$EDA0..$F6E6` actor sprite blitter, `$F142`, `$1131E..$113F4` wall
draw, `$1329A..$13420` depth-sorted painter, `$0C5Bxx` Z80 sound request API.

## Still provisional or missing

* **Timing accuracy** is bounded by the cycle model: no bus wait states, no
  DMA cycle stealing, and representative MUL/DIV costs. Pass counts matched
  in the measured scene; other scenes can be off by about one VBlank per pass.
* **Audio:** sound requests reach the modelled Z80 RAM ring, but no Z80/YM2612/PSG
  output is produced yet. The R16–R19 audio models aren't connected to this
  path yet.
* **After game over** the original returns to `$0E14`. The title/menu loop
  after that is not yet run natively, so the window closes with a message.
* **Indirect targets:** 535 entry points come from ROM tables, actor
  descriptors, immediate stores and randomized play across all 48 levels. An
  unseen actor-type routine would stop the game with an explicit fault message
  naming the PC. Extend `tools/m68k2c/game_r158.json` if that happens.
* **Smooth Presentation** re-renders the original view at an interpolated pose
  between the last two loop heads (one pass late, AVP style). The star field
  and sky (plane A) and the HUD still update once per original pass, so the
  sky steps during fast turns. Turn Smooth Presentation off for the exact
  original output.
* The host DAC curve is the project's existing linear 3-bit mapping, not
  measured hardware levels.
* HBlank interrupts (unused in gameplay; `R00=$04`) are not delivered.

## Distribution note

The generated sources carry each original instruction's mnemonic as a review
comment, which in effect embeds a disassembly listing. That's appropriate for
this private hand-off, like R91. For a public source release, regenerate with
`ZT_M68K2C_NO_ASM=1 python3 tools/m68k2c/m68k2c.py ...`. The code is identical;
only the comments are dropped.

## Not run here

* Clang sanitizer builds. GCC ASan+UBSan ran; Clang compiles and tests the
  normal builds.
* Real Genesis hardware captures. The reference is Genesis Plus GX, a
  cycle-approximate emulator, which is itself a model of the hardware.
