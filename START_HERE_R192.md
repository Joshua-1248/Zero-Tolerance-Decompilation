# Zero Tolerance RE #8 — Start here, R192

**Parent:** R191 `6b2c674`. **Latest revision:** R192. Native VDP DMA Fill now advances one scheduled access per transferred byte/word after its FIFO seed drains; DMA Busy and DMA registers reflect partial progress. The original recovered 68000/Z80 routines are unchanged.

- GCC binary: `./zt_pc`
- Clang binary: `./zt_pc_clang`
- Rebuild: `make -j8 all`
- Focused tests: `make -j4 test-r192-fifo test-r192-game`
- Previous FIFO regressions: `make -j4 test-r189-fifo test-r189-game test-r190-fifo test-r190-game test-r191-fifo test-r191-game`
- Full explanation and remaining limitations: `R192_STATUS.md`

**Accuracy boundary:** DMA Copy and 68000-source DMA are still synchronous, blanking access slots are approximations, and a changing display mode during a Fill is not fully cycle-accurate. The retail ROM is not provided, so complete original-game differential testing remains outstanding.

All existing native PC enhancements—including Smooth Presentation and experimental Window-Resolution 3D—remain available. The complete archive includes the repository history, both Linux executables and reusable original-code object files; no retail ROM.
