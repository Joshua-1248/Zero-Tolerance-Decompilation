# Zero Tolerance RE #12 — R305 automatic game-loop dispatch checkpoint

Parent: R304. This is a development checkpoint, **not a playable Extended Inventory release**. Both retained production executables still report R301. The new GCC and Clang executables under `diagnostics/linux/` are retail-backed automated test runners, not games. The ROM is external; SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

## Automatic hook implementation
- `tools/r305_inventory_hooks.py` wraps ten original function entry points in a generated diagnostic copy of the R208 adapted translation. With no thread-local inventory registered, wrappers invoke original functions directly. The registered diagnostic dispatch uses R304 transaction functions for `$1125E`, `$11084`, and the five original passive debit routines. It remaps the actual native `$108D6` SAT records after generation. It intercepts the existing host Previous Weapon edge before R289 can mutate the five-slot selection permutation. It uses the original cycle sound/attribute path, not a second simulation.
- The diagnostic refuses entry into `$102C` and `$109E6` while attached, and faults on unexpected nested or failed adapter calls. These guards are not a complete lifecycle implementation. Never use this build for normal campaign play.
- The test registers the bank once at the real `$1442` loop head and leaves it registered while the normal original game runs. Controller C-bit input drives Next; Previous uses the public `zt_r158_game_modern_set` API. Five slots visible, 15 selectable including empties and reserved slot 15. Test-only injected pickups execute the actual generated entry wrapper; no natural world pickup was encountered in this test. The selection grid is validated on a VDP copy, not yet installed in the production renderer.

## Verification (per compiler, identical outputs)
- All five original character boot/selection paths; starting five slots preserved, extra ten slots empty.
- One complete forward and backward selection circuit with original inventory, then another pair with the 14-kind test fixture: 150 forward + 150 backward control-driven changes. Each returns to original logical selection; reserved fists slot remains empty.
- 70 injected pickup dispatches (14 kinds per character); full 14-kind ownership confirmed after fill. 19 automatically dispatched passive debits during subsequent ordinary gameplay. No natural collision-driven pickup validation.
- 2,086 actual game-thread native SAT remaps; 300 grid-copy checks on live VDP snapshots; no physical controller, live X11 presentation, combat, save/password, level transition, character death, or full campaign claim.
- Both diagnostic compilers succeeded: translated CPU `-O0 -g0`, host and test `-O2 -g -std=c11 -Wall -Wextra -Werror -pedantic`; original view/Z80 objects inherited from R304. No fresh sanitizer run for R305. 2,751 existing archive files compared: only Makefile changed (diagnostic targets added), no missing files. All original C, translated source, and R301 binaries unchanged.

## Run the diagnostic
From source root: `make test-r305-hooks ROM='/path/to/Zero Tolerance.bin'` (requires GCC and Clang; make compiles generated objects). Or run `ZT_AUDIO_DEVICE=null ./diagnostics/linux/gcc/test_r305_hooks '/path/to/Zero Tolerance.bin'` or the clang equivalent. These runners terminate after five automated test sessions. No original ROM is included.

## Remaining work
See `inventory_re12/R305_LIFECYCLE_NOTES.md` for the actual five-slot export/reconstruction paths. Need full-bank preservation across level and world changes, appropriate death/character handling, password policy, actual collision-driven pickups, ammunition/animation/cheat and display effect verification, production presentation grid hook and safe toggle semantics before exposing the enhancement in the menu. Original password cannot represent all 14 items; do not silently lose equipment. Production binaries remain deliberately unchanged.
