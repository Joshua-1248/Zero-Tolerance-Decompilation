# Zero Tolerance RE #8 — start here (R189)

Latest revision: R189 on top of R188 `f00627e`.

This package includes the preserved Git source history, the original recovered game modules, GNU GCC and Clang Linux builds, and the ROM-independent tests. **No retail Genesis ROM is distributed.**

R189 implements CPU-clocked four-word Genesis VDP FIFO occupancy and FULL/EMPTY status, and stalls the reconstructed Motorola 68000 when its FIFO is full. H32 and H40 active-display slots are based on Genesis Plus GX timing; blanking positions and memory commit timing remain approximate/incomplete. The former four-word data latch for DMA Fill remains intact.

Use `make -j2 all` for both native Linux builds, `make test-r189-fifo test-r189-game` for R189 hardware unit/integration tests, and `R189_STATUS.md` for validation, limitations and remaining 1:1 work. The original 68000/Z80 game source has not been edited.
