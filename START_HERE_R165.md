# START HERE — R165 — BASED DIRECTLY ON CLAUDE R164

This is not a stripped or older source branch. The direct Git parent of R165 `4632568` is Claude's R164 `10ec04c` (whole original 68000 program and original Z80/YM2612/PSG/DAC/ALSA audio). Run `git log -3 --oneline` to verify.

Linux native executables in this folder: `./zt_pc`, `./zt_pc_clang` (both R165 recompiled). Supply your own legitimate 2 MiB retail Genesis Zero Tolerance ROM. No retail ROM is distributed.

`./zt_pc --rom /path/to/your/ROM`
`./zt_pc_clang --rom /path/to/your/ROM`

F12 -> Cheats: Infinite Health, Infinite Ammo, Invincibility.
F12 -> Enhancements: Disable Player Knockback, Skip Individual Intro Parts, etc.

See `R165_STATUS.md` for verification and limits.

Build from source with `make -j2 all`. Run tests with `make test ROM=/path/to/retail/ROM` and `make test-r165-x11 ROM=...`.
