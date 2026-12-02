# R387 — Consolidated experimental multiplayer combat

Baseline: R386. New gameplay code is confined to `new/multiplayer/`. Original game and production executables are unchanged. This is not a playable multiplayer release.

## Implemented

- Ordered actor scheduler combat transactions with participant-specific injury through native scratch callbacks, protective equipment, expanded inventory bank synchronization, same-tick defeat and retargeting. Host defeat policy is health zero or negative; native succession and respawn are not implemented.
- NPC-directed local whitelisted hit callbacks and active-enemy `$1AFC6` lethal/nonlethal paths, in actor-list order. Unhandled target/callback paths defer atomically.
- Native death conversion `$1AAE4/$1B8D8`, objective count `$57E0C`, message queue/timer, corpse movement and friction `$1AEB4/$1B97A`, wall sound 54, distant fallback `$160E8`, map tile restoration/removal. Redraw is journaled, not played through VDP. Nearby corpse receipt and unsupported paths remain deferred.
- Independent per-view, same-level/floor audio journal routing, nested attack sounds and once-only batch delivery, including Spycam. Sink must accept batches atomically. No actual device playback.
- Opt-in combat coordinator tick using existing backend interface. Actual coordinator start/tick exercised in controlled headless Co-Op and Deathmatch fixtures, including cross-level movement and Spycam. Nonzero gameplay commands deliberately rejected. Atomicity is per-level; a later level failure does not undo a previously committed level. No playable match, full player movement/weapon/bot/PvP/rendering integration or GUI launch.

## Verification

Final Clang and mixed GCC-host/Clang-reference test outputs identical. The recovered generated CPU/view/Z80 objects were compiled with Clang in the mixed test. A full GCC reference build was not performed. Strict GCC compilation of new gameplay code passed.

Per compiler configuration: 576 ordered two-hit participant transactions (1,152 native injury calls), 1,024 NPC-directed native list comparisons, 1,024 death transitions, 2,048 active-enemy hit comparisons, 1,024 objective counter/queue transitions and 2,048 corpse updates (including 1,024 wall sounds and 256 fallback removals). 7,168 list-stage comparisons + 1,152 injury calls = 8,320 native checks. 256 late-callback rollback fixtures, expanded vest-bank debit/rollback, same-tick defeat/retarget, and two headless coordinator modes, duplicate suppression, sink refusal and unhandled input guard passed. Covers 36 IDs, 48 map identities, 16 floors, five characters and four vest amounts in controlled injury fixtures. Not complete playthrough or hardware verification. Native reference scratch/proxy/IO differences are scoped by tests; these are not global game-state equivalence claims.

R386, R385, R382, R380 differential regressions passed under Clang (32,192 comparisons). GCC and Clang coordinator and Spycam regressions passed. Initial compilation failures retained in logs and corrected. See `verification/r387/`.

## Reproduction

Use private, unchanged 2 MiB retail ROM SHA256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

```
make test-r387-combat-clang ROM='/path/to/Zero Tolerance.bin'
make test-r387-combat-mixed ROM='/path/to/Zero Tolerance.bin'
make test-r370-multiplayer test-r371-spycam
```

The mixed fixture was built and executed using the corresponding manual compiler invocation; the new Makefile recipe mirrors it. The complete clean rebuild through that recipe was not independently rerun. ROM, private quicksave and temporary build objects are excluded. Existing production binaries are not rebuilt. See source integrity JSON for exact inherited-file audit.
