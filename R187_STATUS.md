# Zero Tolerance (Sega Genesis) — RE #8, R187

## Ancestry and scope

- **Parent:** R186 (`b4f341e`).
- **Focus:** original Sega Genesis Mode-5 sprite X=0 masking across scanline boundaries, in the **native VDP adapter**.
- Original reconstructed 68000/Z80 source (`original_c/`, generated `native_game_r158_gen.c`, `native_view_r158_gen.c`, `native_z80_r164_gen.c`) was **not modified**.
- Existing PC enhancements and options (including Smooth Presentation and experimental Window-Resolution 3D) were retained.

## R186 discrepancy

The shared sprite-line function initialized `seen_nonzero_x` to zero on every new scanline. On actual Genesis VDP hardware, if the previous scanline consumes all its sprite tile-fetch slots **and the last sprite tile comes from a sprite whose raw X is nonzero**, the X=0 masking condition can carry into the first sprite read on the following line. A leading X=0 sprite can therefore suppress subsequent sprite pixels even without an earlier nonzero-X sprite **on that same line**.

Kabuto's hardware notes explicitly document the prior-scanline dependency (observed in H40). Genesis Plus GX also carries its `spr_ovr` flag across sprite render-line calls when the tile/pixel budget is exhausted.

## R187 implementation

- Added a single-byte per-scanline X=0 mask carry to the native VDP state for CPU-time sprite status scanning.
- Continued the mask state through consecutive visible scanlines. It is not reset merely because a new line starts.
- Cleared the carry if a line ends normally, if it is completely blanked, or at the next synthetic frame start.
- Preserved the existing 64/80 linked-SAT iteration limits, 16/20 on-line sprite count limits, and 256/320 sprite-pixel budgets.
- Applied the same line logic to normal low-/high-priority sprite passes and the shadow/highlight renderer; each frame renderer uses an independent read-only local mask latch, avoiding mutation of the VDP simulation during presentation.
- Removed no existing enhancements or game-system behavior.

**Accuracy boundary:** This remains a scanline-level model, **not** a tile-fetch bus-slot emulator. True VDP masking depends on fetch ordering, dummy slots, X=0 transitions and timing; some midscanline/fetch-edge behavior and any interframe carry cannot be claimed as cycle-exact. The same mask rule is applied to H32, but the detailed cross-line hardware observation in Kabuto's notes was for H40; the implementation and H32 tests validate consistent modeled behavior, not independent H32 hardware captures.

## Reproducible tests

- New `make test-r187-sprite-mask` builds and runs the GCC and Clang tests.
- Synthetic SAT layout creates an entire first 8-line span that fills **every** H32/H40 sprite tile budget slot. A leading X=0 sprite on the next line must mask two overlapping later sprites. Removing one 32px-wide budget entry makes those sprites visible again.
- Both normal rendering and CPU-time sprite status are tested; sprite-collision status is correctly suppressed when masked. Cases include H32/H40, Interlace Mode 2, and shadow/highlight.
- Confirmed that the new test **fails on the R186 native VDP source** and passes on R187.
- Both compilers passed `-O2 -Wall -Wextra -Werror -pedantic`, plus AddressSanitizer + UndefinedBehaviorSanitizer builds of the new test.
- Inherited ROM-independent R178–R186 sprite/SAT/render tests and R160–R177 menu, VDP ports, DMA, original 68000 I/O, raster, audio chips, cheats, presentation, and window-3D regressions passed under GCC and Clang (selected make targets, not the ROM-required aggregate `make test`).
- Both complete Linux executable targets `make -j2 all` rebuilt successfully using verified unchanged original/game-generated object files recovered from R185's matching source; the updated VDP native adapter was freshly compiled and linked.

## Hardware source references

- Kabuto, *SEGA Mega Drive / Genesis hardware notes*, `Sprite phase 3`: https://plutiedev.com/mirror/kabuto-hardware-notes
- Genesis Plus GX, `core/vdp_render.c`, `render_obj_m5()` / `render_obj_m5_im2()`: https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_render.c

These references were studied; third-party emulator implementation code has not been copied.

## Remaining fidelity gaps

- Original level-4 68000 interrupt handler and dispatch are not yet reconstructed.
- VDP FIFO slot timing, DMA CPU stalls, mid-scanline register/VRAM fetch behavior, and exact sprite fetch/cache timing remain incomplete.
- Retail-ROM differential testing and hardware capture validation were unavailable here. **This is not a verified 1:1 complete port.**

No ROM is included in this source or either binary.
