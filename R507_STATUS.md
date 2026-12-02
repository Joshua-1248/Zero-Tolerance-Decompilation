# R507 — Beyond 68000 sound startup and frontend boundary

Base: R506. Native source for both Beyond prototypes remains isolated under `beyond_zero_tolerance/source/`. The two original ROMs remain external.

## Implementation
- `bzt_sound_init.c/.h`: functional bus-level reconstruction of the cold sound entry `$7AC28` (3 MiB) / `$6466A` (June) and direct helper call tree. Uploads $188C (6284) bytes to sound RAM, zero-fills the remainder of its 8 KiB, preserves reset and bus-request/release order, and emits the 31 startup command bytes in 11 queue transactions. Includes host-bounded bus wait and cursor validation. The startup branch skips alternate channel-state reset; it does not invent initialization for those skipped fields. Original 15-iteration reset hold exposed to the host wait callback. The no-op loop's stack scratch and instruction timing are not modeled. Callers must identify the ROM before using this interface.
- Original startup data pointers (in command order): 3 MiB `$2BCFC,$2C5B8,$2C5C4,$2E8D4`; June `$603F4,$60CB0,$60CBC,$6410C`. The startup table lookup is `$7AA98+90` / `$64484+21`. The native rotation word is `$FF2A54` / `$FF29CA`.
- `bzt_startup_to_frontend`: combines R506 post-reset setup with the new sound initializer, stops at `$DAE` following `$A22`'s original branch. Does not execute the frontend itself. No new interpreter or emulator loop.
- The original campaign selector still gates Beyond gameplay. Zero Tolerance's existing frontend, gameplay and multiplayer source are unchanged. Both Linux executables relinked with modified sources and existing unchanged generated objects.

## Tests (each compiler)
- Four combined post-reset startup scenarios (two per ROM, warm and cold persistent RAM). All 8192 Z80 RAM bytes compared in each case (32768 total), 31 command bytes per case (124 total). Independent oracle reads original instruction operands and call destinations for upload span, pointer arguments, initial channel setup and table lookup.
- 24 directed bus timeout cases, one at each of the 12 request points per ROM; returned failure, released bus, restored SR, no false success boundary.
- Shared native Z80 driver run for 100000 T-states per ROM on resulting queue, with original Beyond ROM data bus. All 31 bytes consumed in each case, four PSG writes and 41 ROM reads per ROM, no fault. No physical audio or chip-timing equivalence claim; this is a controlled scheduling fixture, not simultaneous cycle-exact boot.
- R506 map tests: seven complete region RAM comparisons, 57 floor and window comparisons, 84810 packed cells, four startup cases, four timeouts, 32 VBlank prefix cases. R505 backport tests: 65536 controller comparisons, 100000 RNG comparisons, 60000 leaf comparisons, 76 VDP words, 800 Z80 time slices. Actual X11 campaign selector and retail frontend passed for both executables.

## Next targets
Full reset prefix, alternate sound initialization and general command/flush routines, full interrupt body, native frontend/menu graphics and actor initialization. See `beyond_zero_tolerance/research/R507_SOUND_FRONTEND.md` for prototype-specific dispatch and frontend addresses. No integrated Beyond gameplay or title screen yet. Whole-game regression and physical controller/audio testing not performed.
