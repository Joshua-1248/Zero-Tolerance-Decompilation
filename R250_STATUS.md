# R250 — occupied sprite row spans and skipped-only sample handling

Parent: R249, all 934 archived files verified against the working tree before modification. Private retail ROM SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb` (not distributed).

## Changes
- The host actor compositor scans the packed native actor metadata in storage order and builds occupied row spans. Host pixel iteration is restricted to those spans, rather than the full bounding rectangle spanning every actor. Exact existing source sampling, original draw-order checks, foreground protection, palette and underlying-layer restoration are retained. Bounded working stack, no extra history per rendering trace.
- The refined compositor no longer rejects an otherwise valid trace solely because the original scaler wrote zero opaque actor bytes. Depth-approved skipped samples can provide neighboring anchors even if every native actor read was transparent. Still requires valid metadata, matching raster and verified ownership. Live trace publication itself is unchanged; a trace with neither wall nor opaque actor data is not newly published by this revision.
- No changes to original recovered/generated code, timing, cheats or AI cadence.

## Differential and benchmark
`make test-r250-parity R250_PARENT=/path/to/R249.zip` compiles the exact parent compositor with renamed global symbols and compares both implementations within one test process. 128 varied fits, offsets, sprite layouts, and foreground guard cases per compiler; identical pixels (including stride padding) and changed counters. In a separate synthetic skipped-only fixture, R249 fails the new assertion (exit 134), R250 passes with both compilers; unknown foreground prevents interpolation. Targeted standalone fixture ASan/UBSan passes with GCC and Clang (leak detection disabled). Existing actual asynchronous GUI fixture passed on both, including prior transparent-layer and overlap cases.

1646x514 viewport, twelve repetitions per workload per compiler, two independent runs. Initial sparse scene: GCC 3.054 -> 0.703 ms; Clang 2.374 -> 0.647 ms. Final-source repeat: GCC 2.778 -> 0.682 ms; Clang 1.634 -> 0.619 ms. Checkerboard repeat: GCC 10.724 -> 10.103 ms; Clang 11.451 -> 9.513 ms. Dense repeat: GCC 22.902 -> 23.789 ms (3.9% slower); Clang 27.864 -> 23.900 ms. These are synthetic actor overlay timings, not whole-game FPS, and are sensitive to host load. R249's additional trace history memory/CPU overhead is not separately measured here.

## Retail and regression verification
- 48 authored map slots x 30 captured gameplay scenes per compiler: 1,440/1,440 byte-exact raster replays; 19,131/19,131 correct opaque sprite centers, 2,159 mirrored, 905 protected foreground samples, 22,508 skipped native centers, 6,926 finer samples, 86 overlap observations and 85 double-skipped observations. Counts match R249. Routes encounter opaque sprites on 13 slots; not a full campaign playthrough.
- Wall audit: 2,771,010 exact source coordinates and palette samples per compiler. Original scaler fixtures, host cheat tests and 20 retail cheat runs passed. Both intro modes reach original New Game. 716 combined stabilized gameplay/render intervals at four VBlanks, optional 8 Hz AI opportunities (96 per 720 VBlanks), no missed gameplay deadlines in cadence fixtures.
- Actual X11 retail smoke tests at 2560x1440 with 240 Hz presentation setting: 24/24 high-resolution and smooth-replay samples, no scratch failures/timeouts or missed gameplay deadlines in sampled diagnostics. This does not establish sustained 240 FPS.
- Original-source and binary audit versus the user's R230: all 62 original files byte-identical, 2,528 distinct original-address names retained per build, 479 historical -O0 view symbols reproduced. Production optimized view/game objects retained under established explicit build profile; host code recompiled and both executables relinked. GCC 17,496,032 bytes (+1,560); Clang 12,844,288 bytes (+6,160).

## Remaining limits
Arbitrary outer silhouettes, deeper history, subpixel depth and lighting/fog remain unresolved. Exact screenshot artifact has not been independently reproduced. No full hardware regression suite or whole-game FPS benchmark.
