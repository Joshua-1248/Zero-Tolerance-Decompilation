# RE #15 R409 — movement-triggered bot floor traversal

Baseline: R408 complete source. User clarified retail controls: doors open on movement into them (no use action); elevators activate on entry, and reversing requires leaving and re-entering; staircase traversal requires walking around the stairs to the native wall trigger.

## Changes
- Bots retain normal collision-aware walking for doors; there is no door-use button or forced map mutation. Door behavior on actual retail maps has not been exercised in this revision.
- When no suitable same-floor enemy/teammate goal is found, bots seek a reachable transition toward a living human on another floor (Co-op) or opponent (Deathmatch). The adjacent floor's map is consulted for matching transition classes. Other elevator/stair trigger cells are excluded from the route to the chosen transition. This is a host navigation policy, not a change to retail gameplay.
- Walk into direction-compatible elevators, stop issuing walking commands while the native vertical movement state is active, and use the native movement/floor routines for arrival. A settled bot needing another trip leaves the lift to an ordinary adjacent cell and completes that exit waypoint before returning. No floor value, player pose or elevator state is set by the bot planner.
- For stair classes 23/63/71/79, route to the appropriate adjacent native landing (height class 21/22) and then aim past the midpoint into the native trigger half. Both directions use ordinary pad input, not teleporting, interacting with a wall or editing a grid. The original movement/event/floor routines determine whether the transition occurs.
- Existing R408 stuck recovery and R407 Spycam bindings remain in place. Original C/ASM unchanged.

## Verification
GCC and Clang synthetic movement fixture: one elevator round-trip including actual exit/re-entry and one native activation sound per trip; all four staircase trigger orientations in both floor directions (eight tests). Movement, tile events and floor traversal are executed using the current native C adapters; test maps and trigonometric direction tables are synthetic. The fixture models the normal changed-cell pointer commit and does not run full combat, rendering or audio. ASan/UBSan passes. R406/R408 bot and R407 Spycam regression passes. See verification/r409.

## Limitations
No retail ROM available in this environment. No full executable rebuild or retail-map gameplay validation, including automatic doors, diagonal/irregular stair layouts, multi-floor route completeness, full combat integration, or player-controlled transition tests. Stair routing currently requires an open cardinal route to an adjacent 21/22 landing (or already being on a trigger with the required height); no generalized diagonal navigation. Chooses the nearest floor difference, not a global optimal multi-floor path; unrecognized/non-reachable transitions are not forced. Cross-map campaign transitions and exploration remain future work. This package is source-only, not a tested playable build.
