# R374 — Shared pickup ownership and independent original inventories

Continues R373. Adds `new/multiplayer/zt_mp_pickups.[ch]` without changing production source or executables. One serial level owner holds a pickup ledger keyed by native slot and monotonically increasing per-slot generation. The level value is the encoded retail map slot (00–2F), not a portable native pointer. A future contact adapter must establish the genuine pickup identity, eligibility, kind and amount before publishing and collecting; this module does not spawn objects or determine contact. A refusal (full inventory, max quantity, nonzero phase, or busy state) does not consume the pickup. Receipt uses original R24 semantics, with host ownership and recipient inventory committed only after success. Incoming amount scratch value is restored; unresolved display/palette hooks are carried as flags, not executed. Health and character state are captured but never changed by this grant stage. Original five-slot inventory only; expanded inventory bank, health pickups, item consumption, actor damage, native despawn, sound/HUD playback, bot collection, and live gameplay integration remain outstanding.

The native actor snapshot captures the original 64-slot pool's active linked list ($FF24E8/$FF24EA), each raw 76-byte record, occupancy and list order. Invalid pointer, count, cycle, or nonterminating chain is rejected before committing output. Records contain original bus addresses; they must not be transplanted into another runtime. This is a read-only observation, not a full state save or actor-generation inference.

## Verification

GCC and Clang strict test builds passed, with byte-identical logs. Per compiler: 840 synthetic cases (14 item IDs × four inventory configurations × five slot rotations × three quantity choices) compare actual generated original receipt entry $011084 via the existing diagnostic export to the detached adapter. Compare outcome/D7, all five item slots, selection/status bytes, item count, active attribute, special references, screen timer, health/phase/character, and native return stack. Hardware reads return zero/writes are discarded; full screen state, VDP, and audio are not certified. The original routine is called directly, not via a native pickup contact handler. Test inputs are controlled, including some quantities and slot arrangements not necessarily naturally encountered.

Both compilers passed 36 rotated contention scenarios (1,296 attempts; one successful collector per scenario), plus an initial full-inventory refusal, cross-level isolation, stale generation, busy and phase guard tests. Independent health and noncollecting inventories remain unchanged. Synthetic actor list tests cover two distant slots, malformed links and cycles. Twelve actual retail map slots boot individually (00,01,02,03,10,11,15,16,20,21,22,23), with 120 ordinary idle VBlanks after controlled selection. Capture original inventory and actor list at a native loop head. One actor record present among these idle snapshots. 168 additional receipt comparisons per compiler use scratch copies of those snapshots with phase and busy gates cleared, never moving the live game for these comparisons. Initial scratch test failed at slot 10 because eligibility was not normalized; failed logs retained. The corrected test passed. Three additional controlled spawn scenarios (08,10,22) reposition the fixture player near original enemy markers while parked; ordinary native ticks spawn an actor in each. All three captured populated lists match their original 76-byte records. No natural playthrough or live shared actors are claimed.

Totals: 1,008 successful receipt comparisons per compiler, 2,016 across both. Original coordinator and Spycam fixture regressions rerun successfully. No fresh production compilation, physical gamepad, or display testing. No ROM or private save distributed. Playable binaries remain R371; match launching disabled.

## Reproduce

```
make -j2 build/test_r374_pickups_gcc build/test_r374_pickups_clang
for cc in gcc clang; do
  ZT_AUDIO_DEVICE=null ./build/test_r374_pickups_$cc '/path/to/Zero Tolerance.bin'
done
make test-r370-multiplayer test-r371-spycam
```

Next: shared actor lifecycle and pickup contact/consumption integration, extended inventory, then native damage/combat and bot decisions.

Archive integrity: 5,337 of 5,339 inherited regular files remain byte-identical. Only Makefile and README modified.
