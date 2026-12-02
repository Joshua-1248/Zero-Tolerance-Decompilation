# R391 — Native audio, independent controller input and weapon selection

Continues R390. This is a standalone experimental saved-floor preview, not a finished multiplayer release. Production R388 executables remain unchanged. All gameplay implementation changes are confined to new/multiplayer/.

## Implementation

- Committed combat sound events reach the real native $0C615A dispatcher, parked retail Z80 sound driver, YM2612/PSG synthesis and optional ALSA output. A selected local listener follows their Spycam target. No sound events are dispatched from rolled-back simulation ticks. One stereo mix, not four independent mixes. Audio failures stop audio rather than retry partially delivered external effects. No speculative sound approximation.
- Four independently opened Linux joystick streams. Axes 0/1 turn and move, button 0 fires, button 1 cycles weapons; signed axis/button tokens support existing Spycam bindings. No claim of actual controller hardware compatibility. Device failures close only the affected device. Input is sampled on focused windows.
- Weapon cycling preserves the original inventory permutation and uses the original weapon lowering/raising routine and selection sound. Host policy skips unsupported weapon/item types; only types 8, 10, 12, 14 are supported. No ammo debit on switching, held-button repeats suppressed, firing deferred during switch. Expanded banks remain unsupported for firing.
- Preview reads score/time limits and Spycam bindings from an optional existing multiplayer configuration. Roster and level remain selected by CLI and save respectively. Monotonic frame deadlines replace a fixed additional sleep; no verified frame-rate guarantee. Ammo is shown in a diagnostic label, not an original HUD.

## Tests

Both GCC and Clang strict compilation passed. Each compiler passed 12 ordered weapon-change fixtures, four independent synthetic Linux joystick streams (including release, disconnect and signed axis tokens), R389 native hitscan/PvP/NPC/bot/render regressions, and R390 respawn/lifecycle regression across all 36 slots. Initial fixture compile failure corrected; original log retained.

Both final X11/Xvfb runs completed 120 ticks with two keyboard participants independently moving and firing, both Spycam bindings switching, and three sound commands dispatched. Exact PCM hashes match across GCC and Clang for the muted-device run (96,201 stereo frames at 48 kHz each); peak sample 12,392 vs 3,105 for the idle run. Idle journal command count zero. ALSA null-device run completed with native synthesis and weapon commands, but is not a physical playback test. Private ROM/save and PCM captures not distributed. Existing saved world has no active NPCs; controlled native fixtures exercise combat, not a complete retail playthrough.

## Launch

```
make -j2 build/zt_mp_r391_gcc build/zt_mp_r391_clang
./build/zt_mp_r391_gcc '/path/to/Zero Tolerance.bin' '/path/to/zt_quicksave.dat' 2 0 dm
```

Args: ROM, save, humans (1–4), bots (0–32), dm/coop, optional tick cap. Uses the saved character and projected native five-slot inventory, with idle supported weapon selected. Existing keyboard controls and Spycam retained. Weapon cycle: P1 Q, P2 right Shift, P3 U, P4 keypad Plus. Escape quits. Optional environment variables: ZT_MP_PAD1 through ZT_MP_PAD4 (e.g. /dev/input/js0), ZT_MP_LISTENER (1-based human index, default 1), ZT_MP_MUTE (no device; synthesis continues), ZT_MP_AUDIO_WAV (optional output filename), ZT_MP_CONFIG (existing multiplayer settings file), ZT_AUDIO_DEVICE (ALSA device). WAV output may overwrite the named file. No writes to ROM/save.

```
make test-r391 ROM='/path/to/Zero Tolerance.bin'
make test-r390-lifecycle ROM='/path/to/Zero Tolerance.bin'
ZT_MP_MUTE=1 ZT_MP_AUDIO_WAV=/tmp/mp-test.wav xvfb-run -a python3 tests/test_r390_preview_x11.py ./build/zt_mp_r391_gcc '/path/to/Zero Tolerance.bin' '/path/to/zt_quicksave.dat'
```

## Unfinished

Remote-player sprites, full independent native HUD and weapon graphics, non-hitscan weapons, complete expanded inventory and pickup/actor coverage, live native level transitions and independent level/floor VDP templates, individual character selection in preview, production menu launcher. The preview still stops on unsupported gameplay callbacks. Co-op revival policy remains unimplemented. No physical controller, speaker, hardware or full campaign testing. User asked for a single sweep across all remaining systems; this release is a verified partial result, not completion.

## Source integrity

5,652 of 5,655 inherited regular files are byte-identical. Modified: Makefile and two detached multiplayer implementation files. Original gameplay source and production executables unchanged.
