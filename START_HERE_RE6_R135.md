# Zero Tolerance — RE #6 R135

**Development build only; NOT PLAYABLE.** Includes full native C source,
GCC Linux `zt_pc`, Clang Linux `zt_pc_clang`, tests, Git history and no ROM.

The original R59 raster scan can now draw every clipped column to the
**original-addressed** 10,240-byte RAM destination with depth-table reads,
ROM or two-bank RAM source, source-bank wrap, original vertical copy callbacks
and full D0/D1/D2/D5/A0/A4/A5 stepping. This is not yet a game viewport.

Run the binaries in this folder with your *own* exact retail ROM beside them:

```
./zt_pc
./zt_pc_clang
./zt_pc --rom /path/to/your/original/ZeroTolerance.bin
```

The exact 2 MiB ROM is auto-discovered by SHA-256 from the executable's own
directory, independent of filename. The older diagnostic application window
is still a map/tile inspector, not gameplay.

ROM-free checks:

```
make clean
make -j8 all test-native-raster test-rom-discovery
```

Original retail-ROM differential (prepared, NOT run here):

```
make test-original-r135-scan ROM=/private/ZeroTolerance.bin \
     UNICORN_INCLUDE=/tools/unicorn/include \
     UNICORN_LIBDIR=/tools/unicorn/build
```

See `R135_RECOVERY_STATUS.md` for original RAM addresses, audited instruction
provenance, test limitations and remaining engine blockers.
