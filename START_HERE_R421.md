# Zero Tolerance RE #15 R421

Read `R421_STATUS.md` first: native stage migration, not complete single-player/multiplayer coordinator unification.

Linux x86-64 executables `zt_pc` (GCC) and `zt_pc_clang` (Clang) are freshly built. Verify with `sha256sum -c R421_BINARY_SHA256.txt` and `./zt_pc --version` / `./zt_pc_clang --version`. Use your own verified 2 MiB ROM, not supplied in this package. Existing run instructions and control files remain unchanged. `make build/zt_pc build/zt_pc_clang` rebuilds both.

Run the regression targets in the Makefile (`test_r421_native_nav`, `test_r421_native_lift`, `test_r421_radio`, `test_r416_doors`, `test_r416_retail_doors`, `test_r420_shared_tick`, with `_gcc` or `_clang` suffix and `build/` prefix); each executable accepts the ROM path. See `verification/r421/`.
