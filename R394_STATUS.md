# R394 — Native patrol, soldier fallback and world phase

R393 baseline, unchanged host launcher and production R388 executables. New implementation changes limited to new/multiplayer; no original/recovered/generated source edits. The preview executable is rebuilt under its R393 sibling name for launcher compatibility. This is not a completed multiplayer release.

## Implementation

- Native soldier callback $1A92A states 0–7: eight patrol directions, cell-center turn predicate, native distance/visibility alert thresholds, neighbor wake-up in native list order, original recovery RNG, and sound command 113. Cross-floor neighboring alert and other unsupported branches still defer; no approximation of unsupported callbacks.
- Living soldier $14A56 fallback: original nine-cell search order, tile table indexed by actor byte 70 rather than corpse byte 71. Interior cells only; offline path only. When all nine cells occupied, supports native locked-objective early return, otherwise defers (unlocked objective update still missing). No changes to retail source.
- Native $23C2 phase advance and animation countdown/frame descriptor updates, once per occupied world before its armed coordinator stage, in lifecycle scratch. Bounded even-length animation records and destination words; malformed records reject and lifecycle transaction discards scratch. This fixes previously stationary world phase used by actor rescans. No claim of full original main-loop timing or all game effects. Phase changes are included in the multi-level atomic commit.
- Optional diagnostics with ZT_MP_TRACE_DEFER=1 identify unsupported callbacks, movement/weapon/actor-stage failures. No bypass of transaction failures.

## Fresh verification

Both compilers, identical controlled test counts: 8,192 full native patrol differential comparisons (1,024 turns, 3,072 walks, 4,096 alerts including 1,024 neighbor-alert cases); 7,680 native fallback comparisons across four callbacks (including 1,728 living-soldier tile restorations), 3,840 unsupported/late rollback cases; 4,096 native world phase/animated-texture comparisons including wraparound. Total 19,968 comparisons per compiler, 39,936 combined. Patrol/fallback compare native list stage excluding stack and local-player proxy. Animation comparisons use controlled descriptors. Initial nested-main test fixture compilation failure retained and corrected.

Fresh map boot + idle coordinator matrix: all 48 map identities, each 120 ticks, for each compiler (11,520 total committed world ticks). 47 maps begin with zero active pool actors; High Rise map 16 begins with one soldier. Not a populated-map playthrough; no claim of native spawn or full pickup coverage. Baseline map 16 stopped on tick 1, patrol-only fix stopped at tick 57, soldier fallback fix reaches 120. After phase integration, final 48-map matrices passed both compilers.

Both rebuilt preview binaries passed 180-tick X11/XTest sessions on the actual saved Basement map 32 and fresh High Rise map 16 with two distinct character templates (0,4). Both participants moved, fired, switched Spycam; player 1 independently zoomed to full map. Native audio generator produced nonzero PCM, null/muted device path only. R390 lifecycle regression rebuilt on both compilers: PvP death/respawn, occupied spawn avoidance, delay, inventory restore, score limit, cross-level atomic rollback, 36 slots. These are not full campaign or physical controller/audio tests. No new host menu launch test; R393 host binaries remain byte-identical. GCC lifecycle build reused CPU object with superset native symbols. Quicksave and ROM SHA-256 unchanged.

## Reproduce

```
make -j2 build/test_r394_patrol_gcc build/test_r394_patrol_clang build/test_r394_soldier_fallback_gcc build/test_r394_soldier_fallback_clang build/test_r394_phase_gcc build/test_r394_phase_clang build/test_r394_retail_world_gcc build/test_r394_retail_world_clang
for cc in gcc clang; do
  ./build/test_r394_patrol_$cc "$ROM"
  ./build/test_r394_soldier_fallback_$cc "$ROM"
  ./build/test_r394_phase_$cc
  for m in $(seq 0 47); do ZT_AUDIO_DEVICE=null ./build/test_r394_retail_world_$cc "$ROM" "$m" 120; done
done
make -j2 build/zt_mp_r393_gcc build/zt_mp_r393_clang
ZT_MP_CONFIG="$PWD/reports/r394/highrise_test.cfg" ZT_AUDIO_DEVICE=null ZT_MP_MUTE=1 xvfb-run -a python tests/test_r392_preview_x11.py ./build/zt_mp_r393_gcc "$ROM" --new
```

See reports/r394 for test logs, retained failures and exact fixture configuration. Source archive excludes ROM and save. Full source inherits 5,760 files, 5,754 byte-identical, six modified (Makefile, five multiplayer C/header files). No original source changed. No missing inherited files.

## Remaining blockers

Authoritative retail actor spawning while exploring, remaining actor/pickup callbacks, native elevators/level transitions, remote-player sprites, expanded inventory and remaining weapons. No new implementation of those features in R394. In particular, isolated scratch rendering can contain side effects not yet committed into the authoritative world. Need trace and integrate the native spawn pathways, not simply assume empty-map smoke tests prove gameplay. Existing preview retains five-slot inventory, supported weapon types, native HUD/weapon view, split-screen, bots, audio, respawn, menu launching and automap.
