# R264 — X11 visual-native color conversion

Parent R263. All 1,159 archived files matched the working tree byte-for-byte before modification. The retail ROM remains external.

## Implementation
- `src/gui_x11.c`: XPutPixel receives visual-native packed pixels instead of raw RGB888 in fallback paths. Contiguous TrueColor masks are scaled with rounding from eight-bit RGB channels. Three 256-entry conversion tables are computed per copy, not per pixel. RGB565, RGB555, BGR888 and RGB101010 are covered. The normal XRGB888 native-order row-copy fast path is unchanged. The 2x base-frame fallback, original VDP preview, character view and F12 menu foreground use the same conversion. Existing indexed-visual behavior is retained, not extended; no claim of indexed colormap support or color-management/HDR support.
- `tests/test_r264_visual.c`: independent reference packing for five visual formats in both byte orders, actual XImage writes, RGB primaries and black, padded stride and untouched borders; validates viewport copy, base-frame 2x fallback and menu color helper. Unchanged R263 fails the new RGB565 test (exit 134) under both compilers. New test passes with both compilers and ASan/UBSan.
- `tests/test_r261_repaint_x11.py`: optional depth/width/height parameters for actual Xvfb smoke testing. Default behavior unchanged.
- All original renderer projection, sprite geometry, palette lookup, depth guards, cadence and enhancement logic remain unchanged. Both binary version/title strings identify R264.

## Regression and integrity
- Both Linux executables rebuilt with established compiler flags; verified original CPU objects reused. The six SHA-256 hashes remain identical to R263. All 62 protected original files match R263 and R230, and all 2,528 distinct original-address routine names and emitted instance sizes match R263. GCC 17,516,520 bytes (+3,416); Clang 12,854,616 bytes (+2,272). All 1,159 parent files retained.
- `make test-r264 test-r263 test-r217` passed under both compilers, including 327,680 exact asynchronous compositor pixels each. Original diagnostic test executables were reused because their source and CPU dependencies were unchanged.
- Retail ROM SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. Both 48-map diagnostic logs match R263 exactly: 1,440/1,440 raster replays, 19,131 opaque sprite samples, 905 protected foreground samples, 7,045 finer samples per compiler. Only 13 slots have opaque sprite coverage in the scripted route; not a full playthrough. Wall sample center audit 2,771,010/2,771,010 per compiler. 716/716 stabilized gameplay intervals, 8 Hz AI scheduling, 20/20 cheat cases, both intro paths passed.
- Live Xvfb retail checks: GCC and Clang at 2560x1440x24, GCC at 1280x720x16, Clang at 1280x720x30. Each received 60 exposure requests and passed 12/12 high-resolution and 12/12 smooth replay observations. No missed stabilized deadlines or scratch failures/timeouts reported in the sampled titles. The live tests verify operation, not pixel-by-pixel comparison to a physical monitor; the synthetic visual-format tests independently verify pixel values. No whole-game FPS benchmark was conducted.

## Remaining work
This fixes color packing on nonstandard TrueColor X11 visuals. It does not change the original Genesis palette calculations or the geometry/fog/sprite silhouette reconstruction and is not a fix for the previously reported sprite distortion on standard RGB888. Indexed visuals, broader sprite coverage, deeper layer reconstruction and additional CPU-contention stress tests remain open.
