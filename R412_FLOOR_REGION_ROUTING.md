# R412 — retail floor-region / multi-floor elevator navigation

Baseline: R411. Only new host bot routing, test code, Makefile and documentation changed. No original C changes, ROM modifications, direct floor assignment or artificial door interactions.

## Implementation

The local collision-aware route excludes active stair and elevator triggers except the starting cell. Passive lift vestibules (49, 80, 84, 88) remain walkable. The global search spans 16×1024 cells with two possible persistent lift direction signs. Ordinary edges obey the original collision triangle open sides. Stair edges require a signed landing and matching usable flat threshold on both adjacent floors. Elevator edges follow the matching shaft coordinates until the terminal property stops native movement, rather than treating every intermediate floor as an accessible stop. The search returns only the first transition and direction; existing local steering issues normal movement inputs, R410 commits the exit ramp, and the native movement/floor adapter controls transitions. Stopped elevators are exited before being entered again. Reachable same-floor combat/follow behavior is retained. If no graph route is found, the earlier immediate-floor planner remains as a compatibility fallback (including synthetic unlike-class stair fixtures); an arbitrary unreachable goal is not guaranteed to stop without a futile approach.

This is an unweighted cell/transition graph, not a travel-time optimizer. The graph is recomputed on demand; no 32-bot frame-time benchmark was run. It models current shared map geometry, not arbitrary future door or switch mutations. Dynamic obstruction, full door behavior and live combat remain separate verification work.

## Actual retail layout / results

World 1, zero-based floors: floor 5 is split by a solid central wall. West shaft at (4,26) spans floors 5–7; east shaft at (27,26) spans 5–8. Their vestibules are at y=27. Class 86 starts +1 travel, 87 is intermediate/direction-dependent, 85 starts -1 travel and stops +1 travel. Neither shaft stops automatically on floor 6 during a complete terminal-to-terminal ride. A route from the west to east region on floor 5 is 5→6→7 (lift), 7→6→5 (stairs); the reverse starts with stairs then uses the west lift. No forced position changes.

Both GCC and Clang: 28/28 individual stair traversals; 8/8 continuous multi-floor routes including previously blocked 0↔7; 2/2 same-floor detours through other floors; 4/4 complete retail shaft trips; 48/48 synthetic triangle cases; R409 native synthetic elevator entry/exit/re-entry and eight stair orientation cases; R408 stuck recovery, R406 bot goal selection, R407 Spycam arrow bindings. See verification/r412/first.log and final.log. First.log retains historical R411 test wording about cross-region routes; the new R412 test requires both directions to pass.

Reproduce: `make test-r412-retail-regions ROM='/path/to/Zero Tolerance.bin'`, `make test-r411-triangles test-r409-bot-floors test-r408-bot-nav test-r406-bot-goals test-r407-spy-arrows`. ROM hash verified by Makefile. These fixtures use actual retail map and direction data and native C movement, tile events and floor adapters with controlled spawn positions; they are not full gameplay or 68000 differential tests. Source only, no newly built game executable or ROM distributed.
