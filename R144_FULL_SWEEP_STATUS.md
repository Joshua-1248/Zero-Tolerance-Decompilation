# Zero Tolerance (Sega Genesis) — RE #6 R144 full sweep

**Not playable. The authentic original Genesis title/main menu is not displayed or navigable yet.** Native C project, not an emulator or static recompiler.

## R144 source-backed new integration

- Original main-menu graphics builder `$0C6520..$0C6684`, including `$01F84E` four ROM-to-RAM copies, five original `$001FC0` descriptor transfers, the 1200- and 2160-longword VDP bulk uploads, both `$01F7DA/$01F66C` indexed tile transfers, 14 `$01F810` sprite-table records, `$01F698/$01F6AA` scroll initialization, and both `$0C6AA4` font rows.
- Original `$002022..$002070` column/row tile name-table draw with original descriptor width/height, 128-byte row stride and additive index math.
- Original `$0C6934` and `$0C69B8` profile-text graphics for the five selectable Marines: ROM-backed strings, 2-row font table and both VDP display positions.
- Original `$0C6A16/$01F70A` 28×40 background tile-map draw, including original tile additive value and VDP row stride.
- Normal native executable startup now passes those real original routines, completing **22 native controller/startup callbacks** and stops explicitly at `$01F85E` (palette/animation transfer). Never substitutes a lookalike PC menu or fakes original Z80 readiness.
- New `scripts/recovery_r144_next_callback_audit.py` generated `reports/R144_NEXT_MENU_CALLBACK.json`: original `$01F85E..$01F937` has 69 recovered instructions, 3 direct calls, 12 branch sites. Dependencies include `$01F5FE` original VBlank/frame counter wait and `$01F648` VDP palette writes.

## Verification performed

- Clean GCC + Clang native Linux executable builds: PASS.
- Full ROM-backed native `make test`: PASS, including 48/48 original levels, movement, inventory, event/audio, ROM discovery and all retained raster/front-end tests.
- Direct **original retail 68000 versus native C** comparisons R144: **7 complete builder scenarios per compiler** and **32 follow-up graphics scenarios per compiler** (78 comparisons total). Every builder scenario matched **10,570 original VDP writes in exact event count and stream digest**, plus 128 copied RAM bytes and 10 bytes of graphics offsets. Tested sprite offset variants 0,1,255,511,512,1023,0xABCD. All 78 PASS.
- Original R143 differential tests (video-mode branches, palette transfer, VRAM init), R142 HUD/counter/VDP queue, R141 menu-selection, and R135 renderer scan: PASS on GCC + Clang.
- GCC and Clang AddressSanitizer + UBSan on integrated original main-menu path: PASS.
- Original R91 imported C/header files **55/55 byte-for-byte unchanged**.
- Developer reference is reconstructed privately from the exact R91 byte-by-byte listing and SHA-256 verified `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`; no retail cartridge bytes or developer-only Unicorn runtime in the release.

## Next unresolved original path

`$01F85E -> $01F870 ... $01F5FE/$01F648`: original frame-delayed palette state transition and VDP CRAM copying. Must reconstruct and verify rather than skipping. The original title presentation and menu navigation beyond that are still incomplete. Z80 music/sound synthesizer, actor AI/combat and complete first-person engine remain unfinished.

## How to verify privately

```bash
make clean && make -j8 all
make -j8 test ROM=/path/to/original/ZeroTolerance.bin
make test-original-r144 ROM=/path/to/original/ZeroTolerance.bin \
   UNICORN_INCLUDE=/path/to/unicorn/include UNICORN_LIBDIR=/path/to/unicorn/build
python3 scripts/recovery_r144_next_callback_audit.py \
   --asm /path/to/R91/asm/intro_vdp_shared_helpers_r55_decoded.asm
```
