# R145 source handoff

See `R145_FULL_SWEEP_STATUS.md` for the complete work, tests, limitations, and next native boot tasks.

This archive contains complete source and **both** Linux binaries. Place your own exact retail ROM in the same directory as the `zt_pc` or `zt_pc_clang` executable; SHA-256 autodetection still works.

**Do not install expecting a playable game.** Normal startup still reports the unfinished original `$000804` controller sampler and exits. For the first cartridge-authored image, use the *diagnostic-only* `--preview-menu` or `--dump-menu-frame capture.ppm` option. It shows the source-backed Marine character-selection screen as presently initialized, not the real power-on title or New Game/Options menu.

The R145 host VDP renderer presents native ROM-derived graphics, not fabricated menu artwork, but remains partial. X11 2× is screen scaling, not higher 3D internal resolution. The long-term engine remains C, without console emulation as the game runtime.
