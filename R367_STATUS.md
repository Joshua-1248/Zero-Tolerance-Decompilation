# R367 — Equipment toggles and inventory cheats

Baseline: R366 verification source, production R362. New production GCC/Clang binaries are R367.

## Controls
- F12 > Enhancements > Toggle Equipment: Flashlight, Night Vision Goggles, Bio-Scanner. Enter (or gamepad Start in the menu) toggles an owned item and resumes gameplay. Off retains ownership and remaining charge. The original lighting priority is retained. No new in-game bindings.
- F12 > Cheats: Infinite Item Usage (default off, persisted in `zt_cheats.cfg`); Give All Weapons with extended inventory active; Give Weapon otherwise; Give Item in either mode. The actual live inventory mode controls availability, not a setting pending a new campaign.
- Grant quantities use the retail cap table at $11240 and original pickup dispatcher. Original full inventory refuses a new type rather than overwriting an item. Eight weapon types (including mines and grenades), six equipment types.
- Infinite Item Usage protects existing equipment from debit, including last-charge removal. Includes selected mine/grenade/extinguisher consumption and two fractional extinguisher hooks. Infinite Ammo remains independently configurable. No item is created just by activating Infinite Item Usage.

## Implementation
New `src/native_items_r367.c/.h` services requests at the original game loop head $1442 on the native worker. The host menu queues actions only while parked; one grant per game-loop head for Give All. The original pickup/palette routines are used, retaining original guest registers across the host-requested call. The two new generated hooks protect extinguisher fractional comparisons. Existing code generation and original recovered C remain unchanged. New cheat preference is excluded from the legacy on-disk save payload; equipment activation/charge are ordinary original RAM and expanded bank state. Pending grant requests are not serialized; save waits for completion.

## Verified (both GCC and Clang)
- Production link/build succeeded; unchanged generated view/Z80 and original C libraries reused.
- Retail ROM exact hash: 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb.
- Headless test: original shotgun and flashlight grant, original all-weapons rejection, full original inventory no-overwrite rejection, all eight weapons and six equipment grants in expanded mode, individual on/off toggles, 1,000 idle VBlanks per inventory mode with infinite passive charges, off-state charge preservation with infinite disabled and normal consumption after activation (each 2560 -> 2304 in the tested intervals), disk quicksave with equipment off, pre-R367 user quicksave load.
- Live X11 test (Xvfb, recovered save): actual F12 navigation to Give All Weapons, Give Item flashlight, Toggle Equipment flashlight, Infinite Item Usage persisted; clean exit, save bytes unchanged.
- The original recovered save was used read-only, not distributed.

## Limits
No dedicated direct gameplay toggle bindings, physical controller/display verification, new long-duration idle soak, or exhaustive item effect testing. Full combat validation of mine/grenade use, fractional extinguisher usage, damage-related vest/suit consumption, and toggled equipment across level/world transitions and character succession is still outstanding. The headless tests establish actual passive consumption and grants, not every consumption path. X11 test uses keyboard events. Existing original C, audio, renderer, and inventory bank implementations are unchanged; the inventory dispatcher and save adapter have intentional host-side changes.

## Reproduce
```
make build/zt_pc build/zt_pc_clang
make build/test_r367_items_gcc build/test_r367_items_clang
ZT_AUDIO_DEVICE=null build/test_r367_items_gcc '/path/to/Zero Tolerance.bin' [optional-old-quicksave]
ZT_AUDIO_DEVICE=null build/test_r367_items_clang '/path/to/Zero Tolerance.bin' [optional-old-quicksave]
```
For the reported save only, `python3 tests/test_r367_items_x11.py ROM build/zt_pc SAVE matched` (and `build/zt_pc_clang`). Requires Xvfb, libX11, libXtst, xwininfo. Test logs in `verification/r367/`.
