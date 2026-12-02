# Zero Tolerance (Genesis) — RE #6 R148 native front-end continuation

**Actual status: a native ROM-derived two-page introductory briefing and a recovered character-selection continuation. The authentic complete New Game / Options front end and playable first-person game do not yet exist.**

## Completed native code

- `$CAA4E` authentic power-on intro prelude and original ROM graphics transfers, with real X11 display.
- `$CB1E4–$CB362` original briefing text: ROM-resident two-row font, tile-map writes, 4-VBlank pacing, Start rising edge and terminal-line detection.
- `$CAB78–$CABF6` second introductory scene: original `$1F866` palette fade-out, `$1F66C` 962-tile ROM graphics upload from `$D5DFA`, `$1F748` 28×40 map transfer from `$DD63A`, `$1F84E` palette sources at `$DDEFA` and `$CD47A`, original `$1F85E` fade-in, and second text source `$CB824`.
- Original CRAM changes are now displayed *while* fading at approximately 60 Hz in the already-created X11 window. The first scene is no longer prepared invisibly before showing a fully-lit frame.
- `$C63F4–$C651E` character-selector confirmation can now call previously recovered `$01F866` fade-out instead of falsely returning an unresolved callback. The first person / level scheduler is still missing.
- ROM discovery remains SHA-256 checked: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

## Tests completed

- Clean GCC and Clang Linux builds: PASS.
- Full `make test` with private exact-retail-reference cartridge: PASS, including retained native level/movement/raster/frontend tests.
- Second briefing ROM-backed tile-map, tile-data, palette, fade and text tests: PASS on both compilers. These tests are *not* a new original-68000 instruction-level differential.
- Character-selector successful Start and complete CRAM clearing: PASS on both compilers.
- AddressSanitizer + UndefinedBehaviorSanitizer for second scene and confirmation tests: PASS on both compilers.
- Xvfb normal-launch test **with no game command-line arguments**: GCC/Clang both open original intro, accept Start, change to the recovered original character selection and close with Esc. A temporary ROM symlink is removed after each test.
- All 59 `original_c` .c/.h files remain byte-for-byte identical to the R147 release. No imported original module was altered.

## Limitations and next dependency

The title-to-New Game/Options menu is not complete. The current normal-launch bridge moves from the original briefing to the recovered character selector, but its full original boot-return/state scheduler is not yet reconstructed. There is still no working campaign gameplay or Z80 FM/PSG synthesis. Do not call the existing `--play` diagnostic a game. A normal character confirmation completes the fade and exits the frontend window because there is no campaign scheduler yet.

The next recovery should focus on the *original* post-intro startup dispatcher (`$000D98` / `$000E0A`), title/Options states and the real `$00102C` campaign transition. The original 68000 code and retail cartridge remain authoritative, never a lookalike PC menu. Once the genuine frontend and gameplay run, the first optional enhancement is increased **internal** 3D rendering resolution with a separate native backend, not window scaling.

## Private reference boundary

The verified retail cartridge was used only for local tests. This source ZIP intentionally excludes it, any original ROM reconstructed from assembly, and developer-only Unicorn binaries. Neither `zt_pc` nor `zt_pc_clang` links Unicorn or an emulator.

Normal launch:
```
./zt_pc        # ROM must be placed alongside the executable; original frontend still incomplete
./zt_pc_clang  # same behavior with Clang
```
`--rom /path/to/original/Zero Tolerance.bin` remains supported. Other options are explicitly separate development modes.
