# R379 — Native actor behavior and independent participant selection (experimental)

Continues R378. All changes to implementation are in `new/multiplayer/zt_mp_actor_pool.[ch]`. Original reconstructed game code, generated CPU source, live host implementation and production executables remain unchanged; included executables are R371. Match launching is disabled.

## Implemented

- `zt_mp_actor_behavior_pass` extends the original `$131E8` list countdown/removal stage with two scoped nontrivial actor callbacks. It shares the atomic scratch transaction and monotonic level clock with the retained `zt_mp_actor_gate_pass` interface.
- `$01A92A` state 10, countdown not expiring on this tick: reset scheduler countdown, decrement reaction timer, original `$0145AA` diagonal/Y/X collision fallback, 32/223 within-cell wall margins, original native-distance player separation, and arithmetic right shift of both velocity words. Bounded interior positions and candidate movement only; the actor's own 0–15 floor indexes the native map. ROM table `$14858` and RAM tile property table are used. State transitions and all other enemy AI remain deferred.
- `$0158CC` stationary airborne branch (zero horizontal velocity), vertical gravity/settling, and nonzero-state post-impact fade; on fade overflow the native `$0159EE` effect counter update and removal are performed. Horizontal debris motion is not implemented; a due unsupported branch rolls back the entire pass.
- `zt_mp_actor_nearest` is a new host policy: use original `$D7C0` distance with bounded native coordinates, lowest participant index on ties; eligible participants must be active, alive, and on the same map and floor. Invalid eligible coordinates are rejected. Missing peers defer a due reaction; selection does not grant firing permission, does not rewrite player RAM and is independent of camera/Spycam. No claim of original retail target selection equivalence for more than one participant.
- The output records due/removed/debris/reaction slot masks and selected peer index for each supported reaction. Failure leaves RAM, lifecycle, clock and journal unchanged. No shared combat launch, audio playback, live scheduler wiring or actual bot combat is claimed.

## Verification (each compiler)

- 2,048 native `$131E8` full list-stage differential comparisons: 256 controlled fixtures, eight successive ticks, 12 initial actors each. 6,961 debris callback executions, 8,192 enemy reaction executions, 62 removals. All 16 floors and 48 level identities used in controlled fixtures. Native scratch stack and original player proxy preamble excluded from comparisons; adapter preserves them. Duplicate level ticks rejected.
- 36 additional independent participant proxy comparisons: rotate selected participant across all actor IDs, exclude closer cross-level/cross-floor/dead/inactive participants, compare actor record with native callback under selected player pose. Tie ordering, invalid coordinates, missing peers and terminal reaction rollback also tested.
- 64 additional native list-stage comparisons from an observed `$01A92A` actor on retail High Rise slot `$10`. Controlled reaction state and velocities were used; other actors' countdowns were set to avoid unrelated callback dispatch. Two additional spawn-map fixtures (`$08`, `$22`) did not observe this callback and contributed no reaction comparisons. No actual shared multiplayer game was run.
- 2,148 new differential comparisons per compiler, 4,296 combined. Final GCC/Clang output identical. R378 regression rebuilt on both compilers and passed all 2,257 differential comparisons each; R370 coordinator and R371 Spycam regression targets exited zero.
- Initial compilation failed because the nested fixture already defined `compare`; renamed local helper. Initial controlled allocation test failed because it modified actor fields without refreshing the lifecycle before the next allocation; corrected fixture, not the original allocator. Both failures retained. No production rebuild, sanitizer or physical hardware test. Private ROM/save hashes unchanged, neither distributed.

## Reproduction

```
make -j2 build/test_r379_actor_behavior_gcc build/test_r379_actor_behavior_clang
for cc in gcc clang; do
  ZT_AUDIO_DEVICE=null ./build/test_r379_actor_behavior_$cc '/path/to/Zero Tolerance.bin'
done
make -j2 build/test_r378_world_hits_gcc build/test_r378_world_hits_clang
for cc in gcc clang; do
  ZT_AUDIO_DEVICE=null ./build/test_r378_world_hits_$cc '/path/to/Zero Tolerance.bin'
done
make test-r370-multiplayer test-r371-spycam
```

Inherited archive: 5,436 of 5,440 regular files unchanged. Four changed: Makefile, README, experimental actor pool C/header. Next: remaining enemy behavior states and moving debris, target-aware attack routing, live shared scheduler integration and multiplayer match launch.
