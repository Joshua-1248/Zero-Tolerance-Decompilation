# R376 — Native actor lifecycle and multiplayer hit routing

Continues R375. All new production-intended experimental code is isolated in `new/multiplayer/zt_mp_actor_pool.[ch]`; no protected source, generated CPU, current host path, save format or playable executable changed. The adapter is detached and single-owner. No match launch is enabled.

## Native actor pool

Original `$13466` scans 76-byte records beginning at RAM offset `$11E8` for the first zero status word (offset 4). Inserts after the previous physical slot or at the head, sets the five original callback entries, clears the two bytes and copies the original current-area byte, assigns native byte ID slot+1, sets status 1, and increments the native count at `$24E8`. Original `$13526` unlinks a caller-authorized active record and clears only its link and status, decrementing count. The new bounded C implementation preserves the entire native record (including stale fields not cleared by the original routine), and checks list/status agreement before any mutation. RAM and per-level generation metadata commit together; stale lifecycle snapshots and generation exhaustion reject. A free-and-reallocate through these APIs increments generation even if no intermediate snapshot is taken by another consumer. External native allocation/removal outside this API still needs explicit instrumentation or refresh; snapshots alone cannot detect invisible same-tick reuse. This is an allocator/unlink adapter, not an actor initializer or a full NPC scheduler. The previously audited `$186B8` pickup handler marks state 4 on successful receipt, so immediate generic unlink is not substituted for its original deferred despawn. That state transition and subsequent cleanup still need integration.

## Original link receiver format

`$16B02` constructs the native hit payload (opcode 6 ordinary or 7 fire, one byte actor ID, three big-endian words: D3 direction X, D4 direction Y, D0 magnitude). The corresponding `$1C8F4` and `$1C8A2` receivers use ID zero for the recipient's local injury routines `$D800` and `$D7DC`; nonzero IDs walk the actor list, skipping status bit `$20`, then dispatch the first matching record's callback at offset 10. The new codec validates exact eight-byte messages. The nonzero route resolves a generation-bearing target ticket; revalidation rejects stale identities, changed callback, changed first-match priority or another level. No arbitrary callback is executed by the target resolver. ID-zero delivery calls R375's scoped injury transaction with caller-supplied native callback. Fixtures use the full actual link receivers on scratch RAM, including native link flag behavior; no serial I/O or device effects are replayed. Player ID, source level, authoritative hit generation, deduplication, damage policy, scoring and delivery order belong to the future shared-world runtime; no real PvP shooting is claimed.

## Verification per compiler

- 4,275 counted full-RAM differential allocator/unlink comparisons, including full capacity, patterned holes, 4,096 deterministic mixed allocation/removal operations, stale identity, overflow and invalid list/status guards.
- 4,080 native link hit receiver lookups, covering eight actor-list patterns, both message types, all 255 nonzero IDs; 206 reached the actual callback dispatch checkpoint (before execution). Both compilers matched target pointer, callback address and D0/D3/D4 words; malformed packets, recycled slots and wrong-level lookups rejected.
- 510 complete original link receiver scratch injury transactions across all five characters, both damage types, three protection states and 17 magnitudes. Committed injury and inventory spans match the full native reference; actor pool remains unchanged. Two expanded hidden-protection depletion sequences (vest and suit), plus unprotected hits, passed.
- All 48 retail map slots initialized and ran 90 gameplay VBlanks each, no clipping cheat. 96 additional full-RAM allocator/unlink comparisons on private copies of actual map states. Only two existing actor-record observations; not a populated campaign combat soak. No live game memory mutated by the scratch operations.
- 8,961 counted comparisons per compiler (17,922 combined) in the four numerical categories above; additional helper operations and guard checks not counted. Final logs byte-identical and both exit codes zero. Coordinator and Spycam fixtures rerun and passed.
- Strict GCC and Clang test compilation. Initial fixture builds failed due to a nested `main` macro, tokenization of adjacent hexadecimal literals, then a header-order error; retained logs, corrected test code. No fresh production build, sanitizer run, physical controller or live multiplayer testing performed.
- Private retail ROM and quicksave SHA-256 unchanged; neither is included.

## Reproduce

```
make -j2 build/test_r376_actor_pool_gcc build/test_r376_actor_pool_clang
for cc in gcc clang; do
  ZT_AUDIO_DEVICE=null ./build/test_r376_actor_pool_$cc '/path/to/Zero Tolerance.bin'
done
make test-r370-multiplayer test-r371-spycam
```

Test-only object copies export four additional original generated functions. No production code is patched. Next: connect native allocation/deallocation events to generation tracking, audit and execute genuine actor hit callbacks and their mutation effects, finish actual pickup state transition/cleanup and integrate shared NPC scheduling/weapon hit generation. Only after a real native shared-world backend exists should multiplayer launch be enabled.

Inherited archive integrity: 5,377 of 5,379 regular entries unchanged; only Makefile and README differ. Included playable executables remain R371.
