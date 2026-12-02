# Zero Tolerance RE #18 — R536

## Baseline and scope
R535. July BZT prototype, region-zero cold start. Shared implementation first; BZT-specific entry adaptation stays in `src/bzt/`. No Underground changes.

## Implemented
- Shared register-level floor actor/map-object counter extracted from the retail routine at $57E18–$57E93, corresponding to BZT $293EA–$29465. The 124-byte instruction sequences match in 111 bytes; seven word operands differ. The original retail generated gameplay dispatch uses the same implementation as the BZT adapter, preserving register and modeled timing semantics.
- The BZT path continues from $13E0 through the region-zero return from $9813A, the first background-counter increment, floor-object counter, original decimal HUD digit draw, idle message-timer path, DMA request and equal-scroll branch at $1662. The initial map count is 17 qualifying entries, not an independent count of all enemies. The original host counter drawing helper is parameterized by the cartridge digit base.
- At the actual next host VBlank event, the original frame counter changes, the existing raster DMA helper uploads the first 2,560 words, and the request decrements from two to one. The live path stops at $166C before the original SR/stack operations. The existing BZT DMA transfer implementation is used in both paths, sharing the native VDP and R535 command code.
- Both compilers reach the new boundary with all five characters, retaining 129 rays, 128 populated depth columns, 10,240 raster bytes, 100 automap tiles and the original palette. Menu image hashes match R535.

## Validation
- `verification/r536/`: build logs, exact/relocated comparisons, sanitizer, cold starts, layout and regression logs.
- Both compiler builds report R536. 4,096 retail full-state and 4,096 relocated BZT counter comparisons per compiler; 200 decimal HUD bus sequences and 200 busy rejections each. Focused Clang ASan/UBSan passed. The cold tests pass all five characters for both compilers. Both campaigns' four menu snapshots are byte-identical to R535. All 269 indirect transfer guards were preserved by the source generator. Source layout verification passed; all 59 protected `original_c/` files are unchanged.
- Intermediate fixes: correct branch-label extraction, hexadecimal-literal whitespace in the new test and the adapter's CPU-step budget for the full 1,024-cell scan. Final focused tests passed after correction.

## Next boundary and limitations
`$166C`: original SR/stack sequence, background/vertical-scroll output, queued video-transfer processing and gameplay dispatch. The adapter has not reconstructed the full original register/stack/interrupt context. The live cold adapter still requires the region-zero first-iteration conditions, empty actor list and idle HUD timers; the common counter itself supports nonempty list fixtures. A second DMA transfer remains pending. The game is not playable yet; actor population, input-driven motion, complete gameplay ticks and audible BZT sound remain outstanding. No independent hardware-cycle-equivalence claim. No ROM images distributed.

## Reproduction
Supply independently obtained exact ROMs as `ZT_ROM` and `BZT_3M`; run `make -j3 all`, `make check-bzt-layout`, `bash verification/r536/run_cold.sh gcc`, `bash verification/r536/run_cold.sh clang` and `bash verification/r536/run_regression.sh`. The focused comparison can be built with `gcc -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc -Ioriginal_c tests/test_r536_counter.c src/native_original_counter_1e00e.c -o build/test_r536_counter_gcc` and run with the two ROM paths in retail/BZT order; repeat with Clang. See regression status for completed scope at packaging.
