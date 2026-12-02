# Zero Tolerance RE8 — R188

**Latest source release:** R188, built from R187 (`ad857d2`).

- `zt_pc` — rebuilt GCC Linux executable.
- `zt_pc_clang` — rebuilt Clang Linux executable.
- `src/native_menu_vdp.c/.h` — R188 Mode-5 DMA command and FIFO-data adapter.
- `tests/test_r188_dma_command_decode.c` and `tests/test_r188_game_dma_commands.c` — standalone and playable-68000 I/O regressions.
- `R188_STATUS.md` — implementation scope, limitations, results and references.
- `.git/` — project history, no original cartridge included.

Build from scratch: `make -j2 all`. Run new tests: `make test-r188-dma test-r188-game`.

ROM-independent integration and hardware tests passed; **retail ROM 1:1 differential validation is still pending**. The experimental R176 Window-Resolution 3D option and Smooth Presentation remain available.
