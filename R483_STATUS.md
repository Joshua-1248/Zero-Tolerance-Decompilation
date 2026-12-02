# RE #17 R483 — multiplayer analog yaw release

Parent: released R482. Original ROM SHA-256 verified (see verification/r483/protected-check.txt); ROM excluded. 64 protected original/generated files compared byte-for-byte to R482, unchanged. Host-only changes in src/gui_x11.c, src/main.c and new/multiplayer/zt_mp_turn_input.h. The X11 title revision was also corrected from the stale R480 label.

## Root cause and fix

r403_sample_command formerly asserted DIRECT_YAW on analog input and on the first neutral sample after analog input, then cleared match_analog. zt_mp_mode_vblank replaces pending level inputs on every host VBlank and commits only every fourth VBlank. Consequently a centered-stick sample could be overwritten by another neutral sample without DIRECT_YAW, causing native $0E7E current yaw to decay instead of clearing. With R482's exact input classification in the reference regression, two humans retained +/-8 yaw from +/-16, and both headings advanced 8 units after release.

R483 retains each human's analog ownership across neutral samples until digital turn input explicitly takes over or the control scheme switches to Original. On gated match resume, a previously analog-controlled modern player receives neutral direct yaw while held inputs are suppressed. Digital commands, original native script-phase gate, native timing, direction lookup, collision and presentation interpolation are unchanged. This is a host input fix; no native acceleration formula was modified. Previously committed view motion can still complete its normal Smooth Presentation interpolation up to the next gameplay tick; no additional rotational momentum is integrated once neutral input is consumed. No changes to bot AI or renderer.

## Verification

Both GCC and Clang: 16 two-human cases (all four release phases, both directions, co-op and deathmatch), 8 one-human/one-bot cases (all release phases, both modes). Real modern input sampler using synthetic controller axis values, live in-process multiplayer VBlank scheduler and retail-native motion. Assert zero current yaw and unchanged heading after release, no drift through subsequent ticks, neutral/deadzone values, stable interpolated angle after settling, independent ownership, native digital acceleration and release. Old sampling rule fails on both compilers (exit 2); new tests pass (exit 0). No physical joystick/X11 live gameplay test, no exhaustive scripted/airborne test, and no new full rendering performance sweep. Previous R481/R482 rendering code retained unchanged.

Both production binaries relinked from freshly recompiled frontend and main objects with unchanged cached R482/R481 objects; not a clean full rebuild. Both identify as R483. Build script and logs in verification/r483. Source release retains existing Makefile and full previous source, not cached build objects. Use make all first to regenerate generated object prerequisites when building from source.
