# R378 — Shared enemy reactions and actor list scheduling (experimental)

This is a detached backend revision continuing R377. All new runtime logic is in `new/multiplayer/zt_mp_actor_pool.[ch]`. No original reconstructed source, generated CPU code, existing production host path, save format, or executable changed. Match launch remains disabled; included playable executables remain R371.

## World-scoped hit transaction

`zt_mp_hit_npc_world` first attempts the existing record-local adapter, then handles previously deferred external branches of `$187C8`, `$18B12` and `$1AFC6`. It requires an exact current target ticket, consistent native pool/lifecycle, idle link flag, and native link transport disabled. The scratch RAM, generations, RNG, actor changes and effect journal commit together; invalid parent pointers and unsupported callback branches are rejected without modifying input state or output journal. No device calls or network transmission occur.

`$157CA` allocates two through five effects on qualifying hits (DBF includes the zero iteration), up to the original counter cap of 16 and available native pool capacity. Native allocator fields, callback addresses, positions, randomized velocities, source fire/marked flag, and original 32-bit `$A5C` RNG are preserved. `$1AB6C/$1ABE0` traverse native actor order, select the original callback/state/distance family, use validated occupied owner records, and update the reaction state/timer and destination with original RNG. `$1AB6C` leaves D0=113; subsequent knockback uses that value. The local floor selector controls whether sound request 113 is journaled. No sound playback integration; the native comparison fixtures disable the audio device-enable word before executing the complete receiver. Owner pointers outside the occupied native pool are deliberately deferred, not generalized.

## Actor scheduling

`zt_mp_actor_gate_pass` implements the original `$131E8` list stage after the single-player proxy setup. It preserves entry order, previous positions, coordinate/level validity gates, original remote flag exception, byte countdown semantics, and removal through the native pool adapter. Its per-level monotonic clock permits skipped ticks (e.g. empty levels), rejects duplicate/out-of-order ticks and cannot be reused for another level. It currently commits only passes where every due callback is the original `$13298` no-op. A nontrivial due callback defers the *entire* pass, including its clock and removals; no actual NPC AI, full player proxy switching, or live scheduling integration is claimed. Tick cadence selection belongs to the future native backend.

## Verification per compiler (GCC and Clang)

- 1,152 complete native link receiver comparisons with three callback types, three message modes, 128 cases each; 2,232 spawned effects, 1,536 neighbor reactions, 192 sound requests. Effect cap, full actor pool, randomized native words, invalid parent rollback, and link-mode guard tested. RAM outside the scratch stack and payload matched exactly.
- 1,024 native list-stage comparisons (128 fixtures x eight passes); 1,417 removals and 10,390 native no-op dispatches. Actor records and pool metadata matched original `$131E8`; single-player proxy preamble intentionally excluded; all non-pool RAM remained untouched by the adapter. Duplicate pass rejected every time, nontrivial callback deferral atomic.
- 81 complete native scratch receiver comparisons from three controlled retail spawn maps `$08`, `$10`, `$22`: 48 spawned effects, 12 sound requests, no neighboring reaction observed in these retail snapshots. Camera placement is a controlled fixture; no live multiplayer gameplay exercised.
- Total new successful differential comparisons: 2,257 per compiler (4,514 combined). Final logs identical. Rebuilt and reran R377 native hit fixture: 4,096 sender comparisons, 21,990 controlled callback comparisons, 57 retail callback comparisons and 1,074 deferrals per compiler; logs identical. R370 coordinator and R371 Spycam regression targets exited zero.
- Initial nested test include and hexadecimal token spacing compilation errors corrected; initial DBF effect-count mismatch corrected. Failure logs retained. No fresh production build, sanitizer or physical controller test. Private ROM and quicksave hashes unchanged; neither distributed.

## Reproduction

```
make -j2 build/test_r378_world_hits_gcc build/test_r378_world_hits_clang
for cc in gcc clang; do
  ZT_AUDIO_DEVICE=null ./build/test_r378_world_hits_$cc '/path/to/Zero Tolerance.bin'
done
make -j2 build/test_r377_npc_hits_gcc build/test_r377_npc_hits_clang
for cc in gcc clang; do
  ZT_AUDIO_DEVICE=null ./build/test_r377_npc_hits_$cc '/path/to/Zero Tolerance.bin'
done
make test-r370-multiplayer test-r371-spycam
```

Inherited archive integrity: 5,413 of 5,417 regular files unchanged. Four changed: Makefile, README, and the existing experimental actor pool C/header. Next: scoped real actor behavior callbacks and lifecycle notifications; weapon-hit generation; native per-participant proxy and complete per-level scheduling integration.
