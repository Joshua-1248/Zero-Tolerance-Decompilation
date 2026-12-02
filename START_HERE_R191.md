# Zero Tolerance RE #8 — Start here, R191

**R191** continues **R190 (`e45bfe7`)**. The R190 delayed Mode-5 FIFO memory commits are preserved; the new change makes a **DMA Fill seed** wait for its FIFO drain rather than updating VRAM/CRAM/VSRAM immediately.

- Native PC executable (GCC): `./zt_pc`
- Native PC executable (Clang): `./zt_pc_clang`
- Full build on Linux: `make -j4 all`
- Focused verification: `make -j2 test-r191-fifo test-r191-game`
- Regression verification: `make -j4 test-r188-dma test-r188-game test-r189-fifo test-r189-game test-r190-fifo test-r190-game`
- Detailed implementation/limitations: `R191_STATUS.md`

**Accuracy boundary:** The seed is FIFO-scheduled, but the bulk fill happens all at once when that entry drains. DMA Copy and 68000 DMA remain synchronous; FIFO/DMA bus contention, refresh slots, level-4 interrupt dispatch and ROM differential verification remain outstanding. This revision does **not** claim 100% original-game parity.

**Code discipline:** Original/recovered game routines and PC enhancements are not modified or removed. R176 Window-Resolution 3D is still an experimental option. No retail ROM is packaged. Git history and both complete Linux builds are included in the distribution ZIP.
