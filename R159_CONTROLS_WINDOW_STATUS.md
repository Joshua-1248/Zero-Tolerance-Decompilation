# Zero Tolerance (Sega Genesis) — R159 controls + X11 resize

**Base:** R158 (`e527c62535e5f09546adb49bfd3f73f8db84188f`).
**Branch:** `zt-r159-controls-window`.  **Scope:** host input and presentation only.
**Original ROM:** reference SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`; cartridge is NOT distributed.

## Implemented

- Original Sega Genesis Controls (default): preserve current R158 original pad/key mapping and 68000 player code.
- Modern: separately bind **Move forward/back, Strafe left/right, Turn left/right, Jump, Crouch, Fire, Next Item/Weapon, Automap/Pause**. Both keyboard and Linux joystick bindings are editable on F12 > Configure Modern Controls. Tab chooses keyboard or gamepad, Enter captures, Delete unbinds.
- Left joystick X => strafe, left Y => forward/back, right joystick X => turn/aim horizontally; axis indices and digital threshold/deadzone (10–60%) adjustable. Uses AVP's button/axis token encoding, reusing R151 joystick support.
- Modern keyboard defaults: W/S forward/back, A/D strafe, Left/Right arrows turn, Space jump, Left Ctrl crouch, F fire, E cycle weapon/item, Tab map/pause. Default gamepad buttons 0 jump, 1 crouch, 2 fire, 3 cycle, 7 map. Joystick axes default 0/1/3.
- Modern independent host actions become the original pad bits at the VBlank boundary: A+Up for jump, A+Down crouch, A+Left/Right strafe, B fire, C cycle, Start automap. This does NOT rewrite the native 68000 movement or input routines.
- Separate `zt_modern_controls.cfg` persists control scheme, keyboard and joystick mappings, axis assignments and deadzone. Existing `zt_controls.cfg` and `zt_video.cfg` remain compatible.
- Resize/maximize: all 320×224 Genesis frames and the entire F12 overlay are scaled with nearest-neighbor, uniformly fitted/centered to the available X11 client size, with black letterbox bars. No more white unused area or 640×448 image pinned to the upper-left corner. Both normal launch and character-select development view handle ConfigureNotify.

## Important original-hardware limitation

The cartridge multiplexes jump, crouch and strafe through **A + direction**. The host lets you bind each action independently, but when move-forward and strafe are held together, *strafe has priority* instead of accidentally causing the A+Up jump. True simultaneous independent strafing, forward movement and turning would require a separate native movement enhancement outside the original pad protocol. Right-stick horizontal turning is supported; **vertical free-look and analog variable-speed turning are not yet implemented** (the original game had no standard vertical-look control). Analog axes currently use a configurable digital threshold, not an AVP-style variable turn-speed algorithm.

## Verification performed

- `make -j1 all`: PASS GCC and Clang original-game executables, both runnable Linux ELF binaries.
- `make test-r159-host`: PASS on GCC and Clang (input adapter, configuration persistence, joystick axis thresholds, letterbox dimensions).
- `make test-r158-runtime`: PASS, 44/44 original 68000 runtime semantics per compiler.
- `tests/test_r159_window_controls_x11.py`: PASS on GCC and Clang with the SHA-verified private retail ROM. Original intro, 1280×720 window resize, centered image and black bars checked via XGetImage, scaled F12 menu checked, Modern scheme saved, original character selection/gameplay launched, W/A/F/Space actions exercised and exit clean.
- `tests/test_r156_timing_x11.py`: PASS on GCC and Clang, after adapting menu navigation to the two new rows. The existing F12 Smooth Presentation, rate selection and normal-launch flow still work.
- ROM-free address/undefined-behavior sanitizer runs for the Modern control adapter: PASS with GCC and Clang.
- Source integrity: original R91 `original_c/` and R158 game/raster/presentation files unchanged. `git diff --check` clean.

Not rerun: complete inherited 93-case ROM-backed test suite, physical Linux joystick tests, full executable sanitizer builds and original 68000/Genesis Plus GX differential captures. Those are not claimed as passed.

## Running

Place your own verified retail ROM beside `zt_pc` or `zt_pc_clang` and launch normally, or specify `--rom /path/to/original.bin`. F12 opens Host Controls and Video. Set **Control Scheme = Modern**, enter **Configure Modern controls...** to bind inputs. All control settings save in the game's working directory.

## Parallel audio/frontend development

R159 native audio and original menu work in the separate `zt_re7_r159` worktree was deliberately *not included*. Apply `R158_e527c62_TO_R159_CONTROLS_WINDOW.patch` to that worktree and reconcile Makefile source additions. This package is not a claim of completed audio/title functionality.
