# R372 — native movement/observation bridge (experimental backend)

New code lives only in `new/multiplayer/zt_mp_native_observe.[ch]` and `zt_mp_motion.[ch]`. These are development modules, not wired into match launch. Original C, generated CPU, existing single-player and menu source, production binaries and save files are unchanged from R371. The playable build remains R371; no production rebuild was performed.

## Native observation and pilot

At a parked VBlank, read the last completed original `$1442` loop-head snapshot; require an actual campaign and same current level, valid bounded map pointer and original ROM tables. Extract player position, heading, health, phase, character variant, turn velocity, five visible inventory slots, special references and active attribute. The visible slots are not an export of the full expanded inventory bank. Read the level's 1024 cells, property mapping at FF7BC6 and collision shape table at ROM E23E. The observation is not a sufficient world/player restore image; no RAM writes, pointers, worker-stack or inventory-bank swaps are attempted.

The walking pilot routes on a conservative cardinal grid; it uses the retail 512-entry direction table at 8124 and ordinary Up/Left/Right pad input, compensating approximately for native yaw inertia. Partial diagonal walls and special collision shapes are excluded from route entry; a participant may leave a currently occupied collision-free scripted shape. It does not yet plan door operation, elevator/stair traversal, target/fire, pickups, hazards, dynamic blockers, recovery from repeated stalls or cross-level travel. All nine eligible adjacent-cell goals reached on both compilers, identical logs; slots 02, 03 and 15 had no eligible adjacent destination, recorded as excluded, not successful. All 12 map slots were booted and observed. No clipping bypass; no movement-phase pose injection. Actual native VBlank movement was exercised; these are isolated campaigns, not multiplayer games.

## Shared geometry / independent movement contexts

New detached motion-stage adapter captures exact source fields into per-actor structs, with one read-only geometry/ROM direction context. Reuses unmodified original R10 controls, R11 displacement and R12 corner adjustment. A repeated differential found an omission in the old semantic R10 helper: while airborne, $DC3A jumps to $DC74, retaining existing turn velocity, and $DC7A–94 still update yaw and trig before $DC9E skips acceleration. The new adapter integrates that yaw between the helper and displacement without modifying protected source. No single-player bug inferred: its generated CPU path already implements the original branch. The new motion adapter owns previous pad samples between scoped ticks. Unsupported weapon/menu inputs are rejected. Invalid bounds/updates leave the actor untouched.

A test-only objcopy export of generated f_00DAB8 executes the original movement stage until a deliberate pre-instruction boundary at E1AE/A1D2 (not a natural fault). No generated source change. 36 detached actor states per map, 16 successive movement updates per actor, three original maps (00,10,20), 1,728 per compiler, 3,456 total. Each compared motion and pose fields to the generated routine operating on its own scratch RAM, with previous pad advanced between calls. Geometry remains unchanged. Tests use repeated scoped stages, not full gameplay ticks, and start from captured spawn states rather than unique multiplayer spawns. No NPC AI, tile events, damage, actor-actor collision, shared pickup mutation, or rendering from these detached movement states is implemented. This is not a full shared world or player-to-player gameplay test.

Earlier failed pilot selection and repeated movement mismatch, initial compiler errors, and final logs are retained under verification/r372. Existing R370 coordinator and R371 Spycam unit tests rerun. No live X11/physical device test or long soak in this revision. The earlier R371 menu/render checks are inherited, not new tests.

## Reproduce
```
make -j2 build/test_r372_native_pilot_gcc build/test_r372_native_pilot_clang
make -j2 build/test_r372_motion_gcc build/test_r372_motion_clang
make test-r370-multiplayer test-r371-spycam
for cc in gcc clang; do
  ZT_AUDIO_DEVICE=null ./build/test_r372_native_pilot_$cc '/path/to/Zero Tolerance.bin'
  ZT_AUDIO_DEVICE=null ./build/test_r372_motion_$cc '/path/to/Zero Tolerance.bin'
done
```

Next: identify the native post-movement material/trigger, attack and NPC dispatch boundaries, implement authoritative shared mutable actor/pickup/door state and participant-specific inventory and health lifecycle. Keep match launch disabled until actual shared gameplay works. ROM and user save not distributed.
