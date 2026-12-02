# Zero Tolerance (Sega Genesis) — RE #6 / R145 full native-bootstrap sweep

**The game is NOT playable. The original power-on title/menu and New Game/Options flow are not yet running.**
R145's first native host-rendered cartridge image is the **Marine character-selection** screen (with a DECEASED overlay in the sampled RAM state), *not the power-on title screen*. No lookalike menus or invented gameplay were substituted.

## What is genuinely new in R145

1. **Exact original $01F85E palette transition in native C.** The transition restores the original `$01F648` 16-color VDP CRAM block transfer and `$01F5FE` VBlank wait cadence. The original palette source is at `$FF0776`; its staging RAM is at **`$FF06F6`**. An early incorrect staging address was caught and corrected by direct original-M68000 comparisons. The original return path intentionally leaves VDP colors at the last uploaded step when the staging buffer first equals its target. Do not "fix" that behavior without retail evidence.
2. **Original saved-A1 menu callback restored.** Cartridge code `$0017FC` initializes A1 to `$013298` (a literal `RTS`). The R43 indirect callback is now dispatched to that original no-op address rather than an unresolved placeholder. This advances startup to the **original controller sample routine `$000804`**.
3. **Native host Genesis-VDP image renderer.** Original, cartridge-derived VDP VRAM/CRAM/VSRAM/registers are composed into a desktop RGBA image. Current supported subset: Mode-5 4-bit patterns, flipped tiles, palette banks, background, A/B planes, basic priority, linked sprite data, full and per-line horizontal scrolling and full-plane vertical scrolling. This is an original-data host adapter, **not a full/cycle-accurate VDP replacement**; window-plane composition, shadow/highlight, mid-frame VDP changes, exact sprite overflow/collision and DMA timing are not certified.
4. **Optional native X11 2× preview and PPM export:** `--preview-menu` opens a read-only snapshot window; `--dump-menu-frame /path/out.ppm` saves 320×224 cartridge-derived screen pixels. Both operate *after* authentic controller graphics staging stops at its next unimplemented routine; they do not pretend to be an interactive title/menu. The 2× X11 window is **presentation upscaling**, NOT an increase in the game's internal 3D resolution.
5. Kept R133 executable-directory auto-detection by exact 2 MiB ROM SHA-256; both native Linux GCC and Clang game binaries have no Unicorn dependency and do not include the retail ROM.

## Verified in this sweep

- Clean GCC and Clang Linux builds and full ROM-backed `make test` suite: **PASS**, including 48/48 retail levels, original RAM/player movement, inventory, tile/audio events, original raster regressions, ROM lookup, title graphics branch, and new native VDP/CRAM tests.
- New R145 **direct original Motorola 68000 vs native-C differential test**: **6 synthetic palette cases × 2 compilers = 12 PASS**. Compared complete original VDP command/write streams, frame counts, and `$FF06F6..$FF0775` RAM transition state using the exact retail ROM as private developer input. The 68000 CPU interpreter is only a testing tool.
- Retained R141–R144 original-68000 differential tests: **PASS** in both compilers.
- R145 new C tests: GCC and Clang both pass; AddressSanitizer and UndefinedBehaviorSanitizer pass in both compilers.
- R145 native X11 snapshot: opened and closed via WM_DELETE_WINDOW on a virtual display, both native pixel dump and prior original-ROM graphics path exercised.
- All **55 imported original R91 C/header files are byte-for-byte unchanged** relative to R144.
- Original reference SHA-256: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`; no ROM or ROM-derived assets in the release ZIP.

## State after R145

- Original `$29DA`/`$C6362` graphics/character-selection path: now visible in the host VDP preview, but stops at `$000804` (Genesis input sampling); no interactive menu yet.
- This **is not** the cartridge's power-on title/Options entry path. Boot and title routing needs to be reconstructed from its original execution before normal launch can be considered correct.
- The `--play` mode remains a separate development-only movement/map/raster harness. Weapons, actor simulation, original first-person scene generation, audio synthesis, campaign scheduling and complete gameplay remain unfinished.
- The R145 host VDP compositor is a usable separation seam for future original and high-resolution rendering backends. Actual higher **internal 3D resolution** is a future enhancement; 2× scaling of this snapshot is not it.

## Running on Linux (with user's own cartridge)

Keep the original verified 2 MiB ROM beside `zt_pc` or `zt_pc_clang` (arbitrary filename).

```
./zt_pc --preview-menu
./zt_pc --dump-menu-frame my_vdp_snapshot.ppm
./zt_pc --rom /path/to/ZeroTolerance.bin --preview-menu
```

Close the preview with Escape, Q, or the window-manager close button.

For reproducible tests:

```
make clean && make -j8 all
make -j8 test ROM=/path/to/original.bin
make test-r145
make test-original-r145 ROM=/path/to/original.bin \
    UNICORN_INCLUDE=/path/to/unicorn/include UNICORN_LIBDIR=/path/to/unicorn/build
```

## Next practical priorities (bootstrap like the early AVP native port)

1. Restore **actual cartridge power-on title and New Game/Options** entry/state routing (not jump directly to character selection).
2. Implement original `$000804` controller polling / `$0C5C12` and `$0C5C26` dependency seams using native host input, then the original `$0C683C` / `$0C6896` selection redraw callbacks.
3. Connect the verified original world/map/player systems to a native scene generator, preserving source-authored camera, wall, sprites and combat calculations; build actor/weapon/scheduler functionality without inventing mechanics.
4. Make original-resolution and **true internal high-resolution** rendering switchable after the world renderer is producing correctly, then verify against original Genesis reference frames.

No emulated or statically recompiled cartridge code executes inside the shipped native game. The offline 68000 differential tests are developer-only.
