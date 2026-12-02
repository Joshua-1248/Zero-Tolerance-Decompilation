# R498 — Native co-op character succession

## Implementation

- `new/multiplayer/zt_mp_boot.c/.h`: staged native death and character selection runtime, using native retirement ($17BC), inventory export ($17F8/E78), roster ($C6362), health restore ($183C), and equipment grant ($195C/F2A). Original/generated code is not modified. Both five-slot and expanded fifteen-slot inventory paths are covered; the latter retains fractional ammo and uses existing export/restore hooks.
- `new/multiplayer/zt_mp_mode.c/.h`: finite shared five-character roster, retirement of last active copy of a character, eligible reserve selection, paused shared world, native roster presentation and audio, validated replacement handoff. Human input belongs to the deceased participant; bots choose an eligible successor automatically. Simultaneous losses are handled in participant order. Existing duplicate starting selections remain allowed, but no new duplicate allocations are made. Retired roster survives region changes. Native restart placement is on the current floor, using the existing multiplayer spawn selector for occupied positions. Shared map and survivor state are not reset. Private transient weapon, kick, bot-navigation and radio state are reset for successor; session identity, score, clock and Spycam retained. Cheats that change inventory or kill actors are blocked during the paused sequence.
- `src/gui_x11.c`: Enter acknowledges the native roster for the actual owning human.
- `src/main.c`: R498 version.

## Verification

Fresh GCC and Clang host and generated objects built from source, both production links exited 0; see verification/r498/build.py, generated-build.log and production/host logs. Both executables report R498.

Per compiler: 30 native succession cases (5 characters, 3 regions, 2 inventory modes), 60 invalid requests rejected; 6 live co-op cases, 184 exact sampled native death/roster frames, 96 later gameplay frames; 2 retail lethal-hit cases on floor 3, 50 later gameplay frames; 8 consecutive successions in two directed roster-exhaustion scenarios, 966 exact defeat frames. Shared world and surviving player state checked byte-for-byte during succession. Roster persistence across region changes, simultaneous deaths, duplicate initial character retirement, final game over, and unchanged deathmatch respawn covered. Native audio synthesis checked; physical audio output not tested. Previous regression results recorded in final-gcc.results and final-clang.results. Earlier R497 tests assuming immediate defeat upon active team exhaustion are superseded by the new finite-roster rules; their source is retained.

## Boundaries

Multiplayer policy: pause the shared simulation for native selection, allow the owning human to select or bot to choose automatically, and retain initial duplicate selections for compatibility. If staged native handoff fails validation, live state is preserved and that participant is blocked from further succession; not every possible restart cell has been exercised. Staged initial death visuals may differ from the last live frame. No physical controller/audio/fullscreen test, live X11 roster pixel comparison or FPS benchmark was performed. No full natural campaign playthrough or maximum-bot stress test; intermediate checkpoint presentation, environmental hazards and special scripted events still require work. This is not full campaign parity.
