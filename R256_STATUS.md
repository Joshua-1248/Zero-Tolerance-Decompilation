# R256 — axis-consistent sprite texture anchors

Parent R255. All 1,032 archive files matched the initial working tree byte-for-byte. Retail ROM SHA256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb; ROM not distributed.

## Changes
The separable sprite sampler previously accepted same-actor/same-shade horizontal anchors from a different source texture row, or vertical anchors from a different packed source pair. Such anchors cannot establish an independent coordinate slope. Reject these mismatches at the ordinary neighbor lookup, retaining R254/R255 one-sided edge estimation and all native ownership, shade and foreground checks. No change to original gameplay, timing, cheats or original CPU translation modules.

## Verification
- New `test-r256` fixture fails the unmodified R255 compositor (exit 134), passes R256 GCC and Clang. Covers invalid horizontal cross-row steps in both mirror orientations and invalid vertical cross-pair steps, plus valid same-axis steps. Previous R254/R255 edge tests pass. New fixture passes GCC and Clang ASan/UBSan.
- `make -j4 all test-r217 test-r223 test-r224 test-r239 test-r250 build/test_r247_campaign_gcc build/test_r247_campaign_clang` passed. Both native builds identify R256.
- Full 48-slot diagnostic sweep on each compiler: 1,440/1,440 byte-exact raster replays, 19,131/19,131 opaque sprite samples, 905 protected foreground samples, 2,159 mirrored samples, 22,508 transparent samples, 7,045 recovered finer samples, 86 overlaps and 85 double skips. Both complete logs are byte-identical to R255's corresponding campaign logs. The targeted correction is demonstrated in the synthetic fixture, not a measured improvement in the sampled retail routes. Opaque sprites encountered on 13 map slots; not a full playthrough.
- `make -j2 test-r240-retail test-r245-retail test-r165-intro test-r239-retail ROM=...` passed. 716/716 four-VBlank stabilized render intervals across both compilers and smooth settings; 96 AI dispatch opportunities per 720 VBlanks with smooth enabled; 20 retail cheat cases passed; both startup settings reach gameplay; both wall sampling audits match 2,771,010/2,771,010 native centers.
- Retail X11 checks with both builds at 2560x1440, 240 Hz configured: 24/24 sampled high-resolution/smooth-replay outputs, zero reported scratch failures/timeouts and missed stabilized deadlines. No new sustained FPS measurement.
- Provenance: 62 original recovered/generated sources identical to R255 and R230. Six original compiled CPU objects retain R255 SHA256; 2,528 distinct original-address symbols and sizes unchanged in both executables. Fresh host build/link with unchanged optimization profile. GCC 17,501,792 bytes (+336); Clang 12,847,040 bytes (-424).

## Limits
No measured visual change in the sampled retail scenes. No reconstruction outside depth-approved sprite cells, no complete deeper overlap stack, no new lighting/fog implementation. Earlier screenshot distortion still requires visual verification. No independent performance benchmark or full hardware regression run.
