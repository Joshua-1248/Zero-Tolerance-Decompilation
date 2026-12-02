# Zero Tolerance RE #6 R143 — Full Sweep

**Original cartridge menu remains incomplete. This is NOT playable.**

Both Linux native executables are built from original 68000/Z80 behavior manually reconstructed as C. SHA-256 ROM autodetection works; place your original 2 MiB retail ROM beside `zt_pc` or `zt_pc_clang`, or provide `--rom`.

**Normal launch now performs original $29DA graphics staging, original $1D46 video mode selection, original palette/scale effects, then original $C6362 menu controller VDP preparation.** It stops truthfully at the missing original `$0C6520` graphics builder. It does **not** display or navigate the original menu.

See `R143_FULL_SWEEP_STATUS.md` for coverage, test results, limitations and the next verified dependencies. See `reports/R143_MENU_GRAPHICS_DEPENDENCIES.md` for the first static call-site audit of `$0C6520`.

The release includes source, GCC and Clang Linux executables, original-code differential test sources, full source history in `R143_GIT_HISTORY.bundle`, and SHA-256 checksums. It does **not** include the ROM, an emulator engine or a developer Unicorn library.
