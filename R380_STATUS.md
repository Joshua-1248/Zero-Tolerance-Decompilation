# R380 — Native debris motion and bounded enemy pursuit (experimental)

Continuation of R379. All new implementation changes are in `new/multiplayer/zt_mp_actor_pool.[ch]`. The new code is detached, not a live multiplayer backend. Original source, generated CPU, existing single-player enhancements and included R371 production executables are unchanged.

## Implemented

- `$0158CC`: horizontal debris motion with sixteen fixed-point substeps, native `$013D42` tile-property class and diagonal predicates, `$013CBC` environment-specific removal versus wall-impact behavior, friction, vertical gravity and settling, fading and removal. Out-of-map candidates defer instead of accessing unrelated RAM. The effect count and pool removal remain atomic with the scheduler.
- `$01ABD8/$01ABE0`: nonnegative-health recovery from state 10 into state 8. Two original RNG updates generate the countdown and new waypoint. Native NPC owner pointers must be occupied, aligned pool records on the same floor; local-player proxy pointers use the nearest eligible participant. Negative-health death paths defer. The legacy entry uses a stationary peer; the new `zt_mp_actor_behavior_pass_motion` accepts explicit two's-complement native velocity words indexed by participant. It does not modify the original player RAM or camera.
- `$01A958`: ordinary state-8 movement toward an existing waypoint, using original collision and realized displacement for the velocity words, decrementing the native countdown. Only non-rescan, non-close-attack, non-windup branches are accepted. Unsupported branches roll back all level RAM, lifecycle, clock and effect output. The new result masks distinguish pursuit and recovery. General enemy retargeting, attack generation, terminal death, real multiplayer damage routing and live session integration remain pending.

## Verification

Exact recovered retail ROM, same SHA-256 as R379. Final GCC and Clang fixture logs identical. Each compiler: 6,144 controlled moving-debris list-stage comparisons (2,073 flight/settling, 2,014 wall impacts, 2,057 removals), 1,024 controlled living-recovery comparisons, 2,048 ordinary pursuit comparisons, 576 moving-peer recovery comparisons (36 actor slots x 16 floors). Total 9,792 new differential comparisons per compiler, 19,584 combined. 2,048 additional atomic deferral tests per compiler. Controlled fixtures use native ROM tables; these are not fresh full-map playthroughs. Native scheduler stack and single-player proxy fields are excluded from equality and explicitly checked unchanged by the adapter. Velocity tests compare to the selected peer's projected native reference, not the camera player's pose. NPC owner-pointer support is implemented but not separately differential-tested in this revision.

R379 scheduler regressions rebuilt and rerun; see final regression logs. Existing coordinator and Spycam tests run again. Initial fixture compilation errors (nested main macro, unused function, misleading indentation) retained and corrected. No new production compilation, sanitizer or physical hardware tests. Private ROM and save hashes match prior records, neither is included.

## Reproduce

```
make -j2 build/test_r380_actor_motion_gcc build/test_r380_actor_motion_clang build/test_r379_actor_behavior_gcc build/test_r379_actor_behavior_clang
for cc in gcc clang; do
  ZT_AUDIO_DEVICE=null ./build/test_r380_actor_motion_$cc '/path/to/Zero Tolerance.bin'
  ZT_AUDIO_DEVICE=null ./build/test_r379_actor_behavior_$cc '/path/to/Zero Tolerance.bin'
done
make test-r370-multiplayer test-r371-spycam
```

Source integrity: 5,448 of 5,452 inherited files byte-identical. Four changed: README, Makefile, experimental actor pool C/header.
