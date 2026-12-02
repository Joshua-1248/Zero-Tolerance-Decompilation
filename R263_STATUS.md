# R263 — complete high-resolution viewport row copies

Parent R262. All 1,146 archived files recovered byte-for-byte before modification. The retail ROM remains external; no ROM is packaged.

## Implementation
- `src/gui_x11.c`: worker resolves all remaining transparent holes against its base image, then publishes a complete 24-bit RGB image in 32-bit words. Black pixels remain valid opaque output. A failed or mismatched viewport is rejected rather than published. Compatible native-order 32-bit XRGB XImages receive row-wise `memcpy`; other visuals/byte orders retain `XPutPixel`. The caller retains viewport bounds checks. Ownership, wall/actor passes, guard conditions, cached-frame age, retry and scratch scheduling policies remain unchanged.
- `tests/test_r263_view_copy.c`: native-order and opposite-order comparisons against reference XPutPixel, odd widths, padded rows, offsets, black pixels and untouched borders. Adds an isolated 1646x514 repeated viewport-copy benchmark against the previous per-pixel opaque-alpha loop. `make test-r263` runs both compiler versions. Existing asynchronous compositor fixture adapted to inspect the RGB cache.
- No new CPU ISA requirement, no change to original game source or sampling algorithm. Both title/version strings identify R263.

## Verification
- `make -j2 test-r263 test-r217`: both compilers pass, including 327,680 exact pixels per compiler in actual asynchronous compositor fixture, all prior wall/actor and stale/empty/repaint guards. Targeted ASan/UBSan copy tests pass both compilers.
- Isolated copy benchmark, three runs, GCC old 0.493–0.511 ms / new 0.084–0.088 ms; Clang old 0.618–0.697 ms / new 0.084–0.143 ms. This measures repeated viewport transfer only, not total frame time or game FPS; cache state, libc and hardware affect timings. Worker RGB resolution cost is not included.
- Both native Linux binaries rebuilt with unchanged build flags, verified original CPU objects retained. All 62 protected original files match R262 and R230, all six CPU object SHA-256 hashes match R262, and 2,528 distinct original-address function names and every emitted instance size match. GCC 17,513,104 bytes (+360); Clang 12,852,344 (+440).
- Retail ROM SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. Both compiler 48-map diagnostic logs exactly match R262: 1,440/1,440 raster replays, 19,131 opaque sprite samples, 905 protected foreground samples, 7,045 finer samples per compiler. Diagnostic coverage is not a complete playthrough; only 13 slots have opaque sprite coverage. All 2,771,010 native wall sample centers match source and palette per compiler. 716/716 stabilized gameplay intervals, 8 Hz AI scheduling, 20/20 cheat cases, both original title/intro paths passed. Unchanged CPU/sampling retail test executables from R262 were reused; GUI fixture and actual game binaries were rebuilt.
- Both new executables passed 12/12 high-resolution and 12/12 smooth-replay observations each at 2560x1440 Xvfb, 240 Hz presentation setting and 60 exposure requests. No reported scratch failures/timeouts or missed stabilized gameplay deadlines. These are sampled live diagnostics, not sustained 240 FPS proof.

## Remaining work
This is a host-side transfer optimization, not a visual fidelity correction. Independent sprite silhouettes beyond native boundaries, deeper overlap, subpixel depth, lighting/fog and controlled CPU-contention testing remain open.
