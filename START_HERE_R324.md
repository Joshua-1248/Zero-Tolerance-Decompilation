# Zero Tolerance RE #12 R324 — Quicksave and Quickload

Run `zt_pc` (GCC) or `zt_pc_clang` (Clang), with your verified retail ROM beside the executable or pass `--rom`. Both report R324. No revision suffixes.

## Use

- During active campaign gameplay, press **F5** to quicksave and **F9** to quickload. One slot is saved to `zt_quicksave.dat` in the current working directory (normally the game folder). F5 replaces the previous quicksave only after a complete temporary file has been written and flushed. Copy this file somewhere else if you want to keep multiple saves.
- Open F12 > Preferences > Quicksave / Quickload bindings. Up/Down selects the action, Tab switches Keyboard/Gamepad, Enter captures the selected binding, Delete unbinds it, Esc backs out. Both Original and Modern controls use these host actions. Gamepad defaults are unbound; use a spare button or axis that is not bound to gameplay. Bindings are saved in `zt_modern_controls.cfg`.
- The window title and terminal report save/load completion or rejection. Operations execute at the next original gameplay-loop boundary, not in the middle of an original instruction or during menus.
- After exiting the game, start it again with the same executable and gameplay settings. Start a real campaign (any character/floor), then press your Quickload binding. The saved floor, character, and state replace the current campaign at a safe original loop head. Loading directly from the title/character-selection screen is not implemented.

## Compatibility and limits

Keep the same R324 compiler build, ROM, Extended Inventory mode, Responsive Movement, knockback, Player Pain Sounds, cheats, Smooth Presentation, high-resolution/3D capture and frame-stabilization settings when loading. The save uses revision- and compiler-bound native data encoding, not a portable interchange format; switching between GCC and Clang or revisions is not supported. Save files contain the exact ROM SHA-256 identity and a SHA-256 corruption check. This is not an authentication or sandbox mechanism; load only trusted locally generated saves. A rejected load does not overwrite the running game. The original nine-character password system is unchanged.

The saved state includes original work RAM, CPU/Z80 registers and clocks, native VDP/VRAM/palettes, pending audio events and chip synthesis state, expanded inventory bank, renderer cadence and logical render snapshots. Audio output buffers and renderer worker caches are discarded/recreated rather than storing host device handles, callbacks, locks or pointers. Debug profiling, WAV recording, noncampaign demo and unsafe in-flight transaction contexts are rejected. No physical controller or complete natural campaign coverage is claimed.

See `R324_STATUS.md` and `verification/r324/` for the actual tests. Original R323 inventory synchronization, responsive movement, preferences and crash diagnostics remain in place.
