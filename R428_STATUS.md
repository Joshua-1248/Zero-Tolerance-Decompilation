# RE #15 R428 — ordinary native weapon world effects

Baseline: distributed R427. Original ROM and decompilation are the authority; no original or generated source modifications. `$11C2C` ordinary weapon calls `$167B0` for hitscan selection, then on miss `$A8B6`, `$12AD4` and `$A5D4`. `$12AD4` uses `$13D48`/`$13C36` before allocating an impact actor at `$13466`. `$A5D4` handles property 121/123/127 wall replacements at FF6340/FF6342/FF6346. `$1C9A0` sends link tile events only when the original link flag is enabled. R427 ran these operations against disposable actor/geometry state and did not publish the resulting map or actor changes. The original allocator must operate on the real linked list and free slots, not a projected roster.

R428 changes only the host weapon adapter and its header, version identifiers, build/test infrastructure and documentation. All weapons receive shared RNG, allocator records, map and wall-replacement data. Ordinary Co-op weapon calls use the actual original actor list and the original routine's own status, floor and depth tests; only hit delivery is intercepted for the existing shared transaction. In Deathmatch, the existing projected target roster still operates for target selection; restore the actual native actor pool at the miss and allocator boundaries and before commit on a hit or idle frame. The native hit delivery adapter remains in place. Publish only the shared native write spans (map, actor pool, RNG and existing shared counters) and fallback map byte, with lifecycle validation. Device writes remain isolated. No new weapon damage, accuracy threshold, wall property, RNG algorithm or actor limit. The optional Quick Kick host enhancement retains its existing independent target path.

## Verified in this turn

Eight rebuilt suites per compiler, 16 successful runs. See verification/r428/ for test logs and exit codes.

* `test_r428_weapon_world`: 64 direct native `$11C2C` comparisons per compiler across four hitscan weapons, both modes, destructible properties 121/123/127 and ordinary wall, sparse/full native actor lists, same map with other-floor actors. Entire map, actor pool, lifecycle, shared RNG and ammunition agree. 48 mutations, 10 impact allocations and 32 full-pool cases. A further eight native target comparisons verify true actor slot/generation, same-floor selection and depth cutoff in Co-op. Controlled synthetic map fixtures use original ROM routine/data tables; not every retail destructible-wall location was exercised. Initial fixture incorrectly used a tile excluded by native `$13C36`, resulting in zero impact allocations; corrected fixture uses a permitted wall tile. No original routine changed.
* `test_r427_weapon_depth`: 48 full 128-word geometry comparisons and eight hitscan comparisons.
* `test_r420_shared_tick`: 720 committed ticks, 24 rendered frames, two humans and two bots, all three retail environments and both modes; invincibility in the combined fixture.
* `test_r399_weapons`: existing projectile, foam, mines and other special weapon regressions.
* `test_r415_mode`: controlled native enemy movement, attacks, damage and independent invincibility.
* `test_r426_frame_aim`: 16 grenade allocations, 12 native walking-displaced directions.
* `test_r423_discovery`: original soldier record comparison, transaction rollback and retry.
* `test_r416_retail_doors`: three actual retail map door tests.

Both host executables freshly built from R428 sources against unchanged generated engine objects (GCC 14.2.0, Clang 17.0.0); both report R428. SHA-256 hashes in R428_BINARY_SHA256.txt. Original ROM verified and excluded. All 59 original C/header files and three generated source files byte-identical to R427.

## Outstanding

This is not complete original weapon or frame parity. Deathmatch still projects a roster with a host line-of-sight filter and an original-pool-sized capacity; Quick Kick remains a requested host enhancement. Native hit callbacks are still routed via the existing damage transaction; sprite processing, frame gates, camera/automap/HUD stages, complete native actor scheduler, campaign progression and the unified coordinator/session remain incomplete. No claim of live visual parity or 32-bot performance. Next: eliminate remaining host filtering and compare full native sprite/weapon stage including its actor and world side effects; fold the multiplayer ownership adapter into the actual original frame coordinator rather than inventing gameplay.
