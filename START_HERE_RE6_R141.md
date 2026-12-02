# Zero Tolerance — RE #6 R141

**STATUS: original 1994 Genesis game, still NOT playable.** The authentic title/main menu is still not displayed by the native executable. Do not install this version expecting a playable PC game.

The exact 1994 retail ROM must be supplied privately. Put it beside `zt_pc` (GCC) or `zt_pc_clang` (Clang); normal launch auto-detects by SHA-256, enters the source-backed original startup and currently stops at the first unfinished original callback `$00079A`. `--play` is the separate developer-only movement diagnostic, NOT the original main menu.

## New R141 source

- `src/native_original_menu_selection.c` / `.h`: manually reconstructed original Motorola 68000 title-menu selection formatter and two-row font-tile writer (`$5755E`, `$575EE`, `$5761E`, `$57B5A`, `$57D2E`). Actual menu strings and glyph indices are read from the ROM; no substitute font or redesigned PC menu is used.
- `src/native_original_startup.c`: original `0x5755E` is now connected, allowing original startup to advance to `$00079A`. Its successor depends on the original VDP queue and Z80 readiness protocol; it has NOT been replaced with a speculative stub.
- `tests/test_native_menu_selection.c`: synthetic bounds/rollback/VDP checks.
- `tests/test_r141_original_68k.c`: compares native menu text behavior with original cartridge Motorola 68000 execution, including VDP write events, menu-text RAM, and D0/D1/D2/D7/A0/A1 state. Unicorn is *only a test dependency*; never part of the game executables.
- Expanded SMD DGX original-breakpoint watchlist for `$05755E` and `$00079A`.

## Verified this session

- The surviving R91 `asm/retail_byte_exact.asm` can be privately reconstructed as an exactly 2,097,152-byte byte stream with retail SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`; this reconstructed cartridge stays in a temporary directory and is NOT included in any R141 deliverable.
- Clean GCC and Clang Linux builds.
- The existing `make test` original-ROM suite passes, including all 48 real level maps, input/collision and event/sound transitions.
- All R130–R141 ROM-free native regression tests pass with both compilers.
- All original-ROM Unicorn differential tests from R59 through R135 pass with both GCC and Clang.
- The new R141 menu differential passes 120 scenarios per compiler, 240 total, including special upper-row messages, three worlds, four menu-index maxima, normal/completed branches, and exact 68000 register output for the modeled six registers.
- GCC and Clang ASan/UBSan checks pass for menu selection and startup.
- All 41 R91 imported C/header files remain byte-for-byte unchanged.

## Still unfinished

- Original `$00079A` VDP command queue flush, including Z80 driver readiness/handshake; original controller and link processing at `$000D36` / `$000804`; timing and main-menu event transitions.
- Full Genesis VDP plane/sprite compositor and host presentation, authentic menu input/audio, original gameplay scheduler, AI, firing/damage, and FM/PSG/DAC audio output.
- A complete executable that actually shows and operates the original title/main menu or a playable game is NOT yet available.

## Build and tests

```sh
make -j8 all
make -j8 test-native-raster
make -j8 test ROM=/path/to/your/original/Zero\ Tolerance.bin
```

Original-68000 reference tests additionally require a separately built Unicorn **development-only** library. To run the new menu test:

```sh
make test-original-r141-menu ROM=/path/to/your/original/Zero\ Tolerance.bin \
    UNICORN_INCLUDE=/path/to/unicorn/include UNICORN_LIBDIR=/path/to/unicorn/build
```

The original ROM, debugger executable, Unicorn emulator library, Ghidra, and GNU M68K disassembler are NOT bundled into the native game executables.
