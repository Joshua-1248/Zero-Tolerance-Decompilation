# RE #18 R535 — initial BZT visible frame, shared video transfer

Baseline R534. Shared implementation first. New BZT-only adaptation is in `src/bzt/`. No Underground work or ROM distribution.

## Production

The common `src/native_shared_video_transfer_r535.h` consolidates the exact CRAM-clear/request block, the scroll-clear body's VDP writes, the two seven-word raster DMA command sequences, the original sound request/status/release body, the gameplay palette step routine, and its 32-longword CRAM upload. The existing retail register-level functions invoke these helpers, including the original DMA split-entry boundaries. R362 still reports 269 guarded transfers across 179 sites. See ROM audit for correspondences; the frame-counter wait and complete Z80 request/release wrappers are compared but not themselves unified. The original `original_c/` tree is unchanged.

The BZT adapter begins at `$13A0`, clears CRAM and scroll-table words, requests two transfers via `$FF0002=2`, and enters `$13C4`. The frontend drives two subsequent host VBlank events, decrementing the request as in the original IRQ, using the original zero-busy Z80 DMA handshake and the shared VDP DMA model (5,120 bytes per event at VRAM `$0020` and `$1420`). The original `$13CC/$13D0` writes follow, then `$13D8` calls `$1C42`. The gameplay fade uses the original palette pointer and per-component state (BZT layout +2 relative to retail), and the shared retail fade step. All five starts reach `$13E0` in 43 fade events, palette selection `$97BA0`. The ROM's two `$09AE` colours have ignored bit 8 set; the original component masks produce `$08AE`. Tests compare the actual supported colour bits, not unused bits. Final CRAM and full uploaded raster are verified. Native 320x224 capture is supplied separately. The initial scene has no live actors; sprite queue transfer and full gameplay are unfinished.

## Validation

Both genuine ROMs used. GCC and Clang production builds completed, report R535, and were copied to archive root. Each compiler: 4,096 exact CRAM-clear comparisons, 4,096 scroll-clear comparisons, 4,096 palette-upload comparisons, 4,096 retail palette-step comparisons and 4,096 relocated BZT palette-step comparisons against R534's translated C, 32 split DMA command sequences compared to actual ROM immediate words. Each compiler completed all five cold starts (129 rays, 128 populated depth columns, 10,240 raster bytes with FNV-1a `1a3dc8a9`, 100 automap tiles, two 2,560-word DMA transfers, 43 palette frames, 64 masked CRAM words). Clang ASan/UBSan passed focused tests. Four menu frame hashes match R534. See final regression log for scope/status. Source integrity: 297/303 existing src/new/original_c C/header/include files byte-identical; all 59 original_c entries unchanged. Layout check passes.

## Limits

Functional host-frame reconstruction only: no complete original guest register/stack context, no complete IRQ body or independent cycle-exact hardware execution. The BZT cold adapter admits the zero-busy, zero-special-effect path; busy Z80 retry, nonempty actors/special queues, full sprite transfer, gameplay loop, and audio playback remain outstanding. ZTU and June BZT remain unintegrated. The next BZT call is `$9813A` at `$13E0`; its region-3-specific first comparison must be respected. Do not jump past unknown gameplay initialization. An intermediate overly strict palette-mask validation was corrected against the actual ROM, and a focused-test indentation warning was fixed before validation.

## Reproduction

```
make -j5 all
make check-bzt-layout
export ZT_ROM='/path/to/retail.bin' BZT_3M='/path/to/July-BZT.bin'
for cc in gcc clang; do
  "$cc" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r535_video.c -o build/test_r535_video_$cc
  build/test_r535_video_$cc "$ZT_ROM" "$BZT_3M"
  bash verification/r535/run_cold.sh "$cc"
done
bash verification/r535/run_regression.sh
```
