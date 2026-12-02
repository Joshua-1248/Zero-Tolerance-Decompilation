# Zero Tolerance (Genesis) — R163 Quick Turn addendum

**Starting point:** R163 `2b73b87` (independent high-resolution sprite depth foundation).  This is an isolated Modern-controls patch, **not** the unfinished R164 original-sprite integration.

## Implemented

- Added `Quick Turn (180 CW)` to F12 -> Modern keyboard + gamepad bindings. Default keyboard binding `Q`; gamepad binding unbound by default and configurable through the existing AVP-style capture UI. User-edited bindings are preserved in `zt_modern_controls.cfg`.
- Modern input captures the Quick Turn press as a distinct action; it **never** sends Genesis button combinations.
- The 60 Hz host VBlank input handler edge-latches a press until the original player-motion routine is reached. This protects short taps when the original gameplay loop is running below the host VBlank rate. Holding the key/button produces exactly one turn until released and pressed again.
- The original game angle is at `$FF0E04` and uses a 512-unit full revolution. The next controllable native player-motion step advances it by exactly 256, modulo 512. The original `$DC84` direction-vector calculation then uses the new angle. No original `68000` generated blocks, renderer, enemy AI, weapon code, analog movement, or original Genesis controls were modified.
- The old Modern-binding rows have been shifted by one; left-stick/right-stick axis and dead-zone controls retain their behavior, while the extra action fits in the F12 menu.
- Smooth Presentation's existing snap at angle differences >64 prevents the half-turn from being stretched into a slow spin.

## Tested

- `make -j2 all`: PASS, GCC and Clang native Linux executables built.
- `make -j6 test ROM=/private/retail-reference.bin`: PASS, complete inherited ROM-backed suite (105 `PASS` log lines).
- `make test-r159-host test-r160-direct`: PASS, GCC and Clang.
- `make test-r163-quickturn-game ROM=/private/retail-reference.bin R163_QUICKTURN_START=/private/docking1.full`: PASS, GCC and Clang. The live original Docking Bay gameplay moved from heading 0 to 256 once, for 117 completed game passes per compiler. The test presses Quick Turn for only one host VBlank, then releases it.
- GCC and Clang AddressSanitizer+UndefinedBehaviorSanitizer of direct-controls tests: PASS, with no reports.
- `test_r159_window_controls_x11.py`, including a Modern Q key press after entering original native gameplay and exercising resizing/F12: PASS on GCC and PASS on Clang retry. The first Clang X11 run failed the preexisting portrait-window pixel-capture assertion *before gameplay*; the rerun passed with identical source.
- `git diff --check`: PASS.

## Unresolved outside this addendum

- User's crash when **taking damage while crouched**: still not positively reproduced and fixed by this patch. Keep the native-fault report enabled and investigate the crouch/pain transition separately.
- R164 actor sprite high-resolution composition: independent branch; merge this Quick Turn change on top of that branch, not the other way around.
- Window-Resolution 3D, original sound output and original main-menu continuation remain incomplete.

## Verification inputs

Private original retail ROM (SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`) and private `docking1.full` initial game snapshot were used only for verification. Neither is packaged or distributed.
