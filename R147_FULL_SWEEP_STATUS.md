# Zero Tolerance (Sega Genesis) — RE #6 R147 full sweep

**Status: SOURCE/BINARIES VERIFIED, NOT PLAYABLE.** No retail ROM in the release. The verified cartridge image belongs only to private reference testing. GCC and Clang are independent Linux native-C builds; no emulator or static recompiler is linked as the game runtime.

## Authentic original-source menu progress

- At `0x0C615A`, route sound ID through the original R91 class/channel dispatcher `zt_audio_dispatch_r38`; preserve the original sound/channel RAM logic and defer the hardware helper actions. **No YM2612/PSG music or sound synthesis is implemented.** The source audit verified every byte of the imported original sound dispatcher against R91.
- At `0x0C68F0`, use original menu plane/text selection updates, ROM-backed graphics tables and the cartridge's 32-frame selection animation. Update the 14 original sprite-table entries for Up/Down, including the original `0x0C6A50` final plane cleanup.
- Reuse R146's authentic controller sampling at `0x000804` in a **persistent** native `0x0C63F4–0x0C651E` character-selection loop. Up changes the selection, holding Up does not repeat, release re-arms, Down returns. Sound dispatch is recorded as pending Z80 hardware actions.
- On a gated, valid Start/confirm action, stop at the next genuinely unimplemented **original** callback `0x01F866` (fade-out/menu transition). Never skip it or claim entry to gameplay. Other choices can be disabled according to the cartridge's actual player-state flags.
- Optional native X11 `--interactive-character-select` **development viewer** draws the real cartridge-derived 320×224 Genesis VDP planes/sprites at 2×. It drives the recovered character-selection loop with keyboard events and displays intermediate frames during 32-frame original transitions. Arrows/W/S navigate; Enter/Z/X/C confirm; Esc exits. Normal executable startup deliberately does not substitute this screen for the authentic power-on title.

## Tests actually run in RE #6 R147

- GCC and Clang native Linux build: **PASS**.
- Full ROM-backed native `make test` (48 levels, R126 movement, R127 events, R128 gear and audio queue, R130–R145 renderer/menu, R146 controller, R147 multi-frame selection): **PASS**.
- New original Motorola 68000 / Unicorn development-only differentials: `0x0C68F0` **20** checks across GCC+Clang; `0x0C6A50` **16** checks. All check original VDP writes and RAM state: **36/36 PASS**.
- Retained original-code differential comparisons R141–R145: **PASS** (menu selection, HUD, numeric overlay, palette, VDP setup, menu builder and followups, mode/palette transfer).
- AddressSanitizer/UndefinedBehaviorSanitizer native menu audio+animation tests with both compilers: **PASS**.
- X11 virtual-display smoke: both compiled executables opened a ROM-derived development window, processed keyboard **Esc**, and exited normally. Automated reproduction: `make test-r147-x11 ROM=/path/to/ROM` when Xvfb/xwininfo/libXtst are installed. This confirms window/input lifecycle, not complete hands-on gameplay.
- Every one of the **59** imported original R91 `.c`/`.h` files is **byte-for-byte unchanged**.
- Exact retail ROM SHA-256 used for tests: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. Source distribution excludes the cartridge bytes and developer-only Unicorn library.

## Launch and limitations

```
./zt_pc                           # original boot attempt; still NOT a runnable title
./zt_pc --interactive-character-select  # ROM-derived dev screen, NOT the power-on title
./zt_pc --play                    # original movement/map/raster diagnostic, NOT gameplay
```

All launch modes automatically search for the verified original ROM beside the executable; `--rom PATH` remains supported.

**Still missing:** authentic power-on title with New Game/Options; original fade-out at `0x01F866` and subsequent character-select→campaign transitions; playable first-person compositor/HUD; gameplay frame scheduling; weapon firing/damage; actor population/AI; actual Z80/FM/PSG sound. The 128×80 original intermediate raster already has a native test path but is not wired as a playable scene. Optional high-resolution internal rendering is a future native backend, not implemented by R147.

## Priorities after R147

1. Finish original `0x01F866` fade-out and next valid character-select transition (using direct original-code differential tests).
2. Reconnect the separate original power-on title and New Game/Options flow before making normal launch interactive.
3. Bridge original gameplay frame scheduler and native 3D scene compositor so an actual campaign is playable. Retain original ROM fidelity and keep high-resolution internals optional.
