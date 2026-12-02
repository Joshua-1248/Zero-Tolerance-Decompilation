# Zero Tolerance — RE #9 R210

Parent: R209 (`135f092`). Focus: Window-Resolution 3D / Smooth Presentation and independent map and enemy update clocks. No retail ROM supplied or distributed.

## Changes

- Automap player marker: extracts the original `$E966/$E99E` coordinate calculations (including the clamped 10x10 map origin, signed arithmetic shifts, raw SAT position bias, two ROM animation tables, and the optional three heading dots). The player position, direction and blink phase are sampled with the existing map tiles at four-VBlank intervals. During original rendering, the captured pre-render pose is used rather than the temporarily offset camera.
- Presentation only: on recognized HUD layouts, the scratch VDP updates only an already-present, uniquely recognized player marker group. The existing sprite-chain links, sizes, unrelated sprites and live RAM/VDP remain unchanged. Y coordinates are also updated in the scratch SAT cache when active. Unsupported, ambiguous, cyclic or malformed groups are left intact. No new sprites are inserted. Other actor/secret markers and discovery effects still use the original game routine.
- AI deadlines: the earlier scheduler consumed every elapsed six-VBlank period but dispatched only once, silently losing overdue update opportunities. It now services one overdue period per original safe actor traversal, retaining the remainder for later traversals. The shared original dispatcher is still called exactly once per invocation. The mobile-actor gate is bypassed if the level changes inside a traversal. `ai_late` now counts serviced opportunities that were at least one period overdue rather than discarded periods. This is catch-up, not a guarantee of exact real-time execution: if there are insufficient safe traversal opportunities, backlog remains. Original actor cooldowns and callback eligibility remain intact.
- Animated texture replay, viewport detection and displayed-raster interpolation from R209 are retained. Smooth Presentation off bypasses the independent map and AI changes. Window-Resolution 3D remains separate and experimental.

## Verification

Final command: `make -j8 all $(cat R210_REGRESSION_TARGETS.txt) R158_GEN_CFLAGS="-O0 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc"`.

- Exit 0; 75 distinct ROM-independent regression targets; 171 PASS log entries (overlapping tests/assertions). See R210_REGRESSION_LOG.txt.
- New tests run under GCC and Clang: 20 player marker/heading cases matched unchanged original `$E966/$E99E` results; scratch SAT replacement, unchanged unrelated sprites and links, disabled path, malformed out-of-range link; 15 map marker updates in 60 nominal VBlanks; retained AI debt and one original dispatcher call per pass.
- Baseline fixture `tests/repro_r210_ai_deadline.c` linked with each revision's host adapter using function/data sections and linker garbage collection: R209 gives 1 opportunity instead of 4 at VBlank 19, R210 gives 4, both end with next deadline 24. See R210_BASELINE_REPRO.txt.
- Host-side ASan/UBSan passed under both compilers; unchanged generated translation objects linked into these tests are not sanitizer-instrumented. See R210_SANITIZER_LOG.txt.
- All 59 original_c files and all three original generated game/view/Z80 translations remain byte-identical to R209. Both Linux x86-64 executables freshly linked, with unchanged generated objects reused at the previous reduced optimization settings. Both report R210. Release ZIP includes freshly linked binaries (not the historical tracked root binaries).

## Limitations

Retail-ROM gameplay and visual/FPS validation not performed. Actual HUD sprite pattern recognition requires live-ROM verification. The map tile and player-marker display clocks are nominal 15 Hz based on 60 Hz VBlank, not wall-clock hard real-time. Other map markers and discovery still need independent scheduling. Enemy AI remains safe-boundary scheduled, not fully independent 10 Hz; catch-up may occur in bursts or stay overdue. Animated texture visual replay remains nominal 15 Hz, with live updates potentially deferred. No new high-resolution scene geometry was implemented in this revision: Window-Resolution 3D still uses native-resolution ownership/visibility masks and original floor, ceiling, sky and weapon layers. Further work should prioritize verified independent scene geometry and silhouettes, original gameplay trace comparisons, and source-backed extraction of enemy-only scheduling without shared-object side effects.
