# RE #19 R555 — ordinary live BULIGUN wall impacts

R555 incorporates R553 and R554 into the R552 complete source tree and completes the ordinary, non-linked, empty-actor-list type-8 firing path. `bzt_r555_shot_plan` checks the original player and last-clear impact radius-one scans before ammo, sound or actor writes. It retains the existing close-range destructible-world and actor-targeting guards. An ordinary hit allocates the original impact record through the shared retail allocator after the debit; R553/R554's native scheduler and depth-ordered sprite path process the impact over the following four ticks. No enemy release or damage is fabricated. The original player cell pointer can refer to the persistent map (observed $FFBBC4 at spawn); restricting it to the local map would reject genuine shots, so the existing RAM range check is retained.

## Verified on GCC and Clang (each)

- Complete clean shared engine object rebuild, host compilation and full production relink; version R555.
- Three real starting scenes, three separated shots each (nine live shots); impact position $1A80,$0900, ammo decreases exactly once, held input does not retrigger, recoil and four-call expiration, linked-list head cleared. Native gameplay tests, not original-emulator traces.
- 16 special trigger guard fixtures (eight codes at each position) preserve all RAM at shot planning; ordinary-hit and clear-ray fixtures.
- Inherited focused tests: 64 allocations + 64 reuses; 160 due callbacks; 64 simultaneous expirations; 1792 collision shape fixtures, 2788 projection fixtures, 72 trigger fixtures, 1024 heap operations, 64 impact sprite fixtures, 12 actor/tile ordering fixtures, 16 combined scheduler/render calls.
- 10500 movement stress ticks over 30 routes, 10 pickups and messages; 975 modern-control ticks, 1435 original-control ticks, 320 recurring ticks, 3261232 DMA bytes compared, 2048 HUD combinations.

## Limits

Special-wall mutation $14AE6 remains unimplemented. Shot planning explicitly rejects these triggers; the original enemy release and actor targeting are not implemented. A new shot while any actor is active is still guarded at $1E91E; only separated ordinary shots were verified. R547's historical assertions of a live $141EC guard are superseded by test_r555_live_shots; do not run those historical assertions as current acceptance criteria. No new interactive X11, audio output, physical controller, retail gameplay/multiplayer or June gameplay tests were completed. The ordinary shot tests exercise the native frontend/renderer/VDP but do not independently measure displayed pixels in X11. No ROMs included. Historical diagnostic binaries are omitted from this package to avoid confusing them with the production R555 executables.

## Reproduction

`BZT_3M='/path/to/Beyond Zero Tolerance (Prototype).bin' python3 verification/r555/build.py gcc test_r555_live_shots test_r551_walk_pickups test_r549_bzt_modern test_r545_controls test_r544_recurring test_r543_hud_leaf` and repeat for `clang`. `python3 verification/r555/run_focused.py '/path/to/Beyond Zero Tolerance (Prototype).bin'` runs the isolated tests against the actual retained native leaf code. Build dependencies: GCC, Clang, GNU Make, Python 3, OpenSSL, libpng, X11 development libraries.
