# Zero Tolerance RE #6 R148 — Original front end, still incomplete

1. Place your **exact original** 2 MiB Genesis retail ROM next to `zt_pc` / `zt_pc_clang` (the filename is unrestricted); the game verifies its SHA-256 automatically.
2. Run `./zt_pc` or `./zt_pc_clang` with no arguments.
3. You will see the **original cartridge intro graphics and text**, with original palette fades. The first briefing advances to its second original ROM screen when the text sequence finishes; Enter/Start skips the briefing to the recovered character-selection stage.
4. In character selection, Up/Down navigates, Enter/Start confirms a permitted selection. Valid confirmation now completes the original palette fade, then the window closes because **the gameplay scheduler is not implemented**. Escape closes the window.

This is a native C reconstruction-in-progress. It does **not** yet show the fully operational original New Game / Options title interface or play the original campaign. Original Z80 music/sound synthesis is also pending. `--play` remains a diagnostic development viewer.

See `R148_FRONTEND_CONTINUATION.md` for verified routines and testing details.
