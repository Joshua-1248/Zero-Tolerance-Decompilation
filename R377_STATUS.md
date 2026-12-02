# R377 — Native record-local actor damage and corrected link hit routing

Experimental continuation of R376. All changes are confined to the existing `new/multiplayer/zt_mp_actor_pool.[ch]`, verification fixtures, Makefile and documentation. No original reconstructed source, generated CPU code, existing production host path, save format or executable changed. Match launch remains disabled.

## Retail link dispatch correction

The actual 27-entry dispatch table at ROM `$1C54C` maps opcode 6 to `$1C902` (ordinary damage), opcode 7 to `$1C8F4` (ordinary damage with byte `$26F0` set during receipt), and opcode 26 to `$1C8A2` (fire injury for ID zero). R376 incorrectly labeled 7 as fire because its fixture called the intended receiver directly rather than dispatching on the packet opcode. This is corrected in the experimental packet codec and mode-aware player delivery. The original `$16B02` sender chooses 26 when `$26F1` is nonzero, otherwise 7 when `$26F0` is nonzero, otherwise 6. Each has an eight-byte payload; original actor ID and three big-endian words are preserved. The native sender differential stops at `$1C03A` before transmission. There is no network transport or actual weapon-hit detection. Existing R376 historical report and pre-correction logs retained as historical evidence, not the authoritative mapping.

## Actor hit callback integration

The bounded record-local adapter checks matching world RAM/lifecycle, the current first-match target ticket (level, slot, generation and callback), and an idle link flag before changing anything. It reproduces original word arithmetic, signed division overflow, ASR rounding, knockback, reaction counters and the documented health field behavior. It commits the complete affected record and refreshed lifecycle record together. It does not alter another actor, the map, inventory or the CPU stack. If a hit changes the target's callback, the old ticket is no longer valid even when its generation remains current. It uses already-authorized hit words, not a new collision or damage model.

Supported record-local callback addresses: `$13298` (original no-op), `$1570C`, `$18832`, `$18B7C`, `$1901C`, `$194FC`, `$19A04`, `$1A1CC`, `$1A8C8`, `$1B030`, `$1B890`, `$1B9BC`. Additional partially supported active actor callbacks `$187C8`, `$18B12`, `$1AFC6` were observed in controlled retail spawns. The first two can call `$157CA` to allocate effects on sufficiently strong lethal hits. `$1AFC6` can change its own damage callback to `$1B030` on a lethal transition, or call `$1AB6C` to affect neighboring actors and sound on other branches. All branches requiring external effects are rejected/deferred **before any RAM or lifecycle mutation**. No partial damage commit is made. Unsupported callbacks remain deferred. This is not a complete actor simulation, death/respawn system or scorekeeper.

## Verification per compiler

- 4,096 original sender payload comparisons, all 256 byte IDs and 16 flag combinations, verifying actual ROM dispatch table and codec roundtrip.
- 23,040 controlled callback cases, 15 addresses x 3 packet modes x 512 input cases: 21,990 full receiver comparisons (all RAM except scratch stack and payload matched; write footprint checked); 1,050 deferred external-effect branches stopped at the original call checkpoint and verified rollback. Covers native signed-word edge cases, deterministic random inputs, duplicate IDs, skipped remote records, generation and callback revalidation.
- 3 actual native actor snapshots on controlled spawn maps `$08`, `$10`, `$22`; 81 scratch cases, 57 full receiver comparisons and 24 deferred branches. No actual live enemy damage was applied; the fixtures change camera position to provoke spawns and run ordinary native timing, then copy the completed RAM image.
- R376 fixture updated for all three true receiver modes: 4,275 full-RAM allocator/unlink comparisons, 6,120 lookup comparisons (309 dispatch checkpoints), 765 complete scoped player injury transactions including marked ordinary damage; hidden vest/suit depletion checked in both ordinary modes and fire mode. All 48 retail maps reinitialized for 96 scratch pool comparisons. Final logs complete and byte-identical; the final paired regression wrapper did not retain individual process exit codes, but each reached its final PASS line. Earlier two-mode regression did retain exit codes and passed both.
- R370 coordinator and R371 Spycam tests rerun, exit zero. New R377 test builds and executions exit zero for both compilers, final logs identical. 37,399 counted successful differential comparisons per compiler (74,798 combined); 1,074 additional verified deferrals per compiler, not counted as completed callbacks. Initial fixture build errors (duplicate helper name and misleading indentation) and an incorrect `$1AFC6` branch interpretation caused intermediate failures; retained logs and corrected the guard. No new production compile, live multiplayer, physical controller or sanitizer test.
- Private ROM and save hashes unchanged; neither included.

## Reproduce

```
make -j2 build/test_r377_npc_hits_gcc build/test_r377_npc_hits_clang build/test_r376_actor_pool_gcc build/test_r376_actor_pool_clang
for cc in gcc clang; do
  ZT_AUDIO_DEVICE=null ./build/test_r377_npc_hits_$cc '/path/to/Zero Tolerance.bin'
  ZT_AUDIO_DEVICE=null ./build/test_r376_actor_pool_$cc '/path/to/Zero Tolerance.bin'
done
make test-r370-multiplayer test-r371-spycam
```

Inherited archive integrity: 5,387 of 5,392 entries unchanged; only Makefile, README, experimental actor pool C/header and R376 test fixture changed. Included playable executables remain R371. Next: execute and journal the external-effect branches, instrument actual allocator events, connect the native weapon hit emitter and build shared NPC scheduling around authoritative per-level state.
