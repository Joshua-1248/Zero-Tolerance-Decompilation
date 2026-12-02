# R385 — Native line-of-sight and obstructed attack recovery (experimental)

Continues R384. All new behavior lives in `new/multiplayer/zt_mp_actor_pool.[ch]`. Original game code, generated CPU source, production executables and existing host integration are unchanged. No live multiplayer match launch.

## Implemented

- `$166A0/$166E8` read-only five-ray visibility query: center and +/-28 fixed-point endpoint offsets on each axis; sample interior at original distance/64 intervals with signed truncating division. Native `$E23E` tile-class table, solid tiles and all four triangular collision predicates. Actor's floor selects the map. Invalid inputs defer instead of indexing outside the map.
- `$1AA5A` state-9 countdown reaching six: obstructed attacks now return to original living recovery (`$1A954/$1ABE0`) with native RNG and waypoint selection, without firing. The obstructed/recovered/windup event masks commit atomically. Owner projection remains independent of camera RAM. Clear-shot attacks and sound/damage side effects still defer; no new attack permission or live firing.

## Verification

Clang: 12,288 direct differential comparisons against the recovered native CPU routine (6,404 clear, 5,884 obstructed), three invalid input checks; 1,152 full list-stage blocked recovery comparisons and 1,152 atomic clear-shot deferrals. Controlled fixtures, not full-map playthroughs. The scheduler reference excludes native scratch stack and local-player proxy preamble; adapter preserves these. All 16 floors, 48 map identities and 36 participant slots covered in recovery fixtures. The test-only symbol export uses `objcopy`; original source not changed. Initial test compilation failed due to a C hexadecimal literal tokenization issue, corrected in test source. No production rebuild, sanitizer or physical hardware tests. Full GCC differential execution not performed; GCC strict compilation passed. GCC/Clang coordinator and Spycam tests passed. R380 through R384 rebuilt and rerun; see regression logs (R381 also reruns R380, count it only once).

## Reproduce

```
make -j2 build/test_r385_sight_clang
ZT_AUDIO_DEVICE=null ./build/test_r385_sight_clang '/path/to/Zero Tolerance.bin'
make test-r370-multiplayer test-r371-spycam
```

Next: native clear-shot attack execution, per-participant damage/audio routing, terminal enemy behavior, live integration. Original ROM and quicksave excluded from distribution.

Source integrity: 5,501 of 5,504 inherited regular files byte-identical. Modified: Makefile and experimental actor pool C/header.
