# R253 — separable host-coordinate cache

Parent: R252. Full archive was extracted afresh; all 976 previous files retained. Original retail ROM verified SHA256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`; not distributed.

## Implementation
`src/native_window3d_r176.c`: horizontal integer texture coordinates are cached by host x and layer for a native raster row; vertical integer coordinates are cached by host y and native actor lane/layer. The four layer slots preserve the existing opaque, latest transparent, prior transparent and earlier opaque semantics. Cache reset at each native row, using a nonzero host-row stamp and a zero-invalid horizontal byte. Original floating-point interpolation, clamping, mirroring, ROM lookup, depth and foreground ownership tests remain unchanged. About 23 KiB additional temporary stack storage (16 KiB horizontal plus 7 KiB expanded anchors on tested 64-bit ABI); no persistent trace growth. No gameplay changes. Revision strings updated. Added differential and source/object integrity tools.

## Direct differential and benchmarks
`make test-r253-parity R253_PARENT=/path/to/R252.zip` compares original R252 source directly, preserving output buffers including stride padding and changed-pixel counts. Both GCC and Clang passed 256 initial cases, then 260 expanded cases including 4096-pixel width/height limits and one-column output. Both compilers passed the initial 256 cases under ASan/UBSan (`ZT_SANITIZE=1`, optionally `ZT_CC=gcc` or `clang`). These are host compositor tests, not full-game sanitizer runs. Existing async GUI, prior/transparent actor layers, wall edge, paired projection and skipped-only tests passed via `make -j2 test-r217 test-r223 test-r224 test-r239 test-r250`.

1646x514 synthetic viewport, 12 repeats per workload. Initial GCC sparse 0.481 -> 0.407 ms, checkerboard 7.201 -> 6.049 ms, dense 16.497 -> 13.556 ms. Initial Clang sparse 0.352 -> 0.315 ms, checkerboard 5.695 -> 5.420 ms, dense 12.562 -> 11.195 ms. Expanded repeat GCC 0.518 -> 0.478, 8.572 -> 7.505, 17.154 -> 13.711 ms; Clang 0.365 -> 0.334, 6.125 -> 5.944, 12.947 -> 11.667 ms. Host load affects timings. Isolated compositor measurements, not whole-game FPS.

## Retail and source verification
- 48 map slots per compiler; campaign logs byte-identical to R252 and each other: 1,440/1,440 exact replays, 19,131/19,131 opaque, 2,159 mirrored, 905 protected, 22,508 skipped, 6,926 finer samples, 86 overlap, 85 double skips. Sprite encounters in 13 slots, not complete playthroughs.
- Both wall audits: all 2,771,010 source and palette samples exact. Both intro modes reached New Game on both compilers. All 20 retail cheat tests passed. 716 stabilized gameplay intervals combined, all four VBlanks; 96 AI opportunities per 720 VBlanks when Smooth Presentation is enabled. No timing or cheat code changes.
- Both X11 retail smoke tests at 2560x1440 and 240 Hz presentation setting: 24/24 high-resolution and smooth replay samples, zero reported scratch failures/timeouts and missed stabilized gameplay deadlines. Not a sustained 240 FPS measurement.
- All 62 original recovered/generated files byte-identical to R252 and R230. Six CPU objects freshly recompiled, all six SHA256 hashes exactly match R252 provenance. All 2,528 distinct original-address names and their function sizes identical to R252 for both compilers. GCC 17,498,680 bytes (-160); Clang 12,846,280 bytes (+4,360). Production -O1 original translation and host -O2 retained. Both executables freshly linked and report R253.

## Limits
Performance-only pass; no new independent silhouette, deeper sprite layer, perspective or fog fidelity. Whole-game sustained FPS and the full hardware regression suite not measured.
