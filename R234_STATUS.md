# Zero Tolerance RE #10 — R234: observed original scaler projection anchors
Parent: R233 retail wall compositing release.

## Implementation
The centered original wall table dispatch at `$CE52` / corresponding alternative path clears the low bit of the integer projected height before selecting a scaler. The original fixed-point height remains authoritative for visibility/depth, but using that unquantized height as the texture projection anchor introduces a vertical sampling mismatch. The host trace now records an effective even scaler height only when the actual table-scaler stores cover exactly the expected centered footprint. Close-wall direct stores, pitched/offset paths, incomplete/mismatched footprints and unsupported columns retain the previous projection. The shared wall projection uses the observed height at column centers and linearly interpolates verified same-segment neighboring anchors. Wall interiors, edge recovery and wall restoration through actor holes share that projection; depth/ownership/shading guards remain unchanged. No original code or gameplay timing modified.

## Retail validation
- Verified private retail ROM SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`; ROM not included.
- GCC and Clang independently booted the original game and captured 40 completed locked render snapshots each, using movement and turn inputs. All 40 original raster replays byte-exact per compiler; live RAM unchanged.
- Native packed wall audit, excluding actor-protected bytes: 119,472 packed bytes per compiler. For this diagnostic the horizontal source pair is the original captured pair, not the independently refined horizontal coordinate. R233 continuous height formula matches 105,797 (99,211 shaded + 6,586 identity); integer-only height matches 110,044; even-height matches all 119,472 (111,972 shaded + 7,500 identity). Actual R234 shared projection center matches all 119,472. 13,675 additional exact packed-byte matches. Counts are for the sampled scenes, not a full-game or arbitrary subpixel image-parity result.
- Same 5,120 columns and original shade-table verification as R233: 4,951 matched shaded, 169 identity, zero unmatched. 3,364,352 host overlay replacements, including unchanged colors.
- Both fresh Linux native executables report R234; unchanged optimized original translation objects reused. All 62 recovered/generated original source files byte-identical to R233 ZIP.
- Synthetic projection test passes both compilers, including exact even anchor, equal interpolated midpoint, disconnected segment and unknown anchor fallback. Both GCC/Clang ASan+UBSan tests pass on the new projection fixture.
- Original generated $CCB6 fixture passes with newly checked six-row table anchor, close-wall unmodified fallback and mismatched 80-height/six-row dispatch rejection. R223, R224, R233, R217 GUI worker (including R229 GUI live trace and R232 retry/handoff), R214/R225 ownership and R232 actual locked replay tests passed both compilers. Legacy standalone test-r229 was interrupted while attempting to compile a large separate original (unadapted) generated object; not counted as a pass. The focused log includes this interruption.
- Actual X11 retail smoke test at 2560x1440 with 240 Hz requested: 12/12 high-resolution and 12/12 smooth replay samples per compiler. This is an Xvfb diagnostic, not sustained 240 FPS measurement. GCC test emitted its PASS before a combined command was interrupted; Clang rerun completed exit 0.

## Limitations
This corrects a measured vertical source-sampling discrepancy, not all lighting/fog or fully independent continuous world-space depth. The original discrete shading tables remain unchanged. Horizontal coordinate accuracy, near-wall/pitched projection and broader campaign coverage remain to be investigated. No claim of arbitrary high-resolution sample parity or complete regression suite. Original ROM and assets not included.

## Reproduction
`make test-r234`; `make test-r234-retail ROM=/path/to/retail_ROM`; `make test-r206-original`; `make test-r232-x11 ROM=/path/to/retail_ROM`. Quote ROM paths with spaces.
