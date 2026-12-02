# R258 — observed sprite axis discontinuities

Parent R257. All 1,062 archived files matched the initial working tree byte-for-byte. Retail ROM SHA256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb; ROM not distributed.

## Changes
R256 rejected cross-axis texture samples but treated them as absent anchors for one-sided extrapolation. R257 handled reversed steps but still allowed extrapolation into an observed cross-axis discontinuity. R258 marks any returned same-actor/shade neighbor as known, regardless of source axis; valid same-axis monotonic steps retain their previous behavior. True missing-edge reconstruction is unchanged. No original game, cheat, cadence or CPU translation changes.

## Verification
- New `test-r258` fails against unchanged R257 (GCC and Clang exit 134, first right-edge assertion), passes with R258. Tests right and left edges for both normal and mirrored sprites, top and bottom edges, and positive controls with the incompatible neighbor removed. Targeted GCC/Clang ASan/UBSan passed.
- `make -j4 all test-r258 test-r254 test-r255 test-r256 test-r257 test-r217 test-r223 test-r224 test-r239 test-r250 build/test_r247_campaign_gcc build/test_r247_campaign_clang` completed successfully. Fresh host compilation and links, existing original optimized CPU objects retained. Both executables identify R258.
- Complete 48-map diagnostic sweep on each compiler: 1,440/1,440 byte-exact rasters; 19,131/19,131 opaque centers; 905 foreground guards; 2,159 mirrored; 22,508 transparent; 7,045 finer samples; 86 overlaps; 85 double skips. Both logs byte-identical to R257. Visible sprites encountered on 13 slots, not a full playthrough.
- `make -j2 test-r240-retail test-r245-retail test-r165-intro test-r239-retail ROM=...` exit 0. 716/716 stabilized render intervals of four VBlanks; 96 AI scheduling opportunities per 720 VBlanks with Smooth Presentation enabled; 20 retail cheat runs passed; both boot modes reached gameplay; both wall audits match all 2,771,010 native pixel centers.
- Both retail X11 smoke tests passed at 2560x1440 with 240 Hz configured, 24/24 sampled high-resolution and smooth-replay outputs, zero missed stabilized deadlines and zero reported scratch failures/timeouts.
- All 62 original source files match R257 and R230; all six original compiled CPU objects match the R257 hashes; all 2,528 distinct original routine names and sizes match. GCC 17,502,704 bytes (+192); Clang 12,847,288 bytes (-64). Existing compiler profiles unchanged.

## Limits
Defensive rendering fix demonstrated by synthetic fixtures, not a new visual correction measured in retail routes. Independent outer silhouettes, deeper sprite layers, subpixel depth and lighting/fog remain unfinished. No new performance benchmark or full hardware regression. Earlier screenshot distortion still needs visual confirmation.
