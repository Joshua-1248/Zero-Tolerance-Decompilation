# R371 — Per-player Spycam bindings and native frame verification

## Implemented

The host-only extended multiplayer options now include `Spycam Bindings...` (both Co-op and Deathmatch). Eight rows configure Spy Next Player and Spy Previous Player for P1–P4, with separate keyboard and gamepad columns. Defaults are unbound, deliberately avoiding reassignment of existing controls. Enter captures; Tab switches columns; Delete clears; Escape cancels or returns. Settings persist in `zt_multiplayer.cfg`; old configs load with unbound Spycam actions. Keyboard duplicates are rejected across profiles; pad tokens are independent per player, and duplicate tokens within a profile are rejected. The menu checks existing primary gameplay controls at assignment time. Secondary physical controller ownership and later rebind conflict reconciliation remain future integration tasks. Current gamepad capture uses the existing host joystick to select a token for the chosen profile; it does not assign a physical device to that player.

The new coordinator input API samples configured keys and viewer-owned pad tokens via host callbacks, with independent keyboard and pad edge latches, short tap support, simultaneous opposite-edge cancellation, and pause/disabled gating. Next/previous wraps through all human and bot slots including the viewer's own view. The target follows a subject's level changes without moving the viewer. No original game input, timing, assets or gameplay rules were changed. The reference port's two named Spycam actions and unassigned defaults were used as the behavioral model; the new code is Zero Tolerance-specific.

## Verification

- GCC and Clang production builds report R371. Existing R370 coordinator tests pass (menu row-count assertions updated for the additional submenu).
- Both compilers passed the new strict unit fixtures and ASan/UBSan, fatal on error. Config round trips, old config migration, duplicate/malformed binding normalization, 288 directional cycles per compiler, held input, controller tap and callback ownership, conflicting simultaneous directions, pause gating, cross-level target following and multiple viewers watching the same subject all passed. These are coordinator fixtures, not live multiplayer.
- Both real X11 retail-ROM frontend tests passed, including key binding, duplicate rejection, existing control conflict rejection, switching to the gamepad column, clearing/cancelling, F2 entry/return on title and Options, configuration persistence and clean shutdown. No physical joystick was used. The Xlib warning about no Xauthority details is expected for the local Xvfb fixture.
- Both native tests independently initialized four retail levels ($00, $15, $20, $22), advanced 120 VBlanks each, and matched serial/interleaved native state digests. The actual coordinator render callback selected the correct complete VDP frame for all four viewers after cycling, and all four panes could display the same subject, pixel-identical to the captured native frame. No viewer moved and all state digests remained unchanged. This exercises real rendering on independent parked native instances, not live multi-actor shared-world simulation.
- ROM not distributed. Original source, generated CPU, renderer, audio, inventory, save serialization remain unmodified.

## Reproduce

```
make -j2 all
make test-r370-multiplayer test-r371-spycam
make -j2 build/test_r371_native_spycam_gcc build/test_r371_native_spycam_clang
ZT_AUDIO_DEVICE=null ./build/test_r371_native_spycam_gcc '/path/to/Zero Tolerance.bin'
ZT_AUDIO_DEVICE=null ./build/test_r371_native_spycam_clang '/path/to/Zero Tolerance.bin'
python tests/test_r371_menu_x11.py '/path/to/Zero Tolerance.bin' build/zt_pc verification/r371/gcc
python tests/test_r371_menu_x11.py '/path/to/Zero Tolerance.bin' build/zt_pc_clang verification/r371/clang
```

## Outstanding

Match start remains intentionally disabled. Input sampling and render callbacks are tested, but are not connected to a playable multiplayer event loop. Shared same-level actors, collision, weapon damage, inventory/pickups, world transfers, autonomous bots, live enhanced Spycam rendering, secondary device ownership, score/respawn rules and actual live match launch still require implementation. No physical hardware or full single-player gameplay soak was performed.

Source comparison: 5246 of 5256 inherited files remain byte-identical. Changed inherited files: Makefile, README.md, src/gui_x11.c, src/main.c, src/native_crash_r321.c, zt_pc, zt_pc_clang, tests/test_r370_multiplayer.c, new/multiplayer/zt_multiplayer.h, new/multiplayer/zt_multiplayer.c.
