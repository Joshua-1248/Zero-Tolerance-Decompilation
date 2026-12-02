# R257 — monotonic sprite texture anchors

Parent R256. All 1,047 archived files matched the initial working tree byte-for-byte. Retail ROM SHA256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb; ROM not distributed.

## Changes
R256 checked that horizontal anchors share a source texture row and vertical anchors share a packed pair. It could still interpolate between backwards texture coordinates, producing an artificial fold. R257 requires nondecreasing packed pair order in display coordinates (including mirrored actors) and nondecreasing source rows vertically. Repeated packed pairs remain legal. Reversed steps use zero slope and count as contradictory observations rather than missing neighbors, preventing one-sided extrapolation across that contradiction. No changes to original gameplay, cheats, timing, or original CPU translations.

## Verification
- New `test-r257` fixture independently fails with unchanged R256 compositor under GCC and Clang (exit 134) and passes R257 under both. Covers backwards horizontal and vertical coordinates, valid forward steps, mirrored and repeated packed pairs. Prior R254/R255/R256 edge and axis tests pass. New test passes GCC and Clang ASan/UBSan.
- `make -j4 all test-r257 test-r254 test-r255 test-r256 test-r217 test-r223 test-r224 test-r239 test-r250 build/test_r247_campaign_gcc build/test_r247_campaign_clang` passed. Freshly linked executables identify R257.
- Full 48-map diagnostic sweep per compiler: 1,440/1,440 byte-exact original rasters; 19,131/19,131 opaque sprite samples; 905 protected foreground samples; 2,159 mirrored samples; 22,508 transparent samples; 7,045 finer samples; 86 overlaps and 85 double skips. Both complete campaign logs byte-identical to R256. Opaque sprites encountered on 13 map slots, not a full playthrough.
- `make -j2 test-r240-retail test-r245-retail test-r165-intro test-r239-retail ROM=...` completed successfully after an earlier time-limited invocation was interrupted. 716/716 four-VBlank stabilized gameplay intervals across compilers and smooth settings; 96 AI scheduling opportunities per 720 VBlanks with smooth enabled; 20 cheat tests passed; both startup settings reach gameplay; both wall audits match 2,771,010/2,771,010 native pixel centers.
- Retail X11 checks with both fresh builds, 2560x1440, 240 Hz configured: 24/24 sampled high-resolution/smooth-replay outputs, zero missed stabilized deadlines. Both smoke tests pass with no reported scratch failures/timeouts.
- Provenance: all 62 recovered/generated original files match R256 and R230; all six original CPU objects match R256 SHA256; all 2,528 original-address routine names and sizes retained in each executable. GCC 17,502,512 bytes (+720), Clang 12,847,352 bytes (+312). Original optimized CPU objects reused unchanged, fresh host compilation/link. Existing build flags unchanged.

## Limits
This is a defensive interpolation correction, demonstrated by synthetic regression fixtures. No measured visual change in sampled retail routes. No new deeper overlap stack, independent outer silhouette reconstruction, lighting/fog implementation, performance benchmark, or full hardware regression. The screenshot distortion still needs visual verification.
