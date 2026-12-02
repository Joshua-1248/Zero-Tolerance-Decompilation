# Zero Tolerance RE #18 — R537

## Baseline and scope
R536, July BZT prototype, first region-zero cold-start gameplay iteration. One engine; common behavior in shared source, BZT-specific adaptation in `src/bzt/`. Underground unchanged.

## Implemented
- Shared original scroll arithmetic at retail $15F8 / BZT $1672, sprite queue reset at $1634 / $16A4, animation tick setup at $23C2 / $22A6 and 48-byte byte-identical animated-tile record loop at $23D2 / $22B6. Five retail split-entry wrappers preserve the existing native dispatch. The generator checks those exact wrappers and retains all 269 original indirect transfers.
- BZT first-frame continuation at $166C reuses the native VDP, shared scroll and sprite reset, original retail R40 queued DMA consumer (the live cold path only accepts an empty queue), and shared animation prefix/loop. After the original first VBlank the next explicit boundary is $15002, the BZT-specific animated-tile callback. The original full guest SR/stack and pad/interrupt context are not reconstructed here. One raster DMA request remains pending.
- All five characters reach the new boundary on both compilers; initial counter 17, scroll word FFE0, sprite queue FF0044, count 1, gameplay tick 1. The final cold tests report animation count/record state 42. All four menu hashes match R536.

## Validation
Both actual ROMs used. Per compiler: 65,536 exact retail and 65,536 relocated BZT scroll states, 4,096 queue resets, 4,096 retail and 4,096 BZT tick prefixes, 8,192 retail and 8,192 BZT animation lists. Focused ASan/UBSan passed. Both final production builds and final cold-start checks passed; `make check-bzt-layout` passed. 970/973 existing C/header/include files unchanged, all 59 protected original_c files unchanged. Quick-turn and bot-combat tests passed both compilers. See host-regression snapshot for the completed scope; full suite not claimed unless explicitly recorded as completed. Initial generator failure was resolved by recognizing five exact shared animation wrappers rather than requiring old tail transfers.

## Limitations and next target
BZT stops at $15002; no completed input-driven gameplay tick, nonempty live actor simulation, complete guest register/stack/interrupt context, populated live DMA queue support, or audible audio. The original physical controller handshake is not yet reconstructed in this adapter. Functional tests are not an independent hardware cycle-exact comparison. No ROM images distributed.

## Reproduction
Supply exact retail and July BZT ROMs via ZT_ROM and BZT_3M. Run `make -j3 all`, `make check-bzt-layout`, `bash verification/r537/run_cold.sh gcc`, `bash verification/r537/run_cold.sh clang`, and `bash verification/r537/run_regression.sh`. For focused tests compile `tests/test_r537_frame.c` with GCC or Clang (`-O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc -Ioriginal_c`) and supply retail then BZT ROM paths. Logs are under verification/r537.
