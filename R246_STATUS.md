# R246 — Depth-approved transparent sprite edges

Parent: R245 release, all 890 archive file paths retained. Retail ROM SHA256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb, not distributed.

## Changes
- The original EDA0 sprite scaler skips writes when the packed source byte is zero. Observe the actual zero branch at F120, repeated zero at F134, and table-scaled F28E..F6E0 (14-byte stride). Record the ROM source offset, actor identity, shade table and unchanged background byte separately. Only capture cells without prior actor writes; subsequent stores invalidate the skipped anchor. Do not alter the original raster or actor footprint. The initial F112 read is not recorded because it only seeds the scaler before the destination advances.
- The production compositor can interpolate to/from a verified transparent neighbor, and recover a nonzero finer sample in an originally skipped cell when the original depth test and actual VDP ownership permit it. Same actor/shade, matching raster, no foreign foreground/actor protection and valid art/shade ranges are required. A still-transparent sample leaves the prior wall/background composition unchanged. No geometry, depth decision, or additional original write is invented. Historical comparison APIs retain their old behavior.
- Per wall trace, an extra 122,880 bytes for 10,240 skipped samples. Both live and scratch tracing, asynchronous copies, and cache resets already operate on the full structure. No original source modifications, no new game ticks or cheat changes.
- Isolated EDA0 test harness now stubs the R245 no-clipping hook (unreachable in this fixture). Build uses the same optimized flags as R245. Both view objects rebuilt with SHA256 identical to R245; the unchanged game and Z80 objects retained, and fresh host binaries linked. No executable substitution.

## Results
- Actual original EDA0 synthetic-art fixture verifies skipped source metadata, no original raster write, no anchor behind a depth-rejected wall, and clearing metadata when the opaque write resumes. Both compilers pass. Existing mirrored, clipped, overlap and large-scaler tests pass.
- Actual asynchronous GUI fixture passes finer silhouette expansion, protected foreground and mismatched-raster rejection, full 327,680-pixel expected overlay comparison and inherited regressions. Unchanged R245 compositor fails the new finer-edge assertion (exit 134). GCC and Clang ASan/UBSan GUI fixtures pass; leak checking disabled for this test.
- Retail audit: 100/100 exact original rasters per compiler, all 2,653 opaque actor native centers and 137 protected foreground samples per compiler. 3,476 depth-approved skipped native centers remain unchanged; 946 nonzero finer samples recovered in the diagnostic 3x compositor per compiler. Diagnostic ownership is synthetic, not an assertion of exact real-window screenshot parity. Mirroring covered by 125/125 synthetic native-center samples; the retail scenes did not happen to contain mirrored opaque actor samples.
- Retail cadence and cheat suite completed under both compilers: 716/716 fixed gameplay intervals and 716/716 fixed render intervals, zero missed deadlines, 96 AI scheduling opportunities per 720 VBlanks with Smooth Presentation enabled and zero when disabled. Both cheat unit tests pass, nine original slot fixtures and one additional wall crossing per compiler (20 boots); no-clipping and selected-floor kill-all retained.
- R235 provenance tool against uploaded R230 confirms all 62 original files unchanged and all 2,528 distinct original-address functions retained. GCC 17,485,992 bytes (+1,760); Clang 12,835,648 bytes (+864).

- Both fresh binaries pass the 2560x1440 Xvfb live retail smoke test: 24/24 sampled frames have enhanced rendering and smooth replay; zero scratch failures/timeouts and zero missed gameplay deadlines.

## Limits
This expands sprites only within original depth-approved skipped source cells. Unobserved outer edges, arbitrary subpixel depth, overlapping actors in skipped cells, and the precise user-reported distortion still need verification. This is not a full campaign playthrough or a guarantee of 240 FPS.
