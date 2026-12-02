# RE #19 R557 — BZT shared presentation, host settings and sound correction

Base: R556 complete release. Production GCC and Clang executables are included; ROMs are not included. July campaign support only; June startup audio tested, campaign not integrated.

## Implemented
- Shared `ZTR156HostClock` schedules BZT host VBlank and presentation independently. Stabilize Frame Rate uses a four-VBlank minimum gameplay-start interval (nominal 15 Hz); unstabilized BZT uses three (nominal maximum 20 Hz). These are provisional host pacing policies, not original cycle-exact timing; pending DMA/renderer waits and host performance can reduce actual throughput. PC Presentation Rate uses the shared rate table and configuration. The original native tick is not scaled by display refresh.
- Smooth Presentation draws interpolated camera poses in a detached copy of RAM and VDP, using the recovered BZT renderer. Unsupported scratch rendering falls back to the authoritative raster. This does not interpolate all actors, automap, or HUD, and is not true window-resolution 3D.
- Shared F12 menus expose presentation rate, Smooth Presentation, Stabilize Frame Rate, Infinite Ammo, Infinite Item Usage for the currently supported periodic equipment, and Return to Main Menu. Restart reopens the same exact ROM, retains shared host settings and restores audio volume/mute and original July music/voice settings.
- Preferences and save-binding UI persist through shared files. Actual player pain callback and quicksave/quickload backend remain pending. The preference/binding tests are configuration tests, not proof of the effects.
- Sound initialization corrects an ADDI.W opcode mistranslation: July table offset 2*91+92=274 (not 90), June 2*22+23=67 (not 21). Both load the original byte 18 for channel 15. The startup test oracle was corrected to explicitly check opcode $0640. Original sound ID for BULIGUN is $1D at $14630. Driver DMA acknowledgement is retried using real native Z80 execution, not an artificial busy-flag reset. Audio regressions pass, but no captured original-reference waveform or physical listening comparison has been performed; incorrect gameplay sound reports require user retest.

## Verification (per compiler)
- 12 rapid shots on three characters; original ammo consumption, overlapping impact actors and expiry.
- Four additional rapid shots with infinite ammo, then one with normal debit; 12 idle VBlanks advance audio but not gameplay ticks.
- Detached pose test: 7,273 changed pixels; entire live state byte-identical.
- Restart returns to original main menu and retains audio settings.
- 10,500 movement stress ticks; ten actual pickups; 975 modern control ticks; 2,048 HUD animation fixtures plus periodic depletion and sprite queue tests.
- Live X11 turning and movement: GCC 506 ticks, Clang 513 ticks; each 90/90 nonblack sampled frames. Live F12 test toggles presentation rate, smooth presentation, stabilization, ammo, preference persistence and returns to original main menu.
- Both exact prototypes: two post-reset boot paths per ROM, full 8192-byte sound RAM comparison and 31-byte startup queue; 12 bus-timeout cases per ROM. Native startup queue drains correctly. July audio regression tests menu music, disabling/re-enabling, sound test and initial campaign PCM generation.
- 59/59 protected original_c C/header files unchanged. Nine existing production source/header files modified; none missing. Existing R556 common engine objects retained and changed production objects recompiled and relinked.

## Still missing
Window-resolution 3D, HD replacements, visual cleanup enhancements (striping, checkerboarding, gradients), smooth automap, extended inventory, equipment toggle shortcuts, remaining cheats (health, invincibility, noclip, kill-all, give weapon/item), effective pain-sound preference, actual save/load, general combat/enemy AI, special-wall spawning, June campaign, live BZT multiplayer. Some configuration menus may be shared while functionality is still unavailable. R557 does not implement special-wall queue mutation; the earlier investigation remains research only. Retail gameplay and multiplayer were not replayed for this build; physical audio/controller/display were not tested. Pacing is bounded but no exact original timing or measured physical refresh-rate claim is made.

See `verification/r557/` for compiler/test logs, source integrity, executable hashes, and tests. `tests/test_r557_host_runtime.c` exercises the new runtime paths. To run the historical source build use the existing Makefile/build commands; `verification/r557/build.py` is the session's incremental build helper and references the prior local cache (not required for the bundled executables).
