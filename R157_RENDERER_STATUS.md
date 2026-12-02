# Zero Tolerance (Sega Genesis) — RE #7 R157: indexed raster and original projection math

**Baseline:** R156 Git `d37badc`. **State:** verified native C *development* first-person renderer, NOT a finished Genesis game or a complete $C9A8..$D73E original rasterizer.

## What changed

1. **Original pixel memory layout connected to the provisional scene.**
   - The previously direct host-RGB renderer now stages all 128 × 80 scene indices in an independent 10,240-byte array, following the actual Genesis work-RAM four-way interleave: `80*(x&~3)+(x&3)+4*y`. This is the same mapping used by the recovered R59 `$FF3926` framebuffer decoder and original byte-column copy code.
   - The existing ROM-derived 32 × 32 4bpp wall textures and 128 × 64 4×2 metatexture assignments now supply indexed stage samples. Texture index zero still shows through to the floor/ceiling plane.
   - The R155 *provisional* blue ceiling / brown floor ordered dither is carried through as original 128×80 palette indices, then upscaled using nearest-neighbor sample scaling. The host framebuffer receives color conversion **after** the indexed scene composition. No ROM art is copied into a distributed file.
   - This reduces the count of provisional raycasts from one per host pixel column (320 in the 320×224 framebuffer) to 128 original-grid columns, independent of host presentation size. The 128×80 grid is preserved under integer upscale at 256×160.
2. **Original projection arithmetic reused in the active development renderer.**
   - Reconstructed the signed `ASR.L #6`, `DIVS.W` projected lateral/forward division, `ADDI.W #64` horizontal center, and `DIVS.W #$10000/forward` inverse-depth/height operations visible at original ROM `$00CA70..$00CAC8`.
   - For a development collision ray intersection, positions/directions are converted from the R156 copied 8.8 presentation pose into original 16-bit operand words. The 68000 32-bit signed arithmetic and signed division/overflow/zero guards determine projected wall height. The original 64-column center now determines the development camera-plane width instead of the previous arbitrary 0.66 multiplier.
   - Important: the intersections still come from a provisional DDA collision ray traversal and do **not** reproduce the original 68000 polygon visibility, clipping, textured spans, and sprite scheduler. The original per-wall horizontal projected endpoints are modeled but are not yet replacing the full DDA horizontal rasterization. Thus this is not a 1:1 screen match.
3. **Previous behavior preserved.** Original game RAM is never altered during camera interpolation or presentation. Smooth Presentation only interpolates copied pose state. The 60 Hz host VBlank-phase clock, 15/20/30/60 Hz provisional development movement selector, 21 host presentation rates, F12 PC options, gamepad bindings, R150 original New Game initialization, and campaign loading remain intact.

## Verification performed

- Retail ROM externally present and checked to 2,097,152 bytes, SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. ROM NOT distributed.
- GCC and Clang native executable builds: **PASS**. Both Linux binaries are readable, writable and executable.
- New R157 unit tests: 10,240 original framebuffer sample-position checks, original R59 decoder cross-check, independent screen-center/inverse-depth projection vectors, negative cases with atomic output, integer 2× sample-scale verification, 48 original-ROM level scene renders, frame guards, and no game-RAM changes: **PASS both compilers**.
- Existing R154 ROM wall-texture tests: **1,228,800 texel-index cases on each compiler**, including all 48 level layouts: **PASS**.
- R155 plane/dither/vertical clipping: **PASS GCC and Clang**. Updated one obsolete heuristic based on matching the old R155 wide-FOV corner samples: the new original-grid camera projection changes that count (21/48). Structural plane-index and 48-scene tests remain in place.
- R156 host timing and camera pose tests: **PASS both compilers**.
- R155 AddressSanitizer and UndefinedBehaviorSanitizer regression against the updated compositor: **PASS GCC and Clang**.
- Full inherited `make -j12 test ROM=...`: **PASS (exit 0)**.
- Original ROM X11 path (`test-r156-x11`): original intro → character select → provisional level → F12 smoothing/presentation/dev rate changes → movement → exit: **PASS both Linux executables**.
- Historical `original_c/` R91 source modules: unchanged; existing checksum manifest passes. Existing original Git history retained.

## Remaining renderer priorities

- Replace DDA ray casting with **exact original** `$00C9A8..$00D73E` endpoint, clipping, visibility/depth, column-copy and span scheduling, including diagonal geometry rules.
- Recover the actual game palette CRAM writes and plane/background implementation; existing RGB values and R155 floor/ceiling ordered dither are STILL approximations, not claimed authentic.
- Original gameplay wall shading, transparent back layer, actors/sprites, weapons/HUD and complete VDP composition.
- Track the original cadence of each gameplay system separately (the 15 Hz host movement cadence remains an optional *development* hypothesis, NOT the authentic engine limiter).
- Actual gameplay loop, actors, combat, audio and complete initial menu remain unfinished.

## Run

Supply your own unmodified retail `Zero Tolerance.bin` (any name; SHA-256 autodetection) beside `zt_pc` or `zt_pc_clang`, then run the executable. Press F12 for PC Host Controls/Video. ROM is not bundled; native executables contain no emulator runtime.

The R157 preview is a **development scene** showing the new 128×80 indexed presentation, ROM-derived walls and provisional floor/ceiling; it is not a screenshot from the original Genesis game's complete graphics pipeline.
