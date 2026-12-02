# R259 — third opaque sprite layer

Parent R258. Verified all 1,077 archived files byte-for-byte against the working tree before changes. Retail ROM SHA256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb; ROM excluded.

## Changes
- Extend the host-only original actor-store trace with a third opaque record per packed byte. Publish it only when the immediately previous actor and its verified predecessor form a consistent ascending actor-ID and raster-value chain. Clear the deeper record on every new opaque store, including unrecognized writes, to avoid stale provenance.
- Permit interpolation against a valid neighboring deeper record. When the newest and previous sprites both become transparent at a high-resolution sample, independently resample the third actor, using its own texture address, shade mapping and mirrored coordinates. If that actor is transparent and has a verified pre-actor background, restore it with the existing background/wall path; otherwise retain the deeper native sample. Reject invalid chains and retain the earlier fallback.
- Add one additional bounded anchor-cache layer; no original game, cheat, cadence or CPU translation changes. The trace increases by 120 KiB (10,240 records × 12 bytes); temporary coordinate cache also increases. No new isolated performance benchmark.

## Verification
- New `test-r259` fails against unchanged R258 compositor (GCC and Clang exit 134 on first third-layer pixel assertion), passes with R259: normal/mirrored edges, native center preservation, background reveal, deeper native fallback, inconsistent provenance rejection and protected foreground. GCC/Clang ASan/UBSan pass for this new fixture.
- `test-r243-actors` executes the unchanged original EDA0 scaler through the production adapted object with synthetic assets. Both compilers record 104 verified third opaque records, with the original first actor's source and value. Previous skip/depth/overlap fixtures pass.
- `make -j4 all test-r254 test-r255 test-r256 test-r257 test-r258 test-r217 test-r223 test-r224 test-r239 test-r250 build/test_r247_campaign_gcc build/test_r247_campaign_clang` exit 0. Fresh host compile/link, retained verified original CPU objects. Both binaries identify R259.
- Full 48-map diagnostic sweep on each compiler: 1,440/1,440 byte-exact rasters; 19,131/19,131 opaque centers; 905 foreground guards; 2,159 mirrored; 22,508 skipped; 7,045 finer samples; 86 overlaps; 85 double skips. Both logs byte-identical to R258. Visible sprite coverage remains 13 map slots, not a full playthrough.
- `make -j2 test-r240-retail test-r245-retail test-r165-intro test-r239-retail ROM=...` exit 0; 716/716 stabilized gameplay intervals of four VBlanks; 96 optional AI scheduling opportunities per 720 VBlanks with Smooth Presentation; 20 retail cheat runs pass; both startup modes reach gameplay; wall sampling 2,771,010/2,771,010 native centers per compiler.
- Both X11 retail smoke tests pass at 2560×1440 and configured 240 Hz, 24/24 sampled high-resolution and smooth replay outputs; zero missed stabilized deadlines and reported scratch failures/timeouts. Not an actual sustained 240 FPS benchmark.
- All 62 original source files match R258 and R230; all six retained compiled original CPU object hashes match R258; all 2,528 distinct original routine names and compiled sizes identical. GCC 17,505,544 bytes (+2,840); Clang 12,848,672 bytes (+1,384). Existing compiler profiles unchanged.

## Limits
Third-layer reconstruction verified with actual original scaler using synthetic assets and a direct compositor fixture, not a measured visual change in the sampled retail routes. More than three opaque layers, skipped samples overwritten by later stores, outer silhouette coverage beyond depth-approved cells, subpixel depth and lighting/fog remain unfinished. No new performance benchmark or full hardware regression; the earlier screenshot distortion still requires visual confirmation.
