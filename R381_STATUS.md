# RE #14 R381 — recovery and NPC-owner validation

Recovered exact R380 complete source and development-only archive, status report, user-supplied private retail ROM and quicksave. Archive CRC verified. Retail ROM SHA-256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb. Private ROM and save are not distributed. GCC 14.2.0 and Clang 17.0.0, GNU Make, Python, objcopy and native generation scripts present. Generated CPU and view and Z80 C recovered. No claim that all optional historical external tools were restored.

R381 adds a test only, not a gameplay change. R380 NPC-owner reaction recovery ($01ABD8/$01ABE0) checked against native $0131E8 list stage. 1,024 controlled cases, all 16 floors, all 48 map identities, both allocation orders, varying owner positions and signed velocity words, participant pose different from the owner. Two occupied actor slots per fixture. 1,024 invalid-owner host-policy deferrals (misaligned, cross-floor, unoccupied, out-of-range), checking unchanged RAM, lifecycle, clock and effect journal. Existing 9,792 comparisons and 2,048 deferrals rerun in same Clang test. Original proxy and native stack exclusions same as R380.

Fresh tests: R370 coordinator and R371 Spycam GCC and Clang passed. R380 full actor differential Clang passed. R381 Clang passed 10,816 total comparisons (1,024 new) and 3,072 deferral checks (1,024 new). Initial dual-compiler full rebuild exceeded execution limit; no fresh GCC R380/R381 differential pass claimed. Prior R380 GCC logs preserved. No live multiplayer launch, new production build, or hardware validation. Existing production executables remain R371.

Source integrity: archive 5,472 regular members; 5,471 byte-identical, only Makefile modified to add a test target. New test and verification files additive. No original or experimental gameplay implementation modified.

Reproduce:
```
make -j2 build/test_r381_npc_owner_clang
ZT_AUDIO_DEVICE=null ./build/test_r381_npc_owner_clang '/path/to/Zero Tolerance.bin'
make -j2 build/test_r381_npc_owner_gcc
ZT_AUDIO_DEVICE=null ./build/test_r381_npc_owner_gcc '/path/to/Zero Tolerance.bin'
make test-r370-multiplayer test-r371-spycam
```
Next: periodic target scans and close-range/windup transitions in state 8; validate target-specific attack dispatch before live shared scheduler integration.
