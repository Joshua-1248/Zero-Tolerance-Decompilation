# Zero Tolerance — RE #6 R131

The newest **native C development** continuation of RE #6 R130, faithful to
original recovered Motorola 68000 instructions. NOT a playable PC game.
No retail ROM or redistributed cartridge assets are included.

- GCC native Linux executable: `build/zt_pc`
- Clang native Linux executable: `build/zt_pc_clang`
- Source: `src/` and original R91 translations in `original_c/`
- R131 renderer modules: `src/native_raster_r59_span.[ch]` and
  `src/native_raster_r59_advance.[ch]`
- ROM-free tests: `make clean all test-native-raster`
- Optional retail-ROM differential harness: `tests/test_r59_continuation_original_68k.c`
- Git history included as `R131_GIT_HISTORY.bundle` at ZIP root
- Detailed scope, test evidence and remaining blockers: `R131_RECOVERY_STATUS.md`

The native code neither links nor embeds Unicorn/emulation. Drawing callbacks
are not invented; native raster integration remains in progress.
