# Zero Tolerance — RE #6 R130

This is a native-C **development** continuation of the R129 handoff. It is
NOT playable and does not include the copyrighted 2 MiB original ROM.

- Linux GCC binary: `build/zt_pc`
- Linux Clang binary: `build/zt_pc_clang`
- Complete native and imported R91 C/H source: `src/`, `original_c/`
- R130 original-address translation: `src/native_raster_r59_slope.[ch]`
- Test sources: `tests/`; ROM-free test: `make test-native-raster`
- Full offline Git history: `R130_GIT_HISTORY.bundle` (at ZIP root)
- Precise status, tests, limitations: `R130_RECOVERY_STATUS.md`

To build both Linux binaries: `make clean all`.
To run all R130 ROM-independent tests: `make test-native-raster`.
To run original-ROM tests: supply your own verified cartridge ROM as shown
in `R130_RECOVERY_STATUS.md`. Never copy ROM bytes into release archives.

Retain original 68000/Z80 instruction behavior exactly. Emulators may serve as
reference/differential-testing tools only; not as the native game runtime.
