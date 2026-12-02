# RE #12 R332 — Mixed-input disk rewind regression

Parent: R331 lifecycle-validation package. Production executable version remains R330. Both playable binaries, production source, original C files and generated CPU sources are unchanged. No new production release or fix is claimed.

## Added
- `tests/test_r332_combat_replay.c`: repeated original game-loop-boundary disk capture/restore with neutral inputs at the save/restore boundary and held retail controller inputs between checkpoints. Tests boot character 0 through original frontend; expanded mode fills the inventory via injected original pickup dispatcher calls. Real retail routines subsequently handle inputs and inventory. Frame stabilization enabled. Each cycle checks eight replay-head digests (RAM, VDP, CPU, sound state and logical inventory), exact initial digest after restore, and the expanded bank/native slots/HUD quantity source at each tested head. It exercises the in-place disk restore API, not the X11 frontend runtime replacement path.
- `tests/test_r331_lifecycle.c`: optional test-main renaming guard for sharing existing test helpers. No change to the standalone lifecycle test behavior.
- `make test-r332-combat-replay ROM='/path/to/Zero Tolerance.bin'` compiles and runs the new suite under both compilers. The ROM is external and must match SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

## Results per compiler
| Mode | Save/load cycles | Matching replay heads | Expanded inventory checks | Quantity reductions | Removals | Selection changes |
|---|---:|---:|---:|---:|---:|---:|
| Original | 16 | 128 | N/A | N/A | N/A | N/A |
| Expanded | 76 | 608 | 1292 | 58 | 1 | 35 |
| Total | 92 | 736 | 1292 | 58 | 1 | 35 |

GCC and Clang strict builds passed with identical results. Logs are in `verification/r332/`. The diagnostics were linked against recovered previously compiled CPU/view/Z80 objects used in R331, with generated source and runtime header byte-checked against that working tree. Not a clean rebuild of all CPU objects. No release binary was rebuilt or renamed. The tests are controlled mixed inputs at the original gameplay-loop boundary, not full campaign playthroughs, actual X11 F5/F9 dispatch, reverse scrolling, physical gamepad, or exhaustive enemy encounters. Earlier reported crash remains unreproduced. The test exercises item depletion once, not all weapon depletion paths. No runtime diagnostic output location was changed; the test's temporary save file is not a crash log.
