# RE #19 R546 — July prototype player weapon and HUD sweep

R545 → R546. Native Linux, shared engine. Only the July prototype's supported empty-actor gameplay paths are extended; this is not complete combat or a completed BZT port.

## Changes
- Original B-button rising edge; early presses during weapon raise ignored, held B does not repeatedly activate. Normal unarmed direction 3 and direction 2 sprite/animation path reconstructed; the live regression exercises direction 3 only. Phase-four hit query is admitted only on an empty actor list and a passable map point. Actual hits and other punch directions remain guarded.
- Equipment kind 12 activation, four-phase sprite/recoil callback, original sound request, selected inventory ammunition debit, HUD digit refresh, low-ammo message queue and display/expiry, depletion and return to fists. This does not implement projectile/actor combat.
- Original July unsigned debit comparison corrected: a balance of $0100 becomes zero; removal occurs on subsequent underflow. Original $0E3A statistic increments preserved for kind 12.
- Shared existing retail native digit and message routines via constrained ROM/VRAM layout adapters. Retail $1DF54 vs July $20944: 186 compared bytes, only two operand words differ (one relocated longword table pointer). No copied second digit or message renderer. The message adapter currently admits only the original low-ammo text and bounded supported state.
- Shared input, renderer, collision, audio and menu paths retained; BZT-specific production changes confined to src/bzt (plus main version and Makefile metadata).

## Tests
Both GCC and Clang compiled and linked; the fresh production binaries report R546. Each passed 202 new live gameplay ticks (67 unarmed, 135 kind 12), including 3 unarmed animations, 6 ammo debits, expected VRAM digits, warning display/expiry, underflow removal and switch to fists. Also passed 1435 prior control ticks, 320 recurring ticks with 3261232 DMA source-byte comparisons, 55 first-frame input cases, 2048 HUD animation cases, 38 prior guard cases, five cold starts, periodic item debit/equality/underflow checks, shared key/ROM guard tests, native audio and host audio option tests. Tests are native ROM-backed assertions, not full emulator differential execution.

See verification/r546/build-{gcc,clang}.log, source-integrity.txt, layout.log, rom-audit.log and production-sha256.txt. All 59 protected original-C files and 341 of 345 inherited production files are unchanged. No original ROM redistributed. Existing licensing/credits retained.

## Limitations
Full-screen automap mode, remaining equipment types (notably kind 8 starting equipment for three characters), other punch directions and hit callbacks, active actors/projectiles, damage and health/armor HUD, special renderer paths including the previously observed $8B50, map recentering, June gameplay and BZT multiplayer remain outstanding. No new X11, physical controller/audio-device or retail live match tests performed this revision. ROM identification and shared keyboard/retail match admission were tested. Earlier prototype and retail tests remain historical results only.
