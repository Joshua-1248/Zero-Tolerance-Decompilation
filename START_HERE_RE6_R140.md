# Zero Tolerance RE #6 — R140

This is a **development build, NOT the playable game**. The original 1994 Genesis title/main menu does not yet display.

Native Linux binaries: `zt_pc` (GCC), `zt_pc_clang` (Clang). Place the user-owned exact 2 MiB retail ROM beside either executable; it is automatically detected by its SHA-256. Normal launch follows the incomplete original menu startup and will currently report an unsupported callback. Use `--play` only for the separate incomplete movement/graphics diagnostic.

Read `R140_SMD_DGX_AND_MENU_RECOVERY_STATUS.md` for native source changes, verification, remaining limitations and the supplied debugger's Linux build/capture workflow.

To rebuild: `make -j8 all`; to run ROM-free tests: `make -j8 test-native-raster`.

Original R91 C/header files have not been modified. No retail ROM is included. No emulation or static recompilation is linked into the native executables.
