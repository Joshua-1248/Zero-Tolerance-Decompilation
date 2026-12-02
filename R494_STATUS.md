# R494 — multiplayer campaign parity sweep

Baseline: R493. The original retail cartridge (SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`) is authoritative; no cartridge image is bundled. R494 is NOT a completed co-op campaign. This revision addresses three observed failure classes and a fourth off-floor explosion lifecycle failure, preserving the original generated CPU and original C source. No crash guard was disabled.

## Production changes

- `new/multiplayer/zt_mp_actor_pool.c`: the native rocket callback `$14196` calls the area routine `$16294`. Its first phase changes shared map/NPC state (including hit-reaction pursuit coordinates); replaying this phase against a different participant previously changed shared bytes and rejected the whole gameplay transaction. Run the shared phase under the same canonical local proxy for each validation replay, then project the intended participant at `$1633C`, the original player-only damage phase. Continue requiring identical shared spans and transition journal. Commit the canonical shared result once and each private damage event once. No new damage formula. Enable original off-floor `$14196` callback using an actual living participant on another floor, preserving the original floor check and animation/removal. No cross-floor damage introduced.
- Native corpse callbacks `$186B8`, `$19FD2`, `$1B6A2`: intercept the five exact native `$11084` receipt call sites (returns `$1874C`, `$1A06E`, `$1A0E0`, `$1B73E`, `$1B7B0`). Route the original item kind and RNG-derived quantity to the private player inventory during the actor transaction; return its acceptance/refusal in D7 before the original caller compares it. The disposable native world scratch still executes the receipt, but no private data from that scratch is committed. Consume the corpse only through the native accepted branch. Journal sound 105 once and use original ROM message pointers. Ordered earlier route events are flushed before the synchronous receipt; all private and world changes remain within the enclosing transaction. Capped/busy/dead recipients refuse, not abort. Existing typed soldier corpse route remains compatible. For pickup events `target_slot` represents the kind (zero is legacy kind 10), never an NPC target; no ABI layout change.
- `zt_mp_weapon.c`, `zt_mp_lifecycle.c`: carry native `$FF2728` pickup retry word through ordinary weapon depletion and equipment update/toggle, not only injury. Ground-item contact code already processes the native retry. Do not force item acceptance or remove full-inventory restrictions.
- `src/native_present_r158.c`: reuse a caller-supplied private VDP snapshot rather than allocating a second 66,456-byte snapshot and copying back. Existing fallback remains. Exact output; mixed microbenchmark results, not an FPS claim.
- `src/main.c`: revision R494.

## Verified this revision

Each compiler passed:

| Suite | Coverage |
|---|---|
| Original five special weapons | 30 live directed cases, 3000 rendered frames; R493 baseline 18 pass, 12 fail, 2120 frames |
| Remaining firing weapons | 24 live directed cases, 2400 rendered frames |
| Corpse receipts | 48 controlled live-mode native callback cases, 24 accepted/24 refused, both inventory modes, all 3 item kinds |
| Ground retry | 6 actual last-round depletion cases, three regions × co-op/DM |
| Walking pickups | 12 controlled adjacent starting positions on actual retail map tiles, 120 frames |
| Existing retail pickups | 52 accepted, 6 refused, 116 follow-up frames |
| Off-floor rocket | 32 cases, 160 ticks, native map/frame/removal parity, no cross-floor injury |
| Existing native weapon tests | all 15 × 160-tick directed cases, plus two-player area hit; both players HP 84, injured mask 3 |
| Existing off-floor native tests | 96 native scheduler comparisons, 80 explosion comparisons |
| Retail enemy activation | 1430 directed co-op ticks, all ten enemy classes, 191 selected-actor events, 46 hits, 19 player injury ticks |
| Floor routes | 28/28 directed stair approaches, 4/4 complete lift trips, 2/2 each repeated/extended/long/cross-region routes and same-floor detours (routing harness, not campaign playthrough) |
| Legacy corpse suite | 1152 exact native receipt cases, 128 rollback cases, 288 contention/bank fixtures |
| Analog/jump/selection | 76 regression cases |
| Inventory and feedback | prior 320-frame inventory suite and Spycam/damage suite |
| SP snapshot reuse | 126 exact comparisons, 45 modified snapshots, 54 cache-used cases; native VDP unchanged |

The live firing sweep is invincibility-assisted, with two local human slots and controlled inputs. The direct native weapon regression separately confirms damage and other-floor isolation without relying on invincibility. The corpse fixture seeds native callback records to cover the five exact receipt sites; it is not a full kill-to-loot playthrough. Walking and standing retries use actual retail map tiles, but starting positions are directed. Off-floor rocket fixtures compare the original `$131E8` scheduler for animation/removal and map, not every possible surrounding NPC layout. Older `r412` generic link attempt failed because the fixture defines its own actor helpers; the actual Makefile target passed on both compilers. `clang-tests.exit` records an initial test formatting compile error, corrected and rerun in `live-clang.exit`. Baseline corpse and retry tests intentionally abort on the demonstrated failure; exit 134 is expected. Historical logs retained.

## Confirmed remaining campaign blockers (priority order)

1. **Live region completion:** `zt_mp_lifecycle_tick` journals the original transition producer/countdown, but explicitly does not execute `$1A40`. `zt_mp_campaign_region_plan` and `zt_mp_campaign_region_load_metadata` only cover the original serialization/loader prefix through `$1154`; no complete native loader/VDP/audio handoff to the next shared world exists. `level_new` only accepts the currently initialized map, and the live renderer uses region-specific templates. The actual complete region transition must preserve every participant's private inventory/health/character/bank while changing the shared map once and retaining the session, clocks, input and Spycam state. Do not reset by starting a fresh match or fake a region jump. Original ending `$976` is not wired either.
2. Co-op retains defeated players; full native roster succession/death outcome and all-dead campaign handling remain unimplemented/unverified. Do not silently substitute DM respawning for co-op behavior.
3. Verify native objective-triggered floor exit and inter-region transitions in a continuous uncheated campaign, all enemy and destructible variants, all actor callbacks under contention, and same-floor/off-floor effects under natural travel. Current guards correctly roll back unsupported native transactions; more coverage is required to ensure legitimate cases do not trigger them.
4. Multiplayer expanded inventory persistence across region loads, special equipment depletion on natural play, environmental hazard and scripted events, AI navigation/combat under multiple real players/bots, and native audio/VDP progression across transitions need complete end-to-end testing. Existing isolated tests are not proof of total parity.
5. Physical controller, full external HD pack and physical gameplay FPS remain outstanding. No physical GPU/display benchmark in R494.

Snapshot microbenchmark (960 compositor calls each path): GCC 1.0902 -> 1.0453 ms, Clang 1.1760 -> 1.1987 ms. Mixed timings: overhead reduction only, no claimed gameplay speedup.

## Build and evidence

Both production executables were freshly relinked with recompiled changed sources, cached unchanged generated/host objects. No clean-from-scratch rebuild claim. Run `make -j2 all` for clean builds. Logs under `verification/r494/` and `verification/r494/campaign/`; incremental helper scripts assume the existing R488 object cache. Previous archives' source retained. The complete original/generated protected set is 64 files. Package excludes build cache and ROM.
