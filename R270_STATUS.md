# RE #11 R270 — verified partial sprite pairs and restored native release builds

Parent R269. The missing R262→R263 patch was reconstructed in R268; that recovery caveat remains. The recovered user retail ROM is 2,097,152 bytes, SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`; it is external to this release.

## Implementation
The optional Remove Vertical Striping (3D) path can now consolidate repeated source pairs with one transparent lane. Only current, depth-approved actor stores with matching source bytes/shading, both VDP lanes verified, a common palette bank, known empty pre-actor packed background and independently verified lower-layer palette are eligible. Prior/overlapping actors, wall coverage, unknown background, protected pixels, mismatched source rows and unverified ownership are excluded. The unchanged original/disabled entry point and prior R267 enhancement entry point remain callable. No new persistent trace allocation or CPU instruction-set requirement. Existing wall correction and post-filter retained.

## Fresh verification
- GCC and Clang `test-r270`, `test-r267`, `test-r268`, `test-r269`, `test-r217`, `test-r260`, `test-r258`: pass. Targeted partial-pair ASan/UBSan tests pass both compilers. Synthetic fixtures cover both partial-lane orders, mirrored source, background restoration, invalid ownership and wall fallback. Existing R268 opaque differential hash and R269 wall/GUI fixtures pass.
- Retail `test-r270-retail`: all 48 map slots, 30 scenes per slot, 1,440/1,440 exact original raster replays per compiler. Both compiler slot result lines byte-identical. 184 matched actor-bearing VDP snapshot audits per compiler using dynamic viewport discovery, real palette, actual VDP ownership and lower-layer metadata. **Zero cells met the new narrow eligibility criteria in this sample; zero retail output differences were observed.** The synthetic correction is verified, but visible improvement in actual retail play remains unproven. This is not a full playthrough.
- Retail `test-r240-retail`: both compilers pass original cadence and stabilized four-VBlank intervals (716 intervals across both compilers), runtime toggles and 108/720 AI dispatch opportunities in Smooth Presentation mode. Retail `test-r165-intro`: both boot modes reach original New Game on both compilers.
- Fresh executable X11 test at 2560×1440 Xvfb with saved stripe reduction, stable frame rate, high-resolution and smooth presentation enabled: both compilers 12/12 high-resolution and 12/12 smooth replay samples, final reported deadline counter 181 on time / 0 missed each. No sustained physical-monitor FPS claim.

## Build and integrity
Full GCC and Clang native Linux x86-64 release builds restored using the existing compiler flags (including original CPU translation optimization profiles). First build invocation timed out; restarted and completed. Both freshly built executables report `Zero Tolerance RE #11 R270`. All 59 tracked original_c files and three generated original CPU source files match R269. No claim of byte-identical rebuilt object files across prior build environments. ROM is excluded; no stale R261 binary is shipped. Both current executables are at the root of the source bundle.

- GCC `zt_pc`: 17,572,032 bytes; SHA-256 `2e374005747ecc7369f29da6b4e0888553eedc786b77a7bcadac21b9915b4870`.
- Clang `zt_pc_clang`: 12,894,976 bytes; SHA-256 `6bb0893da6f967dba2f816f202f86f8b289b066bc4e4e21fd18969a8d9fad93c`.

Launch either executable with `--rom '/path/to/Zero Tolerance.bin'` or put the ROM in the executable directory. Both are dynamically linked Linux x86-64 executables, not Windows binaries.

## Next
Investigate actual retail partial-pair coverage, especially wall-backed and overlapping actor runs. Do not weaken the depth/ownership or lower-layer guards without proving the corresponding compositing behavior. Broader independent projection and a real playthrough remain outstanding.
