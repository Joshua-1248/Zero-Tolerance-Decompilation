# R324 — Persistent gameplay checkpoints and bindings

Parent: R323. Retail ROM external, SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

- Production `$1442` hook consumes a one-shot host request while game-thread state is safe. The same verified original `$E14` return/stack position is required. Save/restore does not copy the host C call stack. Cross-floor/character restoration is permitted only at this equivalent campaign boundary.
- `native_quicksave_r320.c` extends the in-process checkpoint model with disk encoding. A bounded file, revision/compiler/endian tag, ROM identity, SHA-256 checksum, exact length, selected structural checks, and compatible options are verified before mutation. File save uses a same-directory temporary file, fflush/fsync and atomic rename; parent-directory fsync for power-loss durability is not implemented. Pointer-free selected fields/native chunks; not cross-build ABI stable. Local trusted saves only.
- Captures smooth renderer cadence/map/snapshots and stabilization state in addition to original R320 fields; invalidates old trace and asynchronous host caches after loading. Audio output ring flushed; host handles and locks stay live.
- F5/F9 defaults, configurable host keyboard/gamepad bindings under Preferences, independent of control scheme; no default gamepad binding. Title and stderr notifications. A single quicksave slot in working directory.
- Normal release targets build current code, root filenames `zt_pc` and `zt_pc_clang`.

## Tests actually run

- `make test-r324-disk ROM=...`: both compilers, four combinations of original/extended inventory and combined Smooth Presentation + Window-Resolution 3D + stabilization Off/On. 32 exact replay heads per compiler (eight per mode), corruption and option mismatch rejection. Expanded modes populate all 14 types using injected original pickup routines, not natural collection. Both original and extended modes save after a real floor transition (fixture places player at the retail transition tile); after fresh game instance with different character/floor, the save restores exact digest and plays 90 more VBlanks. Not exhaustive cross-world/character-death restoration tests. Digest covers RAM, VDP, CPU, Z80, audio chip and event state, and inventory slots/cursor. It does not compare every host presentation pixel.
- `make test-r324-off ROM=...`: 1,500 VBlanks per compiler; same exact R323 original-mode hashes across all five characters.
- Live X11 tests using actual standard-named release binaries, expanded inventory, Modern Controls, native rendering. F5 creates the file; F9 restores visible HUD; altered file rejected; F12 rebinding F6/F10 changes behavior. Separate process-restart test results recorded in `verification/r324/x11-restart-*.log`.

Original runtime source and ROM-derived game/view/Z80 generated translation files retained. This revision does not claim that the earlier spontaneous inventory crash has been reproduced or fixed. No physical gamepad, complete natural campaign, live ALSA audio-output continuity or cross-compiler save transfer tested.
