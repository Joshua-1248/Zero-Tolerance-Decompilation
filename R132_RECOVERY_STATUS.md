# Zero Tolerance (Sega Genesis) — RE #6 R132 native-C continuation

**Source-backed development revision. NOT a playable PC game.** No retail ROM,
cartridge graphics, audio, music, or proprietary 1994 ROM bytes are included.
The native game never embeds or calls a Motorola 68000 emulator, a static
recompilation system, or a Z80 interpreter. The recovered original 68000
instruction listings and metadata are used as behavior references.

## What R132 implements

1. **Original upper raster dispatch `$D6C8–$D6DD`.**
   `src/native_raster_r59_dispatch.[ch]` accepts the validated 1–80 row height
   computed by R131, models the original MOVEM A0/A5 stack save, NEG/ADD/LSL
   word arithmetic, and resolves the historical dispatch address from the
   original 81-entry `$4622` table. It stops immediately before the original
   JSR at `$D6DE` and never treats a 68000 PC as a native function pointer.
2. **Original lower raster path `$D6E4–$D71B`.** The same module reconstructs
   signed 16-bit arithmetic right shift (negative round-down), wrapping word
   subtraction, zero/negative skip branches, `80`-row clipping, original
   A0/A5 offsets, MOVEM save, and original dispatch table index. It stops at
   `$D716` before original callback execution, or `$D71C` when no drawing is
   needed. The caller must supply genuine post-upper-callback D0/D3 state;
   this function makes no unsupported assumptions about unknown callback
   register effects.
3. **Original `$4766–$48A6` byte-raster copy.**
   `src/native_raster_r59_copy.[ch]` directly translates the verified 80-pair
   `MOVE.B (A5)+,(A0)` / `ADDQ.W #4,A0` unrolled original routine. The
   `$4622` table has 81 entries: entry `i` points at `$4766 + 4*i`, with the
   last entry pointing to the `$48A6` RTS and performing no copy. Starting at
   entry `80-height` copies `height` rows. The native routine copies 0–80 rows
   with one-byte source and four-byte destination stride, preserving original
   forward memory ordering even on overlapping buffers. It checks full buffer
   extents before any mutation and never reads ROM or hardware memory itself.
4. **Integration:** Both new native modules are built and linked into both
   existing Linux development executables. Other C code and the existing
   runtime route remain unchanged. No fabricated framebuffer, callback or game
   main loop was added, and the existing X11 window is still a diagnostic map
   inspector, NOT the game's first-person viewport.

## Sources of original behavior

- R91 `asm/raster_vertical_clip_r59_decoded.asm` ($D6C8..$D71B)
- R91 `asm/renderer_unrolled_byte_prefix_r65_decoded.asm` ($4766+)
- R91 `asm/palette_byte_expand_r63_decoded.asm` ($48A6 RTS)
- R91 `analysis/r84_raster_vertical_table.csv` (81 complete original table
  entries, from `$4622` to `$4762`, all verified 81/81 against R132 mapping)

## Tests actually run in RE #6 R132

- Clean GCC + Clang Linux `make all`: PASS (strict `-Werror -pedantic`).
- ROM-free R132 standalone/unit testing, per compiler: 65,616 upper dispatch,
  69,712 lower dispatch, 8,100 copy/alias/bounds cases (143,428 cases/compiler;
  **286,856 across GCC and Clang**).
- All retained ROM-free R130/R131 tests: PASS (65,671 R130 slope and 136,560
  R131 span+advance per compiler). **691,318 total ROM-free test cases across
  R130–R132 with both compilers**; these are NOT original-ROM differential tests.
- GCC and Clang new-module ASan+UBSan: PASS for all 143,428 new cases/compiler.
- R132 original-retail-ROM differential harness: GCC+Clang strict syntax PASS;
  **actual Unicorn/original-code differential NOT RUN** because the verified
  retail ROM is not available in this workspace. This is an explicit test gap.
- The original table metadata audit script: PASS 81/81 matches.
- Original R91 imported .c and .h files: 34/34 SHA-256 identical to original
  R91 files, with NO modifications.
- Both native ELF binaries link no Unicorn, MAME or BlastEm library.

## Build and verification

```
make clean
make -j8 all test-native-raster
```

To verify the 81-entry original metadata table with separately available R91
source (no ROM necessary):

```
python3 tests/check_r132_original_table.py \
  /path/to/R91/analysis/r84_raster_vertical_table.csv
```

To run the real ROM differential harness on the user's OWN exact 2 MiB retail
cartridge image (correct 68000 CPU model selected explicitly):

```
make test-original-unicorn \
  ROM=/private/path/to/ZeroTolerance.rom \
  UNICORN_INCLUDE=/path/to/unicorn/include \
  UNICORN_LIBDIR=/path/to/unicorn/build
```

Expected original retail SHA-256:
`02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.
No ROM is included or uploaded with these source releases.

## Outstanding blockers

The original callback's stack/return integration into real game state, the
remaining first-person raster drawing and frame/VDP presentation, player
weapons and damage, actor spawn/AI, full gameplay scheduler, and real Z80/
YM2612/PSG audio are not complete. The previously identified 22 indirect-
control sites still have no verified original-runtime witnesses. R132 is a
verified narrow native renderer increment, not a playable release.
