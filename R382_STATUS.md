# R382 — Native state-9 quiet attack preparation (experimental)

Continues R381. Original reconstructed game, generated CPU, production host and R371 executables are unchanged. No match launch or live multiplayer integration.

## Implementation
- Native $01A958/$01AA1C: transition state 8 to state 9 after a completed countdown or realized movement distance <=4; native initial countdown 10, decremented on the same tick to 9.
- State 9 uses the original waypoint movement/collision and doubled realized displacement. Quiet countdown ticks continue only if the existing owner is valid and in range and no periodic target rescan is due.
- Countdown reaching zero takes the living recovery path $01ABD8, including the existing native RNG and participant/NPC owner projection. Negative health defers. The result has a distinct `windup` mask; recovery can also set `recovered`.
- Countdown 6 (attack action), 5 and 4 (sound), close damage, periodic scans and out-of-range fallback are still unsupported and atomically defer. No attack, sound, or damage is synthesized.

## Verification
Clang full native scheduler comparisons against exact recovered 2 MiB ROM: 2,560 new comparisons (256 living exits), 1,536 atomic deferrals. Controlled fixtures cover all 48 map identities and 16 floors, not full retail playthroughs. R381 regression passes: 6,144 debris, 1,024 living hit reactions, 2,048 pursuit, 576 moving peer, 1,024 NPC owner comparisons; 3,072 deferrals. R380/R381 fixtures updated because prior imminent windup is now supported: explicit action and close damage fixtures still test rollback. Initial fixture macro collision and two invalid deferral fixture assumptions corrected; logs retained. GCC strict standalone actor pool compilation and both compiler coordinator/Spycam fixtures passed. Full GCC native differential build not rerun; no sanitizer or hardware test.

Reproduce: `make build/test_r382_windup_clang build/test_r381_npc_owner_clang`; run both executables with the exact retail ROM path and `ZT_AUDIO_DEVICE=null`. `make test-r370-multiplayer test-r371-spycam`.

Next: native target scan and fallback; attack line-of-sight/action and target-specific damage/audio routing; live integration.
