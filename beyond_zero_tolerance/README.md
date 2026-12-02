# R525 source layout

The active cartridge-specific source is now `../src/bzt/`. This directory is research/documentation only, not a separate engine. Earlier revision descriptions below are historical.

# Beyond Zero Tolerance — native port foundation (R505)

The original Zero Tolerance decompilation remains the reference for reuse, not an interchangeable executable layout. This directory contains separately named native Beyond code and ROM relocation research. The original code in `src/original_c/`, `src/native_game_r158_gen.*`, `src/native_view_r158_gen.*`, `src/native_z80_r164_gen.c`, `src/native_z80_r164.h`, the host adapters and the complete R504 source are retained in the parent tree. The identical Z80 programs are deliberately shared rather than duplicated; the BZT-specific loading and fingerprint logic is here.

## ROM profiles

- Preferred prototype for this port: the 3 MiB `Beyond Zero Tolerance (Prototype).bin` supplied by the user, SHA-256 `8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0`. Its build date is not established by this audit.
- Alternate research target: 2 MiB June 23, 1995 prototype, SHA-256 `1e7edd0cd1273e15eeb7054cd95c3413f1ff4b5db2472343c390d433328eb762`.
- Both headers say ZERO TOLERANCE and use the same product code as each other. Identity is by full SHA-256 and size, never filename or header title. The retail ROM hash remains unchanged.
- No ROM is distributed. When both BZT images are present, auto-discovery prefers the 3 MiB image; explicit `--rom` can select either.

## Native implementation

`../src/bzt/bzt_native.c`: exact ROM identification, controller probe, RNG, VDP register-table extraction; `../src/bzt/bzt_backported.c`: three register-only relocated native C entry points, including original flags, cycles, and stack updates; `../src/bzt/bzt_audio.c`: exact program-load validation and reuse of the reconstructed Z80 driver and initialization stub. These are development interfaces, not a complete runtime. BZT sound-command producer, sample addresses, level data, RAM and actor layouts, native 68000 boot, frontend, rendering, gameplay and campaign transitions remain unverified or unimplemented.

`research/compare_roms.py` compares the generated 68000 entry records with both BZT binaries. A unique byte span does not prove that an entry is callable, that its callers match, or that its embedded ROM-data references still point to the correct objects. `m68k_relocation_candidates.tsv` is a research queue, NOT a list of validated backports. `verified_spans.tsv` documents specifically checked full code/data spans. `retail_source_reference.tsv` indexes the retained decompilation sources by hash. Do not use the retail multiplayer code with a BZT ROM until its world/actor/player layout and native transactions are verified.

## Reproduce

From project root, with three user-supplied ROMs:

```
python3 beyond_zero_tolerance/research/compare_roms.py "$ZT_ROM" "$BZT_3M" "$BZT_JUNE"
for CC in gcc clang; do
  $CC -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r505_beyond.c tests/r505_retail_leaf_reference.c src/bzt/bzt_native.c src/bzt/bzt_map.c src/bzt/bzt_backported.c src/rom_discovery.c src/original_c/controller_r3.c src/original_c/boot_stage2.c -lcrypto -o build/test_r505_beyond_$CC
  build/test_r505_beyond_$CC "$ZT_ROM" "$BZT_3M" "$BZT_JUNE"
  $CC -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r505_beyond_audio.c src/bzt/bzt_native.c src/bzt/bzt_map.c src/bzt/bzt_audio.c src/rom_discovery.c build/${CC}_native_z80_r164_gen.o -lcrypto -o build/test_r505_beyond_audio_$CC
  build/test_r505_beyond_audio_$CC "$ZT_ROM" "$BZT_3M" "$BZT_JUNE"
done
xvfb-run -a python3 tests/test_r505_campaign_x11.py build/zt_pc "$ZT_ROM" "$BZT_3M"
```

## Next milestone

Recover the changed reset continuation and BZT VDP initialization, enumerate BZT's own direct and indirect call graph, map work-RAM/actor fields, reconstruct BZT title/menu/level loader with native tests, then bring forward proven shared gameplay routines. Backport enhancements only after native gameplay works; never treat a retail-only address table as BZT authority. Underground intentionally has no selector entry yet.

