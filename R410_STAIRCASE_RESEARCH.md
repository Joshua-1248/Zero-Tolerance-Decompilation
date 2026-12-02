# R410 — retail staircase geometry and repeated traversal research

Baseline R409. Private retail ROM recovered from the user library, SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. ROM not redistributed. Original C unchanged. This is not a full executable rebuild or an all-map gameplay certification.

## Original mechanics

The original level loader `$0010DC` copies a 256-byte tile-to-property LUT and sixteen 32×32 maps from each ZMAP at `$15A10A`, `$160424`, `$16602C` (property offset +6144; maps +6400). Use the decoded property, not the raw tile ID. Native collision LUT `$E23E` is a separate lookup. The recovered movement `$DD20..E1AD` includes diagonal collision and corner adjustment; tile events `$A1D2`, `$A3DE..A4FF` impose additional sub-tile constraints. `$B4E4` dispatches height/floor logic through `$B51A`. Height is signed word at FF116E, floor index at FF1028; position words FF0DEC/FF0DEE use eight fractional bits. Positive height does not mean ascending in world coordinates; it is a signed local renderer/gameplay offset. The paired floor switches at `$B7EC` and `$B862` lead to the native floor-selection/presentation path, and R398's host adapter implements the floor index/pointer changes.

| Trigger class | Handler | Flat entrance | Negative slope | Positive slope | Trigger half for floor +1 (h=+64) | Trigger half for floor -1 (h!=+64) | Perpendicular clamp |
|---|---|---|---|---|---|---|---|
| 23 | B6C0 | 19 | 18 | 20 | fx<128 | fx>=128 | fy>=128 |
| 63 | B6EA | 61 | 60 | 62 | fx>=128 | fx<128 | fy<=128 |
| 71 | B714 | 69 | 68 | 70 | fy<128 | fy>=128 | fx<=128 |
| 79 | B73E | 77 | 76 | 78 | fy>=128 | fy<128 | fx>=128 |

The clamp column describes tile-event handler behavior, not a collision-wall shape. For class 63/71, the original handler clamps fractional coordinates >=128 to 128; values below 128 remain unchanged. Negative ramps: class18=(fy-255)>>2; 60=(-fy)>>2; 68=(-fx)>>2; 76=(fx-255)>>2. Positive ramps: 20=(255-fy)>>2; 62=fy>>2; 70=fx>>2; 78=(255-fx)>>2. Signed shift is arithmetic. Flat entries 19/61/69/77 reset height; 21 sets -64 and 22 sets +64. Landing tile events 9/10 select clamp orientation by neighboring trigger properties. All these stair properties have collision shape zero in the retail ROM. The adjacent wall/entrance properties may have nonzero shapes, including triangles. A center-of-cell planner is not generally sufficient for them. No separate door-use action, no teleport or forced floor assignment.

## Actual retail connections

15 matching trigger-coordinate pairs exist across adjacent floor grids, but one pair is sealed on the required entry and exit sides; 14 usable two-direction threshold-to-threshold routes were identified (28 directed tests). Class 71/79 are supported by the original routine but absent from these stair layouts. All floor numbers below are zero-based map-local indices, not displayed floor labels.

| World | Adjacent floors | Trigger X,Y | Class |
|---|---|---|---|
| 0 | 11–12 | 15,12 | 23 |
| 1 | 0–1,1–2,2–3,3–4,4–5 | 7,4 | 23 |
| 1 | 5–6 | 18,4 | 63 |
| 1 | 6–7 | 25,4 | 23 |
| 1 | 8–9 | 18,13 | 63 |
| 1 | 9–10,10–11 | 29,30 | 63 |
| 1 | 11–12 | 18,13 | 63 |
| 1 | 12–13 | 29,30 | 63 |
| 1 | 13–14 | 12,4 | 63 |

World 1 floor 11–12 at (29,30) has matching trigger properties but both required flat entrances are wall property 1. Do not infer a traversable link from trigger pairing alone. World 2 has no stair-class cells in this static map scan.

For class 23 the open U points toward +Y; negative branch is west, positive east. For class 63 the U points toward -Y; negative branch east, positive west. The trigger joins the two landings. Crossing floor +1 changes height +64 to -64, and floor -1 sets +64. Walk out via the branch matching the new height. At repeated intermediate floors, the bot must go around the entrance geometry to the other branch, rather than immediately crossing the same trigger in reverse.

## R409 vs R410

R409 passed all 28 isolated retail threshold-to-threshold traversal tests, but four repeated/extended trips oscillated (44–45 reverse transitions over 2,000 ticks). R410 records a host-only exit goal when observing a real floor change. It detects the matching signed landing, ramp and flat entry from decoded properties, then reaches that flat threshold before choosing another route. No game RAM is edited by the bot. R410 does not yet implement general diagonal sub-cell pathfinding or global cross-floor graph selection. Synthetic fixtures with no flat exit retain their previous behavior.

Both GCC and Clang: 28/28 single-floor routes; 2/2 continuous trips in the first High-Rise stairwell (0→5, 5→0; five changes each, zero reverse changes); 0/2 extended trips (9→13 stops at floor 11, 13→9 stops at floor 12). The latter reach the flat threshold but cannot reach the other stairwell through the cardinal-only graph: adjacent diagonal entrance shapes are excluded. The correct next step is sub-cell walkable-triangle routing with native collision and event clamps, plus explicit entry/exit reachability validation and global floor-route selection. Do not simply mark all diagonals open. Do not infer that the sealed matching pair is a usable route.

## Reproduction

`make test-r410-retail-stairs ROM='/path/to/Zero Tolerance.bin'` checks the hash, compiles both compilers, tests all 28 directed threshold cases and two repeated-well cases, and reports the two extended cases explicitly as BLOCKED. Fixtures use the retail property table, sixteen map grids, direction table, native C motion/collision/tile-event/floor adapters, and a controlled flat threshold start. The line-of-sight callback is stubbed and no enemies, rendering, live door mutation or full gameplay coordinator is exercised. This is ROM-backed navigation testing, not native-instruction differential testing or end-to-end play. R409 synthetic floor/elevator, R408 bot navigation, R407 X11 Spycam and R406 target tests also pass on both compilers. See `verification/r410/`.
