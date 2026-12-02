# RE #6 R144 — Start here

The latest native source is R144. Build the original C gameplay engine with GCC or Clang using `make -j8 all`.

`zt_pc` and `zt_pc_clang` look for the exact verified 2 MiB retail cartridge ROM beside the executable (SHA-256 validated); `--rom /path/to/file` remains supported.

**Do not expect the actual title/main menu yet.** The original graphics builder and profile image/text upload are now native, but the correct original frame-delayed palette/animation routine at `$01F85E` and the subsequent interactive presentation are not integrated. `--play` remains a separate movement/map diagnostic and is not the actual game.

See `R144_FULL_SWEEP_STATUS.md` for implementation, differential verification, and next original dependency. Original C/header files from R91 are untouched. Final engine remains native C.
