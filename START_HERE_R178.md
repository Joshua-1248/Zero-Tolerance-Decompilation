# Zero Tolerance RE #8 — R178

**Continue from R178**, direct child of R177 (`1ee6f35`).

- **Fidelity fix:** sprite collision/overflow follows original 68000 scanline time (not merely a late status read or VBlank). Blanked scanlines are consumed without inventing sprite events.
- **Gameplay and original code:** unchanged; existing R176 native-resolution wall option, Smooth Presentation, cheats, audio and intro all retained.
- **Linux:** `zt_pc` (GCC) and `zt_pc_clang` rebuilt from the included source. No retail ROM bundled.
- **Regression:** `make test-r178-sprite`, `make test-r177-raster`, then the inherited hardware and gameplay suites. A retail-ROM comparison requires the user-supplied unchanged retail ROM.
- **Known gaps:** the actual original IRQ4 handler, exact DMA/FIFO stalls, and pixel-clock sprite evaluation have not been recovered/validated.

See `R178_STATUS.md` for test coverage and limitations.
