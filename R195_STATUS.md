# Zero Tolerance — RE #9 R195: external DMA blanking refresh bandwidth

## Provenance

The available R177 archive (Git `1ee6f35`) plus all 17 consecutive R178–R194 source patches recovered the R194 source tree. The original R194 release SHA manifest identifies `14faa018f8742383fe2daeeff87c6a8773d25aae`; the locally reconstructed source checkpoint is `0baab7f`, not the original commit. R194 patch and status hashes match the original manifest. No retail ROM was provided. The 59 files in `original_c/` and three generated game/view/Z80 modules match R177 unchanged.

## Change

R194 reserved 166/204 blanking slots per line for external DMA to CRAM and VSRAM. Genesis Plus GX's `core/vdp_ctrl.c` documents an additional loss of five/six slots to refresh, yielding 161/198 effective words per line: https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c . R195 independently adds a destination-specific slot selector shared by reservation and event execution, skipping five/six evenly distributed slots on blanked lines. The active H32/H40 tables and other operation types are unchanged. No change to CPU game logic, original C, enhancements or audio. Exact refresh phase is explicitly approximate; this is a bandwidth correction, not a claim of cycle-accurate physical bus timing.

## Verification (executed in RE #9)

- New R195 test fails on R194 at the expected completion-line assertion; it passes on R195 with both GCC and Clang.
- R195 covers CRAM/VSRAM, H32/H40, forced display blanking, V28 and V30 VBlank, active-to-blank and blank-to-active frame wrap, DMA end/remaining/read counts, and unchanged VRAM bandwidth.
- 17 standalone targets R179–R195, each under GCC and Clang: 34 PASS results (see `R195_REGRESSION_LOG.txt`).
- R195 ASan+UBSan: passed with GCC and Clang.
- Full game integration was not completed: the recovered archive does not contain the compiled generated-C objects, and the regression build invoking those objects exceeded its command time limit. No R195 gameplay binary is included. Old R177 executables are deliberately omitted from the source ZIP to prevent mistaking them for new builds.
- Retail ROM tests and original hardware comparison remain unperformed.

## Build

`make -j2 all` to compile the PC executables (`build/zt_pc`, `build/zt_pc_clang`). `make -j2 test-r195-dma test-r194-dma` for the relevant standalone tests; `make -j2 test-r194-game` for the playable adapter tests. `make test ROM=/path/to/private/retail.rom` for full suite.

Next targets: Z80/I/O DMA bus arbitration, exact refresh-slot positioning, IRQ/VBlank across long stalls, then original ROM comparison.
