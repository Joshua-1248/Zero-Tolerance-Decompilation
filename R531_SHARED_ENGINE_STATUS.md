# RE #18 R531 — shared automap centre setup; Underground reconnaissance

Baseline R530. Shared implementation remains the highest priority. Genuine BZT-specific code belongs in `src/bzt/`; `original_c/` is unchanged. No new ZTU runtime support or separate engine has been added.

## BZT and shared engine

The retail automap coordinate clamp at `$E816..$E861` is consolidated into `src/native_shared_automap_r531.h`. The July prototype's `$F216..$F281` uses the same centre-clamp computation but loads an upper bound into D2 according to the dimension in RAM. Its dimension setup and entry adapter live in `src/bzt/bzt_automap_r531.h`. The common code preserves fractional position, flags, registers and retail modeled instruction timing. The retail interior `$E848` entry is retained. BZT now executes the automap coordinate setup after returning from the initial renderer at `$139A` and branches to `$F35A` when the transfer flag is clear. A nonzero flag stops at `$F282`; no artificial asynchronous VDP completion is injected. The rest of automap generation is outstanding. All five July character starts on both compilers reach `$F35A`; all 129 rays, 128 depth columns and 10,240-byte initial raster match R530 (FNV-1a `1a3dc8a9`). Audio remains silent and the game is not yet playable. The BZT orchestration adapter remains temporary, not a fully unified gameplay pipeline.

## Preliminary ZTU binary comparison (read-only)

The supplied ROM has SHA-256 `605b57918ef6e7bbdbcc3ab9ca7e9b6c9b49e1aca21ee53d960c92f6037fbc76`, 1,955,536 bytes, and a header ROM end of `$1FFFFF`. The file is shorter than that declared end; no assumption about padding, integrity or complete execution is made. The exact 255 retail 512-byte wall tiles are all found in ZTU; 247 are in their corresponding slots at the relocated bank `$12A6CE` and the remaining eight are found earlier in the ROM. All 82 packed 512-byte sprite tiles in the existing retail manifest match, with relocation deltas `-$2E658` (13) and `+$D0B4` (69). This is a catalogued subset, not all sprites. The 129 ray angle words match at `$91E6`; the 82-byte automap prefix matches at `$EC8E`. The five original staged map copy loops at `$11A0..$11E5` match retail with destination offsets increased by four; exactly 22,800 bytes are copied from the directly referenced `$1736B2` source. One ZMAP marker is present versus three in retail. The evidence supports a retail-derived campaign with substantial reuse but does not establish that the executable, map data structures, animation tables, audio or gameplay are entirely identical. No boot or play test of ZTU was performed. No ROM images are distributed.

## Reproduction

```
make -j4 all
make check-bzt-layout
python3 verification/r531/audit_roms.py /path/to/retail.bin /path/to/bzt.bin /path/to/ztu.bin
for cc in gcc clang; do
  "$cc" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r531_automap.c -o build/test_r531_automap_$cc
  build/test_r531_automap_$cc
done
export ZT_ROM=/path/to/retail.bin BZT_3M=/path/to/bzt.bin
bash verification/r519/run_tests.sh
```

The isolated clamp tests pass 65,536 retail state comparisons and 983,040 July dimension/coordinate/wait fixtures per compiler; ASan/UBSan pass. Both production binaries report R531; all four retail/BZT menu dumps match R530. Source-layout check passes and the generator preserves 269 original indirect-transfer guards. 943 of 946 existing C/header/include entries in the R530 archive remain byte-identical. See verification/r531 logs for exact broader regression status.
