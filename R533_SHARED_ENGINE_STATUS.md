# RE #18 R533 — shared automap rendering

Baseline R532. Shared implementation is the highest priority; only the July cartridge's packed-map and scanner differences are in `src/bzt/`. No ZTU runtime work. No new independent engine.

## Production changes

`src/native_shared_automap_r531.h` now contains the common VDP row command, tile-class lookup, and tile-word output operations. The retail generated gameplay source calls these operations in place of the old instruction bodies. The original retail register, flags, instruction PCs and modeled timing are retained on the tested paths. The July adapter reads its own ROM table, supplies its own tile base, and uses the same functions. See `verification/r533/rom-audit.log` for original address correspondence.

`src/bzt/bzt_automap_draw_r533.h` adds the bounded negative-flag July `$F3DC..$F51F` path. It reads 10x10 persistent map cells and the corresponding packed visibility metadata, preserving the original separate base/X/Y division and row-stride arithmetic even on odd-width maps. It queues property 133 markers and scanner-dependent property 41..43/101..107 markers, with a capacity preflight. The cold path emits 100 tile words to VRAM, leaves `$FF003E` uncommitted until the original `$F52C`, and retains the pending queue cursor and heading-marker word in the frontend. It stops at `$F520` before the original player-marker and actor-marker calls. It is not a general automap implementation for every possible player state, does not retain the full original stack/register context, and does not model all July instruction timing. The BZT wall raster remains 10,240 bytes and 128 depth columns, FNV-1a `1a3dc8a9`. All five genuine July character starts reach the new boundary on both compilers. No gameplay display or audible BZT sound yet. June BZT and ZTU not tested or integrated.

## Reproduction

Use privately supplied ROMs only. The distribution contains no cartridge ROM.

```
make -j3 all
make check-bzt-layout
export ZT_ROM='/path/to/retail.bin' BZT_3M='/path/to/July-BZT.bin'
for cc in gcc clang; do
  "$cc" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r533_automap_draw.c -o build/test_r533_draw_$cc
  build/test_r533_draw_$cc "$ZT_ROM" "$BZT_3M"
  bash verification/r533/run_cold.sh "$cc"
done
bash verification/r533/run_regression.sh
```

Per compiler: 65,536 retail three-operation register/flags/PC/steps/cycles and ordered-port-write comparisons against exact R532 C blocks, 65,536 relocated BZT three-operation fixtures, 2,048 packed-map grids (204,800 tile words, 58,519 marker records), 6,144 unsupported/invalid-state checks. Synthetic packed-map fixtures test odd/even widths, scanner enabled/disabled, variable floor offsets, odd/even X and marker property ranges. The current actual cold floor has zero additional map-cell markers. The reference fixtures are independent arithmetic expectations and ROM table reads, not independent original-hardware execution. Clang ASan/UBSan passed. Initial test compilation exposed C hexadecimal preprocessing-number suffix issues and a signedness warning; fixed and rerun. Both production binaries built from the final source using verified unchanged baseline build objects for unaffected files; changed generated gameplay source was recompiled for both compilers. Both menu snapshots per compiler match R532. Source-layout verification passes. See actual logs in `verification/r533/` for regression results and any incomplete checks.

Next: share the original player-marker record construction at retail `$E966` / July `$F28C`, preserve optional marker behavior, integrate the actor-marker call at `$F6B0`, commit sprite queue and return to campaign setup. Do not substitute a new rendering or gameplay engine.
