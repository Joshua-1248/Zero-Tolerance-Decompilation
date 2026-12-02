# R403 — Shared host settings, controls and enhanced presentation

Production `zt_pc` (GCC) and `zt_pc_clang` (Clang) both rebuilt. Same executable, process and X11 window as R402. No companion executable. Original reconstructed sources and ASM unchanged.

## Changes

* F12 uses the actual host overlay, menu navigation and capture handling during a match. Match simulation pauses while open; return-to-main-menu is redirected to the live match lifetime. Audio mute and volume follow live host settings. Campaign-only cheats, save/load, equipment panel and multiplayer topology edits remain unavailable in a running match, rather than mutating the parked campaign.
* Player 1 uses the host controller instance and live Original/Modern controls. Modern controls feed independent analog motion through original targets and motion/collision code, including stick deadzones and direct analog yaw. Additional players use the same controller adapter with independent devices and profiles (`zt_player2_controls.cfg`, `zt_player3_controls.cfg`, `zt_player4_controls.cfg` in the working directory, using the same format as `zt_modern_controls.cfg`). Default secondary keyboard profiles may overlap primary bindings; adjust these profile files as needed. The F12 controls editor edits the primary profile; secondary profiles are loaded at match startup.
* Responsive Movement and Disable Player Knockback settings are passed into committed match movement/injury. Quick Turn and Previous Item/Weapon have edge-triggered paths. These new gameplay enhancement branches are compiled and wired, but not independently differential-tested in this release.
* Original host viewport scaler, per-view VDP ownership and render traces, source-aware gradient/stripe/checkerboard filtering, and existing high-resolution world workers and HUD/weapon asset loaders are reused. Smooth Presentation interpolates per-view camera pose between committed ticks, snapping across floor/map discontinuities. Each viewer uses separate trace/result state and native automap/smooth automap, including full-floor zoom. F12 uses the same host upload path.
* Expanded inventory still selected at match startup. Audio mix follows viewer 1/Spycam.

## Verification

Both standard binaries passed two consecutive live Xvfb matches using a private verified retail ROM, same window ID and process set, two independent players moving and firing, F12 overlay, persisted mute, return to play, zoom key and resize, and return to frontend. The live tests use remapped P1 fire `g` and enable window-resolution 3D, smooth presentation, smooth automap, gradients, checkerboard removal and vertical stripe removal. Both per-view existing 3D overlay workers completed with nonzero geometry pixels. The included reference HD pack has no edited replacement artwork, so these runs do not prove that a user-supplied replacement pack renders correctly. Both compilers passed native controls and scaler fixtures, R370 coordinator, R371 Spycam and 2,304 R388 movement/tile comparisons, as well as movement/injury transaction fixture. Logs in verification/r403.

## Remaining limitations

Physical controllers not available in this environment; shared host control fixtures are synthetic. Independent secondary-player profile editing in F12, full equipment toggle/debit and Quick Kick support, live inventory mode conversion, full native HUD parity, inter-map transitions, stabilization parity, projectile attribution and Co-Op friendly-fire edge cases are not complete. Title-specific enhancements are not gameplay features. No claim of completed multiplayer or universal enhancement compatibility. Do not treat disabled campaign-only actions as implemented multiplayer actions.