## R506 update

`../src/bzt/bzt_startup.c` reconstructs the post-reset bus operations through `$A1C` and the initial VBlank prefix. `../src/bzt/bzt_map.c` reconstructs the region loader prefix, selected-floor spawn and camera state, and the map-only window-copy suffix. Seven region headers, 57 floors and 84,810 packed cells verified with instruction-operand-derived C reference tests. The earlier R505 status above is historical. To reproduce the new tests:

```
mkdir -p build
for CC in gcc clang; do
  $CC -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r506_beyond.c src/bzt/bzt_native.c src/bzt/bzt_map.c src/bzt/bzt_startup.c src/bzt/bzt_sound_init.c src/rom_discovery.c src/original_c/controller_r3.c src/original_c/boot_stage2.c src/native_menu_vdp.c -lcrypto -o build/test_r506_beyond_$CC
  build/test_r506_beyond_$CC "$BZT_3M" "$BZT_JUNE"
done
```

The next original boot call is the 68000 sound initializer, not the Z80 program (already matched in R505). The main frontend entry is `$DAE` in both profiles. No integrated gameplay or title screen yet. See `../R506_STATUS.md`.

## R507 update

`../src/bzt/bzt_sound_init.c` reconstructs the cold 68000 sound initialization and native command queue. `bzt_startup_to_frontend` stops at the original frontend entry `$DAE`, with a functional bus fixture, not a complete integrated runtime. See `../R507_STATUS.md`. Reproduce after `make -j2 all`:

```sh
for CC in gcc clang; do
  $CC -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r507_beyond_sound.c src/bzt/bzt_{native,map,startup,sound_init,audio}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/boot_stage2.c src/original_c/controller_r3.c build/${CC}_native_z80_r164_gen.o -lcrypto -o build/test_r507_sound_$CC
  build/test_r507_sound_$CC "$BZT_3M" "$BZT_JUNE"
done
```

The reproduction command uses Bash brace expansion. Full sound dispatch, frontend graphics, actor initialization and gameplay remain outstanding.

## R508 update

`../src/bzt/bzt_sound_dispatch.c` implements the original general sound dispatcher and pending flush. `../src/bzt/bzt_frontend_graphics.c` reconstructs the 3 MiB byte-pair decompressor, both native menu tile-transfer paths, initial menu plane layout and palette staging. The two prototypes' font and main menu tile payloads are byte-identical after unpacking. The isolated menu setup stops immediately before the original fade routine. The frontend prefix and menu setup are separate verified boundaries, not a continuous running frontend. See `../R508_STATUS.md`, `research/R508_FRONTEND_GRAPHICS.md` and `../verification/r508/run_tests.sh`. Beyond selection remains diagnostic-only.

## R509 update

`../src/bzt/bzt_frontend_menu.c` backports the palette fade entry family, post-fade palette transfer, two-row tile glyph rendering, SAT cursor and main-menu input/confirmation logic. Both profiles pass native bus-level fixtures. See `../R509_STATUS.md`, `research/R509_MENU.md` and `../verification/r509/run_tests.sh`. No continuous frontend or gameplay yet.

## R510 update

`../src/bzt/bzt_frontend_runtime.c/.h` and `../src/bzt/bzt_frontend_x11.c` connect the reconstructed startup, menu graphics, fade, original input and sound-command routines into the first live Beyond native menu. Both prototypes are supported. No retail gameplay runtime is entered. Opening sequence is explicitly bypassed, both menu actions stop at native confirmation, and audible audio is not established. See `../R510_STATUS.md` and `research/R510_LIVE_MENU.md`.

## R511 update

Nine VDP/palette/tile/memory operations and eight ray-grid steps in `../src/bzt/bzt_render_leaves.c/.h`, using archived relocation evidence and a per-span SHA-256 gate. Native CPU/RAM/bus differential tests pass using retail-span fixtures for both profiles; genuine prototype ROM tests were unavailable. Not wired into gameplay. See `../R511_STATUS.md`.
