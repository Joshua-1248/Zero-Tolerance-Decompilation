# R368 — Equipment toggle bindings

Baseline: R367. Four new host-only actions under F12 > Configure Modern controls:

- Toggle Flashlight — L
- Toggle Night Vision — N
- Toggle Bio-Scanner — B
- Toggle Selected Item — T

All four support keyboard, gamepad button and gamepad directional-axis binding. Gamepad defaults unbound. Existing action indices 0–17 unchanged. Older configurations retain existing keys; a conflicting new default is left unbound. The bindings menu scrolls to keep all 25 rows accessible. Original Genesis Controls do not dispatch these actions. Keys use edge detection; buttons use held-state and tap detection. Binding conflicts with existing modern actions are rejected. If a gamepad axis is assigned to movement or turn, it cannot also serve as an equipment action.

The direct actions submit existing R367 equipment requests to the parked game worker; selected-item requests are resolved on the gameplay thread at the original $1442 main-loop head using $FF104A and the current physical inventory projection. Only owned flashlight, night vision and Bio-Scanner can be toggled; weapons, fists and other consumables are ignored/refused. The current selection is not changed. The existing R367 worker request has one outstanding slot: a request issued while another is pending can be refused. No new guest-side or saved state, no modifications to recovered original C, generated CPU, audio, renderer, inventory bank, or save serializer.

## Verification
- GCC and Clang production builds completed; `--version` reports R368.
- Both compilers passed the binding fixture: 22 actions, legacy-config migration (including conflicts), configuration persistence, no Genesis input bits from equipment-only input, simulated held button/axis and short-tap edges.
- Both compilers passed the retail-ROM worker fixture: flashlight/night vision/Bio-Scanner toggled off/on via selected-item and dedicated requests, both inventory modes, charge unchanged with Infinite Item Usage enabled, weapon selection refusal with inventory unchanged. Selection uses original C-button cycling. Both logs identical. Original ROM hash 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb.
- GCC live X11 test and standalone Clang rerun passed using a copy of the recovered save: Give All Weapons, Infinite Item Usage, equipment grants, all three direct keys, no auto-repeat, selected-item key, F12 scrolling and rebind, conflict rejection, old key inactive, clean exit, save bytes unchanged. Xvfb at 1280x896 with requested 240 Hz presentation. Clang first concurrent run missed one B-key activation; cause not established, standalone rerun passed. First worker test build also failed due to nested fixture main macro; fixture corrected, both subsequent builds/tests passed. See verification/r368 logs.

## Limits
Physical controller/display testing has not been performed. No new long-duration idle soak, exhaustive combat or charge-consumption regression beyond the above; R367 passive charge behavior is inherited. One pending request at a time; rapid overlapping presses may be ignored. No proprietary ROM or recovered save included.

## Reproduction
```
make build/zt_pc build/zt_pc_clang
make build/test_r368_equipment_gcc build/test_r368_equipment_clang
ZT_AUDIO_DEVICE=null build/test_r368_equipment_gcc '/path/to/Zero Tolerance.bin'
ZT_AUDIO_DEVICE=null build/test_r368_equipment_clang '/path/to/Zero Tolerance.bin'
# ROM-free binding fixture (repeat with clang)
gcc -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests/test_r368_bindings.c src/native_controls_r159.c src/native_host_gamepad_r151.c -o build/test_r368_bindings_gcc
build/test_r368_bindings_gcc
# Live test requires original user save used in R367 and Xvfb/X11/Xtst/xwininfo
python3 tests/test_r368_equipment_x11.py ROM build/zt_pc SAVE matched
```
