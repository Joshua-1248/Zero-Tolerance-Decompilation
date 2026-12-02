# Zero Tolerance — RE #6 R134

**Native Linux development build — NOT PLAYABLE.** This archive contains both GCC and Clang Linux executables, original-reconstructed C modules, host code, ROM-independent tests and Git history. It contains **no original Sega Genesis ROM**.

## ROM autodetection (preserved from R133)

Place your own **exact verified 2 MiB 1994 retail ROM** beside the native Linux executable. The executable checks the ROM size and SHA-256, independent of filename and current working directory. Use `--rom /path` to override automatic detection. Put the ROM beside whichever executable you actually run.

```
./zt_pc
./zt_pc_clang
./zt_pc --rom /private/path/ZeroTolerance.bin
```

`build/zt_pc` and `build/zt_pc_clang` are alternate copies and work the same way. If run from `build/`, the ROM must be beside the binary in `build/` (unless using `--rom`). The current window is still only a diagnostic inspector.

## New in R134

The original 68000 raster column's R131 span math, R132 dispatches and complete 80-row byte-copy callback are now joined in bounded native C, with original upper/lower drawing order and stack-restored register semantics. This is a renderer building block **not yet called by a complete first-person game renderer**. Review `R134_RECOVERY_STATUS.md` and `src/native_raster_r59_column.[ch]`.

```
make clean
make -j8 all test-native-raster test-rom-discovery
```

For the original-ROM-only developer differential test, see `R134_RECOVERY_STATUS.md`. No emulator is linked into either native game executable.
