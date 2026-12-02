# RE #15 R423 — frame-order and shared ownership sweep

Baseline R422. The original C files and generated original gameplay engine are untouched. This is an intermediate migration, NOT full session/coordinator unification.

## Changes
- `zt_mp_lifecycle.c`: native radio stage precedes world phase update, both within the outer scratch transaction. Pass the configured spawn stage through a private `ZtMpArmedDriver` copy into the armed coordinator, rather than a separate late discovery pass.
- `zt_mp_combat.c/.h`, `zt_mp_weapon.c/.h`: optional staged transaction callback runs after actor scheduling but before door restoration. Commit the actor generation/life and event results together; failed discovery rolls back all scratch world, roster and inventory state. Audio order follows actor events, discovery, then door closures. Standalone non-staged API remains available.
- `zt_mp_hud.c`: synchronize the marker's RAM phase with the authoritative phase; restore the real actor pool after temporary rendering actors are inserted for every map path. Rendering does not write back world state.
- Driver initializers updated to explicitly initialize the new stage callback. GUI and CLI report R423. New `test_r423_discovery` and `test_r423_single_player` regressions.

## Original frame sequence (corrected audit)
Trace the generated reconstruction `src/native_game_r158_gen.c` at original callsites. Earlier R421/R422 notes incorrectly described $13182 as an actor pass. Do not rely on that interpretation. The actual enemy scheduler is $131E8 at $16B0, before discovery. A newly discovered actor is therefore first eligible on the next scheduler pass, not the discovery tick itself.

| Callsite | Original target / stage | R423 multiplayer status |
|---|---|---|
| $1464 | Radio $1E0FA | native private RAM and radio tiles, before world phase |
| $1642 | $23C2 animation | shared recovered texture implementation |
| $1680 | $DAB8 movement | native movement and tile dispatcher bridges, private participant state and shared tile commit |
| $16B0 | $131E8 enemy scheduler | multiplayer-specific actor pass and native callbacks; NOT complete direct original scheduler parity |
| $16C2 | $EC1C camera bob | presentation ownership still separate |
| $16C8 | $D49A view displacement | renderer scratch only; complete original timing not established |
| $16CE | $B9A6 geometry/discovery | native ray discovery replay in same atomic gameplay transaction after scheduler; view rendering separately |
| $16D4 | $E816 automap | partial private render path; map marker phase fixed, not complete native map scheduling |
| $16DA | $ECE2 sprites | partial native renderer and per-view actor projection, original actor pool capacity remains |
| $16E0 | $ECC0 camera restoration | temporary view state must stay presentation-only |
| $16E6 | $B35C doors | native restoration and multiplayer occupancy |
| $16EC | $13182 equipment | missing periodic native equipment maintenance in MP |

$13182 uses phase $FF0EB6. Flashlight $10BD8 when phase&127 == 0 and signed $FF105E nonnegative; night vision $10CC6 when flashlight inactive and signed $FF1060 nonnegative, with (phase+16)&127 == 0 on ordinary no-flashlight path. Note D0 can be changed by a flashlight debit on the same tick, so do not reconstruct all simultaneous gates from this shorthand. NV also refreshes pointers $FF106A/$FF106E. Radar $10DC0 when (phase+48)&127 == 0 and signed $FF1062 nonnegative. The expanded inventory uses sign-positive hidden index 5, which is not a real five-slot index. Directly invoking $13182 on multiplayer RAM without the existing native inventory transaction hook can consume the wrong item or corrupt state. Migrate through the same expanded bank projection and cheat hook used in single-player; test expiry, hidden gear, same-tick interactions, and private cheat flags. No equipment-debit code was enabled in R423.

## Architecture still to resolve
- `src/gui_x11.c:r401_multiplayer_mode` still creates a separate `ZtMpMode` while the native SP game is parked at VBlank; `r402_match_frame` and GUI loop `if(v.match)` run the separate match coordinator. Same X11 window/executable is not same session. No claim of a unified coordinator or live campaign progression.
- `zt_mp_lifecycle_tick` and `transaction_tick` still duplicate scheduling rather than extend the original $1442 loop. Existing native SP runs the worker and original VBlank handler. Consolidate at original frame boundaries, retaining one world update and multiple private player/view contexts. Do not route SP into unfinished MP as a shortcut.
- Full native enemy targeting/AI and all actor types; geometry-driven discovery across the entire campaign; exact camera/raster/SAT and wall visual parity; native equipment debit, expanded pickup dispatcher, audio/ambient switching, original floor-loading presentation, native HUD and automap; original in-game Options entry; progression, same-session lifecycle, 32 simultaneous bots and timing/performance still unfinished or unverified.

## Verification
Private ROM SHA256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb. Not included. All 13 regression executables/tests per compiler pass (26 runs total; final .exit files are zero). Both full production binaries compiled with GCC/Clang, using existing generated native CPU objects. See verification/r423 for build and final test logs.
- r423 discovery: native ray actor record and tile comparison (excluding linked-list pointer), actor next-tick scheduling, rejected late callback rollback, retry and no duplicate.
- r420 combined: 720 committed ticks across 3 environments and two modes, 2 humans + 2 bots, controlled inputs and invincibility; 24 renders; door/pickup journal and original inventory rotation.
- r415 mode: actual enemy movement, attacks, health damage and invincibility; not proof of all enemies.
- r416 retail doors: 3/3 environments; r416 door timers: 192/192 comparisons, slot 35 and NPC occupancy.
- r419 floor view: 48 native environment choices, 12 renders, radar and Spycam isolation.
- r421 nav: 28/28 directed stairs, 8 extended routes, 2 detours, 4 lift trips; exact-destination fixture disables LOS following. r421 lift: 12/12 retarget/recovery.
- r421 radio: 16 queue lengths, exact glyphs, expiry, independent players.
- r422 ground: 1200 native comparisons, expanded collection, private ownership and rollback.
- r418 textures: 384 native comparisons and 72 committed ticks, read-only rendering.
- r423 SP: original worker $1442 loop after native campaign boot, 180 VBlanks in each environment (540 total), controlled movement/turn/fire inputs, no CPU fault, 105 loop passes per compiler. Not a full SP campaign test.
- r407 Spycam: all four arrows and binding persistence under Xvfb.

No physical controller, full live multiplayer visual comparison, or 32-bot benchmark was performed. This archive is a development checkpoint, not a finished overhaul.
