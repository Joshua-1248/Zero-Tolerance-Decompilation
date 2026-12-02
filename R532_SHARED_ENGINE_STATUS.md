# RE #18 R532 — shared automap cell and marker setup

Baseline R531. One shared engine; BZT-specific source in `src/bzt/`. No ZTU runtime changes. No new engine pipeline.

## Implementation

Three small common operations are now shared by the existing retail generated game code and the July BZT cold-start adapter in `src/native_shared_automap_r531.h`: local 32×32 cell addressing (`$E874..$E885` / `$F3A6..$F3B7`), eight-way heading marker selection (`$E930..$E945` / `$F362..$F377`), and property table lookup (`$E3C8..$E3D3` / `$ED70..$ED7B`). Retail register, flag, original-PC and modeled cycle operations are retained. BZT's original marker table differs and is read from its own cartridge, not the retail table. Eight retail call sites use these functions. The BZT adapter in `src/bzt/bzt_automap_r531.h` implements only the negative-flag cold path, including the variable-width persistent-region pointer, local cell lookup and event-selector no-op paths. An invalid window or the alternative flag branch is rejected. Nontrivial item or cell-event targets stop at the corresponding original call boundary, rather than being skipped. The adapter does not retain the full 68000 register/stack context at its boundary; the next map stage needs the marker and queue pointer from the preceding lookup. The complete gameplay pipeline is not yet unified.

All five July character starts now reach `$F3DC` on both compilers. Current and previous persistent cells both point to `$FFBBC4`; the original 129 rays, 128 depth columns and all 10,240 raster bytes remain unchanged (FNV-1a `1a3dc8a9`). The automap 10×10 draw loop, nonempty sprite/actor rendering, display transfer, gameplay loop and audible BZT audio remain outstanding. June BZT and ZTU are not newly tested or changed. No cycle-exact or independent 68000 execution equivalence is claimed.

## Reproduction

```
make -j4 all
make check-bzt-layout
export ZT_ROM='/path/to/retail.bin' BZT_3M='/path/to/July-BZT.bin'
for cc in gcc clang; do
  "$cc" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r532_automap_cells.c -o build/test_r532_cells_$cc
  build/test_r532_cells_$cc "$ZT_ROM" "$BZT_3M"
  bash verification/r532/run_cold.sh "$cc"
done
bash verification/r519/run_tests.sh
```

The isolated tests compare 196,608 retail register/flag/PC/step/cycle states per compiler against the prior generated C and 196,608 relocated BZT calculation fixtures per compiler against independent arithmetic and ROM data expectations. They also check two invalid/unsupported states. Sanitizer, source-layout, 33-floor and host regression checks pass. See `verification/r532/` for build and runtime logs; no historical log is treated as a new test. An initial test fixture used the wrong retail RAM offset, and an old cold test expected the previous local-cell pointer. Both assertions were corrected and rerun successfully. No ROM is included.
