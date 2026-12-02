# Zero Tolerance — RE #6 R132

RE #6 continues manual 68000-to-native-C reconstruction from R131, without
an emulator engine, static recompiler, or ROM redistribution.

**NOT PLAYABLE.** The two Linux binaries are native development/diagnostic
programs. The X11 interface is a reconstructed map inspector, not gameplay.

- GCC Linux binary: `build/zt_pc`
- Clang Linux binary: `build/zt_pc_clang`
- Native C additions: `src/native_raster_r59_dispatch.[ch]`,
  `src/native_raster_r59_copy.[ch]`
- New ROM-free tests: `tests/test_native_r59_dispatch.c`
- New ROM-dependent differential harness:
  `tests/test_r59_dispatch_original_68k.c` (not executed in this environment)
- `make clean all test-native-raster` for a no-ROM test suite.
- `R132_RECOVERY_STATUS.md` for precise source coverage and remaining blockers.
- R132 Git history bundle is included at archive root; restore with
  `git clone R132_GIT_HISTORY.bundle <directory>` if needed.

Old imported R91 C/header sources remain unchanged. Original retail ROM is
not included and must be supplied separately for original-hardware parity.
