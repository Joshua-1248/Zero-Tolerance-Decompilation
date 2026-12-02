# RE #18 R525 — BZT source relocation and shared backdrop resampling

Shared implementation is always the highest priority. One engine, not parallel campaign or multiplayer implementations. All new BZT-specific production C/header code goes into `src/bzt/`. Shared engine logic remains in the common source. The old `beyond_zero_tolerance/` directory is research and documentation only.

## Changes
- All 27 existing BZT production files (14 C, 13 headers) moved from `beyond_zero_tolerance/source/` to `src/bzt/`; the old source directory has been removed. The 26 other BZT files remain byte-identical; the renderer adapter is the only substantive BZT source change. Updated 45 live path consumers initially, plus renderer regression script link commands. Historical status reports remain historical.
- Removed BZT's separate backdrop scale sampling loop. Its bounded ROM/output bus view now invokes existing `original_c/screen_scale_entry_r62.c` via `zt_r62_screen_vertical_scale`. BZT validates scale and ROM span before invoking the shared routine and commits only successful output. The retail R143 mode helper already uses the same R62 routine. The separate register-level generated retail gameplay/presentation scale bodies are not yet consolidated into R62; do not treat this as complete renderer migration.
- ROM audit: retail $D494..$D5CD and BZT $DCB8..$DDF1 are each 314 bytes, 294 bytes identical at matching offsets with ten changed address operand words. Both original ROM hashes verified.
- `make check-bzt-layout` checks named BZT production files and live source/test references, as well as Makefile coverage. This is a structural guard, not proof that semantic duplicate implementations are absent.

## Validation
- Both production executables rebuilt with GCC and Clang; unchanged generated engine objects reused from R524. Both report R525. Four campaign menu dump frames are byte-identical to the corresponding R524 frames.
- Both actual ROMs: R524 dispatcher test passed 32768 retail + 32768 July complete dispatcher-state comparisons and 4096 close-range spans per compiler; cross-ROM column test passed 10368 comparisons against each cartridge and 2048 normal BZT wall spans per compiler.
- Full R519 regression script passed on GCC and Clang: 2600 mode/scale comparisons, 12288 camera-prefix comparisons, 2032 first-ray seeds, 2603 guard rejections, 32768 projection cases, 16384 wall-face cases, 130048 ray fixtures, 33 floors, 99 full RAM comparisons, 101376 persistent-map cell mappings, 84480 quick-turn samples, native melee and bot navigation/ammo priorities, live sound options and live multiplayer death/respawn. All five BZT character starts retain first-wall raster FNV1a 0d49e4dc.
- New sanitizer build attempt exceeded the tool execution limit; not counted as a pass. Older historical scripts have updated paths but were not all independently rerun.

## Remaining limitations
BZT still stops at $D756; it is not playable. BZT audio remains silent. Shared renderer orchestration, campaign initialization, frontend/frame execution and gameplay loop require integration. June prototype unavailable; Underground untouched. Functional regression checks are not cycle-exact hardware validation.

## Reproduce
`make -j4 all` and `make check-bzt-layout`. Export `ZT_ROM` and `BZT_3M` pointing to your two original cartridge images. Run `bash verification/r524/run_dispatch.sh`, `bash verification/r521/run_cross_rom.sh`, `bash verification/r519/run_tests.sh`. See `verification/r525/` for actual logs and relocation manifest.
