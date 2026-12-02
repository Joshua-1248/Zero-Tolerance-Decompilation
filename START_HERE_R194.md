# Start here — Zero Tolerance RE #8 R194 full sweep

- **Direct parent:** R193 `4905cb8`. See `R194_STATUS.md` for exact scope and limitations.
- **What changed:** ROM/RAM-to-VDP DMA now reads and writes at VDP memory-access slots and stalls the reconstructed original 68000 while DMA owns its source bus. Work-RAM aliasing and safe I/O-source callback handling are included.
- **Linux executables:** `./zt_pc` (GCC) and `./zt_pc_clang` (Clang); required user-owned cartridge content is **not included**.
- **Key tests:** `make test-r194-dma test-r194-game`. For broad regression results, see `R194_REGRESSION_LOG.txt` and `R194_SANITIZER_RESULTS.txt`.
- **Existing PC options:** cheats, modern controls, Smooth Presentation, and Window-Resolution 3D remain available.
- **Source protection:** the `original_c/` directory and the original generated 68000/Z80 C translation modules are unchanged. Review only `src/native_menu_vdp.c`, `src/native_menu_vdp.h`, `src/native_game_r158.c`, new tests and Makefile.
- **Remaining accuracy:** blanking refresh slots are approximated; original CPU IRQ4 handler and retail ROM parity remain unverified. Do not treat this as a 100% 1:1 port.
