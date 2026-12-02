# Zero Tolerance RE #6 R138 — Normal-startup blocker and original menu VDP staging

## User-reported executable behaviour: diagnosis

On normal launch with a validated cartridge the previous R137 binary loaded the
first debug map (`world=0`, `level=0`) and printed `STATUS: native asset/level
initialization vertical slice; NOT playable.` Then it exited with code 0.
This was the old R100/R136 diagnostic `main()` code, not the original main menu.
ROM autodetection and SHA-256 checks were successful; the ROM filename and
path were not the problem.

## Actual change in R138

* Normal zero-flag launch now enters the **original recovered R91 startup-menu
  function** (`zt44_startup_menu`, `0x002CEC`) through a strict callback bridge.
  The exact first missing original callback, `0x001A34`, stops startup and the
  executable reports that block with a **nonzero exit status 7** instead of
  falsely claiming to have started a game. This is an intentional failure until
  that original routine and its successors are reconstructed.
* Diagnostic level initialization is still available with `--debug-init` or
  the existing `--world`, `--level`, `--dump-grid`, `--gui`, `--play` options.
  `--play` is a movement/raster development view, **not gameplay**.
* `src/native_menu_vdp.[ch]` provides host-native storage and decoded access
  for the original Sega Genesis VDP register/data port calls needed by the
  recovered R43/R44 menu asset transfer routines (VRAM 64KiB, CRAM 128B,
  VSRAM 80B; command and auto-increment handling). Native bus routes VDP
  port writes/read-data through this component. A preliminary Mode-5 plane-A
  4bpp tile/CRAM decode is included for future source-backed UI composition.
  It is not currently a full frame renderer.
* Preserved all 41 original manually reconstructed R91 source/header files
  byte-for-byte. No retail ROM or cartridge artwork distributed.
* No Genesis CPU emulation or static recompilation is linked into the native
  executable. The VDP compatibility presentation layer translates original
  tile/palette commands into native memory; it is not a playable console.

## Verified here

* GCC / Clang clean builds: PASS.
* New R138 VDP command, register, VRAM/CRAM/VSRAM, native pixel decode tests:
  PASS on both compilers and under ASan/UBSan.
* Original startup first-missing-callback guard: PASS on both compilers and
  under ASan/UBSan.
* Original frontend R137 tests, ROM-discovery CLI tests, previous renderer
  and movement tests: PASS.
* R91 source integrity: 41/41 files exact byte matches.
* Original-ROM in-game graphics and timing comparisons: NOT RUN. The private
  retail ROM is not present in this analysis container.

## Still missing — real front end

Original `0x001A34` and subsequent startup callbacks, timing/synchronization,
VDP DMA, scroll/window/sprites/palette effects, title/logo presentation,
Z80/PSG/YM2612 music and sound, New Game/Options menu transitions and original
world/gameplay frame scheduler are not complete. A bare normal launch therefore
still does **not** display the cartridge main menu. Do not claim R138 fixes
that; it fixes misleading success and prepares authentic graphics data handling.

## Usage

Place the exact 1994 retail 2 MiB ROM beside either executable. The original
unmodified SHA-256 is `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

```
./zt_pc                        # attempt authentic original startup; reports missing original callback
./zt_pc_clang
./zt_pc --debug-init            # prior native level/map initializer only
./zt_pc --play                  # original movement diagnostic, NOT playable game
```

Do not replace the original menu with any host-created lookalike. The only
acceptable end target is the actual cartridge title/menu sequence and the
original New Game / Options behaviour.
