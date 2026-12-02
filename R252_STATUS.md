# R252 — cache native actor-lane provenance and texture validation

Parent: R251. All 962 archived files matched the working tree before editing. Retail ROM verified SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`; not distributed.

## Implementation
`src/native_window3d_r176.c`: lazily validate each immutable native pixel lane once per native row: last actor sample, raster agreement, owner, background bank, actor and texture address bounds, and the two retained skipped layers in original order. Invalid lanes are cached as invalid. The existing R251 interpolation anchors, original palette handling, depth approval, earlier opaque restoration, output count, and legacy API paths are preserved. The cache is reset at each native row and adds about 16 KiB of temporary stack storage on the tested 64-bit host (256 entries, no persistent trace growth). Only host compositor code and revision labels changed; no original or gameplay changes.

## Direct differential and performance
`make test-r252-parity R252_PARENT=/path/to/R251.zip` compiles the exact parent source and compares both output buffers, including stride padding and changed-pixel counts. Both compilers passed 192 initial cases and 224 expanded cases, including invalid actor IDs, source indices, ROM bounds, dimensions, mismatched retained raster, mirrored and overlapping actors. Targeted ASan/UBSan skipped-only/foreground fixture passed under both compilers; the entire differential suite was not sanitizer-instrumented.

1646x514 internal viewport, 12 repeats per workload. Initial GCC sparse 0.524 -> 0.554 ms, checkerboard 8.953 -> 7.984 ms, dense 16.554 -> 13.544 ms. Initial Clang sparse 0.418 -> 0.335 ms, checkerboard 7.122 -> 5.535 ms, dense 14.659 -> 11.181 ms. Expanded repeat with other testing active: GCC sparse 0.492 -> 0.438 ms, checkerboard 9.300 -> 7.998 ms, dense 20.800 -> 16.983 ms; Clang sparse 0.416 -> 0.333 ms, checkerboard 7.399 -> 5.677 ms, dense 15.486 -> 11.869 ms. Host load affects timing; isolated compositor benchmarks, not whole-game FPS.

## Retail and regression
- Both 48-slot campaign diagnostic logs are byte-identical to R251: each 1,440/1,440 raster replays, 19,131/19,131 opaque samples, 2,159 mirrored, 905 protected, 22,508 skipped, 6,926 finer samples, 86 overlap observations, 85 double skips. Sprite encounters in 13 slots, not full playthroughs.
- Both wall audits: 2,771,010 correct source and palette samples. Original actor scaler and async GUI tests passed. Both boot modes reached New Game; all 20 retail cheat tests passed. Four stabilized tests at 179 four-VBlank intervals each (716 combined), 96 AI opportunities per 720 VBlanks under Smooth Presentation; no cadence code changes.
- Fresh GCC and Clang executables passed retail X11 Xvfb tests at 2560x1440, 240 Hz presentation setting: 24/24 high-resolution and smooth replay samples; zero reported scratch failures/timeouts and zero missed gameplay deadlines. Not a sustained 240 FPS measurement.
- All 62 original source files match uploaded R230, all 2,528 distinct original-address routine names retained, all audited original CPU object hashes match R251, production -O1/reference -O0 profiles unchanged. GCC 17,498,840 bytes (+2,424); Clang 12,841,920 bytes (+1,608). Host rebuild with verified original objects and fresh link.

## Limits
Performance-only pass; no new silhouette/fog fidelity, arbitrary subpixel depth, deeper layer accuracy or reproduction of the user's screenshots. Sparse timing varies, initial GCC sparse benchmark showed a small slowdown. The full hardware regression suite was not executed.
