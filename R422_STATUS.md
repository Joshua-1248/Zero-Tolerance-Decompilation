# RE #15 R422 — Native pickup and elevator dispatch migration

Baseline: R421. This is another native-stage migration, not full session unification. No original_c or generated original engine code changed.

## Production changes

- `new/multiplayer/zt_mp_combat.c`: normal five-slot item collection and health collection (including health with expanded inventory enabled) execute original `$11AB4`, which performs receipt, tile removal, health cap and radio queue. Project the authoritative shared cell into private scratch, suppress the original serial link packet, discard hardware writes, validate the result and commit one cell and private player fields. A refusal leaves the world marker unchanged. Expanded-inventory item receipt continues through the existing bank projection (not migrated to full dispatcher). The historical no-native-symbol reference path is retained for standalone tests.
- `new/multiplayer/zt_mp_gameplay.c`: on a changed cell pointer, elevator properties 49–52 and 80–91 execute the native `$E3F8` dispatcher and its `$E69E/$E6FE/$E75E/$E7D6` handlers. Native height and direction, entry/exit, one-shot sound 111 and private radio queue are committed. The ambient audio comparison is projected to avoid changing the shared device; the original ambient switching itself is not executed. Non-elevator properties are outside this bridge. The separate floor-switch display/loading ownership bridge from R421 remains.
- Version R422. Fresh GCC and Clang Linux x86-64 executables. The build uses the existing generated native CPU objects, with no source changes to those objects.

## Verification

ROM SHA-256: 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb. Private retail ROM excluded from archive.

Both compilers: `test_r422_ground` (1200 original `$11AB4` comparisons across 14 kinds + health, 5 characters, 16 floors; expanded inventory collection, refusal, private audio and transactional rollback); `test_r420_shared_tick` (720 committed controlled ticks, 24 split-screen renders, native inventory cycling and synthetic simultaneous door + health); `test_r416_retail_doors` (3 environments); `test_r415_mode` (enemy movement, attacks, actual damage and per-player invincibility); `test_r421_radio` (16 queue lengths, exact glyphs and expiry); `test_r421_native_nav` (28 directed stairs, 8 extended floor routes, 2 detours and 4 complete retail lift trips); `test_r421_native_lift` (12 Space Colony retarget/recovery tests). Logs in verification/r422. The navigation fixture uses the historical no-line-of-sight test contract for exact destination tiles. Tests are controlled/headless; not live visual or full campaign equivalence.

## Architectural blockers

The top-level GUI still suspends the SP instance for `r401_multiplayer_mode` / `r402_match_frame`; MP runs `zt_mp_lifecycle_tick` with scratch transactions, and SP runs the original `$1442` frame with native VBlank. Full coordinator unification still requires mapping original frame stages to private versus shared ownership and executing the same scheduling path in both modes, without breaking original VBlank timing. In particular `$16C8` includes D49A (view displacement raster), B9A6 (view geometry), E816 (map view), ECE2 (sprite list), ECC0 (restores temporary view offsets), B35C (doors, already migrated), 13182 (actors). EC1C applies temporary camera bob before presentation; ECC0 restores it. These are not all gameplay-only stages and must not blindly commit temporary view changes as world movement. Remaining gaps: original floor-switch loading/display, automap, complete native HUD/audio, full enemy pass and targeting, campaign progression, original Options menu row, live 32-bot performance and full visual parity. R422 does not make multiplayer identical to SP yet.
