# RE #19 R542 — shared host and multiplayer setup

Baseline R541. This is a common host refactor, not a new BZT gameplay milestone. All original-C files are unchanged. Both GCC and Clang production executables are freshly linked from the R541 verified engine objects and recompiled changed translation units. Original ROMs are not distributed.

## Implemented

- One host configuration loader (`zt_host_config_load`) for the retail startup and character selection paths and both prototype frontends. Same `zt_controls.cfg`, `zt_modern_controls.cfg`, `zt_video.cfg`, `zt_enhancements.cfg`, `zt_cheats.cfg`, `zt_preferences.cfg`, `zt_audio.cfg`, `zt_multiplayer.cfg` in the current working directory. Common audio config parsing.
- One F12 latch/toggle handler for retail, existing in-process multiplayer and both prototypes. Opening/closing with F12 consistently returns to the root, clears capture, resets the gamepad edge latch, and callers clear keyboard input. Escape still navigates back.
- One original Genesis keyboard mapping, matching the gamepad enum U,D,L,R,B,C,A,Start. BZT previously inverted A and B on keyboard. Z=A, X=C, C=B across all builds; the non-retail Space alias is removed to preserve the retail original mapping.
- Existing multiplayer settings pages accessible from F12 > Enhancements > Extended Main Menu / Multiplayer > Multiplayer Options in both prototypes. Human counts, bots, roster selection, mode, rules and spycam bindings use the existing common `ZtMpSetup` storage and editor; no BZT copy. This changes shared setup configuration, not prototype gameplay.
- Both BZT profiles explicitly disable prototype level selection and live multiplayer start, including keyboard left/right edit bypass. Unsupported enhancement actions are labeled not integrated. June Music/Voice menu is visible but unavailable, since the July RAM option adapter is not verified for June.
- Existing retail native multiplayer entry verifies the exact retail SHA-256, rather than assuming all 2 MiB ROMs are retail. This rejects the 2 MiB June prototype, 3 MiB July prototype, and modified retail ROM before any retail-specific offsets are used.

## Verified in this sweep

GCC and Clang: production builds; actual X11 July and June shared configuration, bot count, spycam arrow binding, disabled map and launch guards; actual retail match launch with the same configuration values in a separate test fixture, F12 open, audio mute persistence, F12 close, return to original window and clean exit; direct key mapping and ROM identity guard test; BZT source layout; byte-by-byte original-C integrity. Initial combined X11 test reached live retail multiplayer/F12 but exceeded tool execution budget; separate retail-only rerun passed. No physical controller or audio device was tested. No new BZT gameplay ticks or complete retail gameplay campaign regression claimed.

## Remaining architecture

The existing `ZtMpSession` coordinator and `ZtMpBackend` callback interface should serve all campaigns. The existing `zt_mp_mode_start` native backend still uses retail `ZTR158Game`, retail offsets, level catalog and actor templates. The BZT single-player recurring frame and actor lifecycle must be implemented first. Then expose verified ROM-profile-specific boot, map/actor, tick, render, audio and transition callbacks to the same coordinator. Do not instantiate a separate BZT multiplayer engine or run retail callbacks against prototype RAM. Common configuration is not evidence of live BZT multiplayer. Keep campaign map IDs and profile-dependent assets separate from the shared host settings. Keep original behavior and source provenance intact.

R541's July first-tick frontier is still `$1750`; June gameplay is not yet reconstructed. Modern movement, cheats, HD textures, quicksave, renderer enhancements, and return-to-menu actions remain unavailable in the BZT development runtime until connected to verified shared engine behavior. F12 prototype host input, audio volume/mute, and supported July music/voice options remain available.
