# RE #8 — Start here: R169

Continue only from **R169**, the direct descendant of the full **R168**
release commit `612c66f`. The included `.git` directory preserves all R165–R169
history; the original recovered C and 68000/Z80 generated modules are intact.

Read `R169_STATUS.md` for implementation details, tests and remaining limits.
The included `zt_pc` and `zt_pc_clang` are rebuilt native Linux executables.
The ZIP does **not** include the retail Zero Tolerance ROM.

Build using `make -j2 all`. Run `make test-r169-dma test-r169-game` for ROM-free
checks or `make test ROM=/path/to/your/retail.rom` for ROM-backed tests.

New feature scope: Genesis Mode-5 DMA (68000 bus source, VRAM fill/copy)
with exact logical byte/word operations, not yet cycle-exact FIFO/raster
scheduling. Existing PC enhancements and smooth-presentation options remain.
