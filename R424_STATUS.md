# RE #15 R424 — native periodic equipment stage

Baseline: verified R423 ZIP. This revision adds the missing $16EC -> $13182 stage to the outer multiplayer scratch transaction after the existing door step, before respawn/commit. This is NOT the completed coordinator/session overhaul.

## Changes
- `new/multiplayer/zt_mp_lifecycle.c/.h`: execute the native equipment scheduler with the committed level phase, for each living participant. Validate active equipment ownership; native flashlight ($10BD8), night vision ($10CC6) and radar ($10DC0) routines handle debit and depletion. Private RAM and bank are copied before execution; failure leaves authoritative player/world/lifecycle state unchanged. Do not advance on presentation frames. No native VDP writes reach the shared live device; per-view rendering reconstructs display.
- `inventory_re12/zt_inventory_hooks_r312.c`: scoped invocation of the same SP inventory dispatcher, preserving/restoring prior thread-local hook pointer, with temporary bank projection for hidden equipment. Native `zt_r304_live_item` performs the original debit, including expiry and remapping. Infinite Items is scoped to the participant and bypasses only native equipment debits 9, 6 and 17, after ownership validation. No new items are granted. Original SP hooks outside scope remain unchanged.
- `new/multiplayer/zt_mp_hud.c`: copy participant-owned NV pointers into private render RAM along with active equipment indices. No visual hardware parity claim.
- `src/main.c`, `src/gui_x11.c`: R424 version. `Makefile` new equipment regression.

## Verification
Private retail ROM SHA256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb; not bundled. Build uses unchanged existing generated native CPU/VDP/Z80 objects with new host code compiled and linked for each compiler.
- `test_r424_equipment`: 2,688 comparisons per compiler (7 active combinations * 3 resource amounts * 128 phases) against direct native $13182 dispatch with a boot-derived RAM fixture. Comparison of inventory, active indices, NV pointers and screen state; no independent assembly/physical Genesis execution claim. 12 hidden expanded-inventory debit/expiry/cheat cases per compiler. One committed two-participant tick checks that infinite usage on player 1 does not protect player 2. Controlled direct fixtures, not a complete campaign.
- `test_r420_shared_tick`: 720 combined gameplay ticks in 6 environment/mode combinations; 24 rendered frames, legacy inventory rotation and simultaneous wall/pickup journal.
- See verification/r424 for new exit codes and logs. Prior revision logs remain historical evidence, not new runs.

## Remaining
Original top-level $1442 and $16C8 gameplay coordinators are not unified, and GUI still parks single-player while hosting ZtMpMode. Full original actor scheduler/targeting, all environmental/ambient audio, expanded pickup dispatch, transition presentation, automap/HUD parity, original Options entry, campaign progression and 32-bot performance remain incomplete or unverified. This change does not settle the visual walls report or certify live gameplay parity. See R423_STATUS.md for the full frame-order audit. Do not claim complete multiplayer overhaul.
- Rebuilt R423 single-player smoke: 540 VBlanks per compiler, all three environments, 105 completed native loops. Rebuilt R419 floor rendering: 48 floor selections and 12 actual renders per compiler. Rebuilt R423 discovery: actor scheduling, late rejection rollback, retry, no duplicate. All new test and build exit files are 0.
