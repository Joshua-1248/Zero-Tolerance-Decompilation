# Zero Tolerance — RE #6 R133

## Native Linux executable: automatic original retail-ROM discovery

Put your own verified 1994 **2 MiB** Sega Genesis retail ROM in the **same folder as the binary**. No fixed filename or extension is needed. The program scans the binary's actual directory (using `/proc/self/exe`, not the shell's current directory), checks file size and SHA-256, and calls the existing atomic, SHA-256-verifying ROM loader on the discovered path.

GCC binary: `build/zt_pc` or the convenience copy `zt_pc`.
Clang binary: `build/zt_pc_clang` or the convenience copy `zt_pc_clang`.

```bash
./zt_pc
./zt_pc_clang --world 1 --level 0 --gui
./zt_pc --rom '/optional/path/to/your/original.rom'
```

If using the binary in `build/`, place the ROM in `build/`; if using the binary in the main R133 directory, place the ROM there. An explicit `--rom` argument takes precedence.

SHA-256: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

Run the ROM-free tests: `make test-rom-discovery` (discovery + CLI checks). Rebuild with `make clean && make -j8 all`.

**NOT PLAYABLE.** Both binaries are native C diagnostic builds pending full renderer/gameplay/audio reconstruction. No game ROM is included.

See `R133_RECOVERY_STATUS.md` for implementation/test specifics. The ZIP's `R133_GIT_HISTORY.bundle` preserves development history.
