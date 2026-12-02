# Zero Tolerance RE #10 — R244: verified prior-actor resampling

Parent: released R243. Retail ROM SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb` verified; ROM not included.

## Implementation
- The host render observer retains one prior actor sample (actor identity, ROM source offset, shading address, value and background provenance) for a verified overwrite. The previous sample must correspond to the actual RAM byte, and the new store must satisfy the existing validation. Prior metadata is cleared on replacement/invalid stores. Original renderer and original CPU translations are unchanged.
- The production compositor samples the earlier actor at the host pixel when a finer foreground sample is transparent. It accepts neighboring final or overwritten samples only for the same earlier actor/shade, with matching raster, overwrite provenance and protection guards. If both sampled actor layers are transparent, the original pre-actor background may be restored only if verified; wall sampling uses the existing wall projection. When the earlier actor's deeper provenance is unknown, the native fallback is retained. Historical overlay entry points are unchanged.
- Per-trace memory grows by 122,880 bytes (10,240 prior source records, 12 bytes each on these builds); async copies and cache initialization include the additional metadata. No change to AI clocks, original gameplay, stabilization, audio or controls.

## Verification
- `test-r243-actors`: unchanged original EDA0 actor scaler, synthetic art. Both compilers retain exact source metadata for 112 overlapping packed writes, compared with a separately rendered earlier actor. Also pass normal, large, mirrored, clipped and wall-depth cases.
- `test-r217`: both compilers pass earlier actor source interpolation through a finer hole, independently resampled wall behind both transparent actor layers, unknown/deeper fallback and unrelated foreground protection. The asynchronous compositor matches the full expected 327,680-pixel synthetic viewport. Rebuilding the new fixture against the unchanged R243 compositor fails at the new earlier-actor resampling assertion (exit 134).
- Both ASan/UBSan GUI fixtures pass (leak checking disabled, as in the focused fixture workflow).
- `test-r242-actor-retail`: 100/100 byte-exact retail raster replays per compiler; 2,653/2,653 opaque sprite native centers, 137 protected samples untouched, 125/125 synthetic mirrored native centers. The retail scenes do not independently verify the new layered subpixel path; that is exercised by the synthetic original-scaler and GUI fixtures.
- `test-r240-retail` and `test-r242-clocks`: 716/716 combined stabilized gameplay intervals and 716/716 render intervals, zero misses, 96 AI scheduling opportunities per 720 VBlanks with Smooth Presentation enabled, zero with it disabled. Runtime toggle tests and original-mode fingerprints remain intact.
- Fresh GCC and Clang host builds and links using unchanged verified original objects. R235 provenance audit against uploaded R230 confirms all 62 original files byte-identical and all 2,528 distinct original-address routines present. GCC 17,450,264 bytes (+1,624); Clang 12,816,000 bytes (+5,544). All 873 R243 archive paths retained; no build profile changes.

- Retail live X11 smoke tests passed on both fresh executables at 2560×1440 with saved stabilizer and 240 Hz Smooth Presentation setting: 24/24 high-resolution and smooth replay samples combined, all sampled scratch failure/timeout counters zero, zero missed gameplay deadlines.

## Limits
This is a two-actor-layer refinement within original observed packed stores. Unobserved outer silhouettes, unknown/deeper actor layers and exact arbitrary subpixel parity remain unresolved. The screenshots' exact distortion has not been reproduced or visually confirmed fixed. No claim of sustained 240 FPS or exhaustive campaign sprite testing.
