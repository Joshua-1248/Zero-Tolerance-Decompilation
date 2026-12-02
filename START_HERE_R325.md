# Zero Tolerance RE #12 R325 — Quickload from any normal game screen

Run `zt_pc` or `zt_pc_clang` with the exact retail ROM beside the executable (or pass `--rom`). Both report R325. F5 quicksaves during gameplay; **F9 quickloads from startup, the title/menu, character selection, active gameplay or the open F12 menu**. You no longer need to start a campaign just to load a save. Configurable keyboard/gamepad bindings remain under F12 > Preferences > Quicksave / Quickload bindings. Binding capture itself has priority, so finish/cancel it before loading.

The same `zt_quicksave.dat` file in the working directory is used. R325 retains the R324-v1 save format and can load matching R324 saves made with the same compiler. Keep compatible gameplay enhancement and cheat settings; the load rejects missing, corrupt, incompatible or wrong-ROM files. No cross-compiler or arbitrary future/older revision compatibility is promised. Do not load untrusted files. No automatic overwrite of config files on load. F5 remains campaign-only.

R325 validates the snapshot and constructs a new game runtime without touching the old menu/game stack. It binds the expanded inventory in the new game thread, skips the already-completed first loop-head bookkeeping, resumes the original $1442 code, and follows the original $E14 branch to $976 if gameplay returns. Old runtime is stopped only after replacement reaches a VBlank. Presentation caches and old audio device are discarded; volume preferences remain. Save format unchanged. Original password system and other features retained.

See R325_STATUS.md for test evidence and limits.
