# RE #18 R534 — shared automap player and actor markers

Baseline: R533. One engine; shared implementation always first. BZT-specific runtime adapter belongs in `src/bzt/`. No ZTU changes.

## Production changes

The common `src/native_shared_automap_r531.h` now contains the original retail player-marker and linked-actor-marker routines with the July layout differences parameterized. ROM comparisons cover all 69 player-marker instructions (206 bytes) at retail `$E966` / July `$F28C` and all 46 actor-marker instructions (134 bytes) at retail `$EB5A` / July `$F6B0`. Fourteen and eight instruction operands respectively are relocated or use a different tile ID. The original register/flag effects, PC, modeled cycles, and stack operations are retained, including seven original split entry points. The old actor-marker recursive host tail SCC is now a single bounded routine using original DBF control and STEP checks. Existing R359 grouping skips only the already-consolidated marker group; its direct-entry PC generator now understands the shared actor routine and earlier ray-enumeration helpers. R362 still guards 269 transfers at 179 original sites.

The BZT adapter `src/bzt/bzt_automap_markers_r534.h` consumes the retained R533 marker word and queue pointer, invokes both shared marker routines, commits the original queue pointer (`$F52C`) and returns to `$13A0`. Cold BZT has no actors and no optional projected-marker flag. The adapter rejects either unsupported condition before writing; the common functions support both on a complete CPU context as tested by synthetic fixtures. The existing adapter still does not own the original full guest stack/register context. The next initialization section, `$13A0..$13BF`, matches all 32 bytes of retail `$1402..$1421` (CRAM clear and original transfer flag). Its subsequent VDP waits and display enable must be integrated, not bypassed.

## Tests

Both genuine supplied ROMs were available; no ROM image is distributed. On each compiler: 8,192 full player-marker comparisons against R533 (4,096 with optional markers), 8,192 full actor-marker comparisons (911 empty lists), 16,384 relocated BZT fixtures compared to retail register/flags/PC/steps/cycles and sprite output with expected layout/marker differences, 7,168 retail split-entry comparisons, 9,224 actor marker records, four adapter guard rejections. Tests compare the original translated C and relocated arithmetic, not independent cycle-exact Genesis execution. Clang ASan/UBSan passed. Five actual July character starts on both compilers have all 129 rays, 128 depth columns, 10,240 raster bytes, 100 automap tiles and committed player marker, ending at `$13A0`. FNV-1a raster remains `1a3dc8a9`. Both production builds compiled successfully. Menu frame hashes match R533. Layout guard and source integrity pass. See logs for all broader regressions.

An initial extraction missed the outer closing brace of a nested BTST block; corrected before successful build/test. An older direct-entry fixture generator had a stale ray-group allowlist; fixed and regenerated successfully. No claim of independently validated hardware timing. BZT is not playable, audio remains silent, nonempty live actor/sprite handling and VDP display transfer remain outstanding. June BZT and Underground are not integrated.

## Reproduction

```
make -j4 all
make check-bzt-layout
export ZT_ROM='/path/to/retail.bin' BZT_3M='/path/to/July-BZT.bin'
for cc in gcc clang; do
  "$cc" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r534_automap_markers.c -o build/test_r534_markers_$cc
  build/test_r534_markers_$cc "$ZT_ROM" "$BZT_3M"
  bash verification/r534/run_cold.sh "$cc"
done
bash verification/r534/run_regression.sh
```
