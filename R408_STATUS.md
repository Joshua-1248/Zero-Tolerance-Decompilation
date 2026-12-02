# RE #15 R408 — stateful multiplayer bot navigation

Baseline: R407 complete source. No original C, assembly or generated game code changed.

## Changes
- Each multiplayer world now carries private per-bot navigation state, outside original game RAM. The coordinator stages it alongside movement and commits only after the gameplay transaction succeeds. The lifecycle's scratch world copy also protects against deferred or failed ticks.
- Preserve a cardinal waypoint until the bot is near its center, rather than turning immediately on entering a tile. In pursuit, visible targets outside usable attack range still use the native collision-table route.
- Track stalled forward commands: after 12 attempted forward commands with less than 16 units of accumulated net displacement, temporarily avoid the attempted adjacent tile for 45 world ticks. Routes are rebuilt on each command, including during avoidance. When no alternative is reachable, wait/reconsider targets and retry after expiry. No teleporting, door forcing or collision overrides. This is a new host AI policy, not original retail behavior.
- Navigation resets on death, scripted phase, floor change or large position discontinuity. Independent bot state is staged per participant. R407 Spycam arrow-key binding remains unchanged.

## Verification
- GCC and Clang: R408 stateful bot fixture, R406 goal fixture, R370 multiplayer foundation, R371 Spycam and R407 X11 arrow fixture all pass.
- Clang ASan/UBSan: R408 fixture passes.
- GCC and Clang strict syntax checks for changed weapon/coordinator code, lifecycle, combat, match mode and integrated GUI/main under production feature flags pass.
- All 59 original_c files verified identical to R407. Full executable link and actual retail-ROM play are not verified in this source-only checkpoint. Existing historical logs are not current runtime evidence. See verification/r408.

## Remaining
Door-specific interaction remains unverified; no arbitrary open-door mechanism was added. Current routing uses actual map properties and collision shape table, and normal movement handles original tile events. More complex diagonal paths, alternate recovery when a bot is trapped inside a cell, exploration, multi-floor human following and independent map transitions remain unfinished. Full native GCC/Clang build and retail-ROM tests are required before release. Use `make -j3 build/zt_pc build/zt_pc_clang`.
