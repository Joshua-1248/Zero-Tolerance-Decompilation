# R384 — Native out-of-range fallback (experimental)

Continuation of R383. Only new/multiplayer/zt_mp_actor_pool.[ch] implementation changes. The original C, generated CPU, production host, and inherited production executables are unchanged. Match launch remains disabled.

## Implementation

- Original $160BE indirect actor fallback now dispatches four verified offline callback addresses: $13298 (no-op), $13526 (unlink), $13554 (offline unlink), and $14454 (restore map tile and unlink). State 8 pursuit and state 9 quiet preparation propagate the result into the enclosing list traversal, retaining the original next-actor tick after removal.
- $14454 uses the actor's floor and post-movement coordinates, reads the original tile from RAM table $62C6 indexed by record byte 71, and restores it to the first empty raw map tile in exact order: center, west, east, north, south, southwest, southeast, northeast, northwest. When none is empty, only unlink occurs. Link-mode side effects and map-border accesses remain deferred; this implementation intentionally accepts interior cells only.
- The new fallback effect mask records committed callback dispatch; the existing removed mask records actual unlink. RAM, lifecycle, clock, and output remain atomic. Unknown callbacks are rejected, including $144FE. Earlier regression deferral fixtures now explicitly select an unsupported callback instead of the newly supported default $13526. R383 boundary tests still use $13526 as the native distance oracle, then replace the callback before asserting unsupported adapter rollback.

## Verification

Clang: 7,680 full native list-stage differential comparisons on controlled fixtures (1,728 tile restorations, 5,760 removals including tile restoration, 1,920 retained no-op actors); 1,920 unknown-callback atomic deferrals and 1,920 late-callback deferrals after earlier tile restoration/unlink. Fixtures cover all nine search positions and the no-empty case, 48 map identities, 16 floors, all 36 peer slots, and both pursuit/windup and periodic scan phases. Following debris actor is checked against the native list stage. Native stack and original player proxy preamble excluded, and adapter preservation asserted. No full map playthrough or fresh observed retail callback fixture claimed.

R383, R382, R381 suites rebuilt and passed (20,288 differential comparisons, 7,424 atomic deferrals). GCC strict actor pool compilation passed; coordinator and Spycam tests passed on GCC and Clang. Full GCC differential run, hardware testing, production rebuild, live multiplayer and unsupported attack execution remain pending. Exact original ROM SHA-256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb. Private ROM and save are not bundled.

Inherited source archive: 5,489 of 5,496 files byte-identical. Seven changed: Makefile, experimental pool C/header, four prior fixtures. New test, status and logs added. No source outside the new implementation area was changed except build registration and test fixtures.

Reproduce: `make build/test_r384_fallback_clang build/test_r383_rescan_clang build/test_r382_windup_clang build/test_r381_npc_owner_clang`; run each with exact retail ROM as only argument and `ZT_AUDIO_DEVICE=null`. `make test-r370-multiplayer test-r371-spycam`.

Next: $166A0 line-of-sight, native attack execution, sound/damage routing, terminal death, remaining callback types, live shared-world integration.
