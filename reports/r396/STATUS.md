# R396 — Native multiplayer corpse ammunition receipt

Baseline: R395. The experimental preview now handles soldier corpse collection through the authoritative shared combat transaction. All implementation changes are confined to `new/multiplayer/`. Existing production single-player and R393-named menu launch executables remain unchanged.

## Implementation

* Native `$1AF2A` contact branch: local-player-owner soldier corpse `$1AEB4`, state 11, native distance below 96, original RNG and kind-10 ammunition amount (512 or 768 fixed-point). Accepted receipt changes state to 12 and emits sound 105; refusal leaves the corpse available while retaining the original RNG advance.
* Original native `$11084` five-slot receipt, invoked on a private participant RAM copy. Inventory projection, original `$1E0C2` receipt-message queue entry and sound routing commit only with the complete combat transaction. Expanded-bank receipt uses the existing transactional inventory adapter; that backend support does not enable live expanded inventory.
* Existing nearest eligible participant selection, including lower ID on equal distance, is used for the multiplayer owner proxy. A refusal does not try a second participant in the same tick. No duplicate receipt from a collected corpse. Invalid ownership or unsupported phase/busy state defers instead of fabricating an outcome.

## Verified

Both GCC and Clang: 1,152 full native actor-list differential comparisons per compiler (all 36 participant IDs, 48 map identities and 16 floors in controlled fixtures), 128 late-callback rollback tests, 288 contention and expanded-bank receipt fixtures. Comparisons cover full 76-byte corpse record, world RNG, native receipt amount, inventory, message queue, sound command and unchanged nonrecipient RAM. Successful receipts cannot repeat next tick. Equal-distance contention, capped nearest recipient and later collection by another participant, and expanded-bank synchronization passed. The native reference is the exact privately recovered retail ROM; no ROM or save is included.

Rebuilt R387 combat suite: 8,320 native comparisons per compiler, plus prior rollback/coordinator tests. Rebuilt R395 real High Rise soldier spawn and lifecycle rollback fixtures passed both. Rebuilt preview binaries passed 180-tick saved Basement X11/XTest sessions under both compilers, with movement, firing, Spycam, independently zoomed full automap and native PCM output. These live-window smoke tests did not exercise actual corpse collection; that path was verified in controlled scheduler fixtures. Initial X11 invocation used an invalid fresh-match argument and failed; corrected invocation with private save passed. Earlier fixture compilation and native-hook corrections are retained in logs. No physical controller/audio test or fresh host-menu launch test in R396.

## Limits

Other nine enemy spawn marker classes require their own native callbacks; no new spawn classes were enabled. General items, additional weapons, visible remote participant sprites, live expanded inventory and elevators/level travel remain incomplete. No claim of complete gameplay or exhaustive level exploration. R395 host launcher names are retained: extract all four binaries together and start `zt_pc_r393_gcc` or `zt_pc_r393_clang` as before. Preview binaries contain R396.

## Reproduce

```
make -j2 build/test_r396_pickup_gcc build/test_r396_pickup_clang
make -j2 build/test_r396_regression_gcc build/test_r396_regression_clang
make -j2 build/test_r395_spawn_gcc build/test_r395_spawn_clang
make -j2 build/zt_mp_r393_gcc build/zt_mp_r393_clang
```

Run each test with the exact retail ROM path as its sole argument and `ZT_AUDIO_DEVICE=null`. X11 live test uses `xvfb-run -a python tests/test_r392_preview_x11.py build/zt_mp_r393_gcc ROM SAVE`, or Clang. See `reports/r396/`.
