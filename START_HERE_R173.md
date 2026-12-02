# Zero Tolerance RE #8 — R173

**Latest full-source checkpoint:** R173, based *directly* on R172 `c2d773e`.

Read `R173_STATUS.md` first. This pass updates the original Genesis VDP status register's vertical interrupt occurrence and interlaced odd-field flags, while retaining previous framebuffer, DMA, smooth presentation, audio, gameplay, cheats and controls code.

- Linux GCC executable: `build/zt_pc`
- Linux Clang executable: `build/zt_pc_clang`
- Build from source: `make -j4 all`
- New ROM-independent tests: `make test-r173-status test-r173-game`
- A verified 2 MiB retail ROM is needed for game ROM/hardware comparisons. No copyrighted ROM is included.
- `git log` and the source-only R172 → R173 patch show the exact edits.

Do not regress to R164/R165/R171 or replace any newer executable with an older build.
