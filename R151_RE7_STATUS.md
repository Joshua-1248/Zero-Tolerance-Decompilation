# Zero Tolerance (Sega Genesis) — RE #7, R151 handoff

**Classification:** Intermediate native-C Linux development build. Not a finished playable game. The original retail Genesis game ROM is not distributed or embedded.

## Source baseline

Recovered the exact RE #6 R150 source, build products, tests, and Git history (tip `ec9a443`). R150 already advances the ROM-derived introduction to character selection and a provisional original-level movement viewport. It does not show the authentic power-on title and Options dispatch path or an authentic textured first-person game. R150 original campaign setup stops before the unimplemented actor callback at cartridge address `$00128E`.

## New in R151

- Integrated **host-only Linux joystick** input into the normal native front-end and the original character-selection development view. The inputs are OR-ed with existing keyboard inputs immediately before the recovered Genesis three-button input interface. At the provisional world stage, only the directional bits reach the recovered movement slice: **no combat, shooting or other Genesis A/B/C actions are fabricated**.
- Adapted the existing AVP Jaguar PC `pc_joybinding.h` **binding token convention**, not an independent replacement: `-1` unbound, buttons `>=0`, signed analog axes `-2/-3` (axis 0 negative/positive), `-4/-5` (axis 1 negative/positive), etc. Digital axes cross a ±19,660 threshold (60% of signed travel). This is a subset of the AVP input system, **not the complete AVP input/joystick framework**.
- Added F12 **PC-host settings overlay** without modifying cartridge graphics, menu options, original Genesis RAM, or VDP state. Gamepad enable/disable, eight Genesis bindings (Up, Down, Left, Right, B, C, A, Start), controller device cycling, device rescan and closing. Keyboard arrows navigate, Enter selects/captures, Delete unbinds, Escape cancels/exits and F12 toggles the overlay. The gamepad can also navigate via current mapped directional/Start bindings. While open, the original selection/gameplay step pauses.
- Save/reload mappings from `zt_controls.cfg` in process current working directory. Bound invalid tokens are rejected on config load. No cartridge ROM or ROM-derived artwork is written to configuration.
- Handles joystick hot-unplug gracefully, retries connection, buffers short presses across a host tick, bounds analog token decoding for extreme values and avoids F12 auto-repeat toggling.
- Fixed an old optional synthetic GUI-smoke link target by garbage-collecting unreachable original-frontend functions during the standalone test executable link; **game executable link settings unchanged**.

## Verification performed in RE #7 (without retail ROM)

- GCC and Clang `make all`: **PASS** with `-Wall -Wextra -Werror -pedantic`.
- GCC and Clang `make test-r151-host-gamepad`: **PASS**. Covers exact token semantics, thresholds, axis/button capture edges, short tap buffering, config save/reload with invalid tokens, Linux joystick event stream and disconnect.
- `make test-native-raster`: **PASS** ROM-free regression targets (including existing original-routine C unit tests).
- GCC and Clang `-fsanitize=address,undefined` R151 standalone tests: **PASS**.
- GCC and Clang synthetic X11 GUI smoke test using Xvfb: **PASS**, including generated key events and window close. This tests the **separate development GUI**, not the cartridge's live F12 overlay.
- Original R91 code under `original_c/`: **59 tracked files unchanged**. The 49 entries in `UNCHANGED_R91_SOURCE_SHA256.txt` all rechecked successfully.
- **NOT rerun:** ROM-dependent full-suite tests, original Motorola 68000 differential cases, and true normal-launch F12/gamepad UI functional tests (the verified retail ROM is unavailable in this RE #7 runtime; R150's results are recorded in `R150_BOOTSTRAP_STATUS.md`). No human gamepad was connected for hardware testing.

## How to run

Copy your own original, verified 2,097,152-byte retail *Zero Tolerance* ROM alongside the Linux binary; the program auto-detects any filename with SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

Run `./zt_pc` (GCC) or `./zt_pc_clang` (Clang). Keyboard Start/confirm and direction controls remain. Press F12 for host controller settings. Original game default entry is not changed to a newly invented PC main menu.

Build: `make -j2 all`. ROM-free tests: `make -j2 test-native-raster test-r151-host-gamepad`.
Full ROM-dependent tests: `make test ROM=/private/path/to/Zero_Tolerance.bin`.

## Critical remaining work (native-C only)

1. Trace and translate authentic Genesis power-on title, New Game/Options dispatcher and saved-password branch, rather than substituting a lookalike PC main menu.
2. Reconstruct original game actor initialization at `$00128E`, enemy placement/AI/scheduler, weapons and combat, damages, HUD, and Genesis FM/PSG/DAC audio.
3. Integrate the exact recovered R59 first-person raster path/VDP display rather than the provisional collision-grid renderer; allow higher *internal* resolution as an opt-in enhancement after gameplay parity.
4. Complete the AVP-style F12 PC enhancement categories and full keyboard/joystick mapping once native game inputs exist, without affecting original Genesis logic.
5. Rerun original-ROM and actual hardware-controller end-to-end tests before labeling the native port playable.

No Genesis emulator, original cartridge data, Unicorn runtime, AVP game code, or external ROM assets are included in the release.
