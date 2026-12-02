# Zero Tolerance — RE #8 R178: CPU-time Mode-5 sprite status events

## Provenance and scope

Direct parent: **R177 `1ee6f35`**. This change extends the R177 original-68000-time raster scheduler to sprite collision and overflow status. It does **not** edit the original recovered game routines, generated 68000/Z80 routines, original R91 sources, 3D renderer, PC presentation controls, cheats, gameplay rules, or audio.

## Verified correction to the native VDP host model

R174 implemented the Mode-5 sprite collision (`SCo`, VDP status bit 5) and sprite overflow (`SOVR`, bit 6) parser. Before R178, that parser only advanced when the game read VDP status or during the VBlank handoff. Changes to VRAM/SAT between the real scanline and a later status read could retroactively erase or manufacture events. Extra presentation frames were deliberately separate, but the CPU-time hardware events were missing.

- **CPU scanline events:** The existing R177 reconstructed 68000 STEP raster callback now finishes sprite lines *before* the active beam line, invoking the already-implemented original VDP sprite parser and sticky flags. CPU code need not touch a VDP port for events to occur.
- **State-before-write:** The playable 68000 VDP I/O path finishes earlier sprite lines before applying new VRAM data or VDP control commands. Later data writes do not erase earlier sprite status.
- **Blanked display:** While display is disabled, the playable CPU raster adapter consumes elapsed scanlines without producing sprite events. Enabling display later does not run old disabled scanlines retroactively.
- **Status / refresh unchanged:** Mode-5 status reads still clear only the sprite collision/overflow latches, not VINT occurrence. Extra Smooth Presentation / native Window-Resolution 3D renders do not advance hardware status.
- **No invented game behavior:** No horizontal level-4 CPU exception handler is inserted. Original level-6 startup and gameplay callbacks remain intact.

## Tests performed

- `make -j2 test-r178-sprite` **PASS, GCC and Clang**. Exercises actual reconstructed 68000 host adapter with no preceding VDP reads, original VDP port updates after the event, sticky flag read-to-clear, disabled-to-enabled display progression, more than 16 sprites on an H32 line without collision, and host-render independence.
- Full `make -j4 all` **PASS GCC and Clang**. Both bundled Linux executables freshly rebuilt from R178 source.
- Inherited ROM-independent regression suite **PASS** for R165 cheats, R166 Smooth Presentation, R167–R174 VDP/port/DMA/status, R175 H-INT, R176 native-resolution walls, R177 CPU-time raster, and native original-menu startup (see accompanying source tests).
- **Clang and GCC ASan/UBSan PASS** on R178 playable-adapter integration test. Original generated 68000 objects were compiled normally, so this is *not* a full instrumented run of those generated objects.
- The release contains **no retail cartridge ROM**.

## Limitations

- Events are resolved on approximate scanline boundaries, not individual VDP pixel slots. Sprite prefetch/cache, within-scanline register/VRAM changes and exact bus occupancy are not yet emulated.
- Original level-4 CPU interrupt dispatch remains unverified and disabled (see R175/R177). FIFO, DMA stalls and analog/video timing are still approximations.
- No retail-ROM/hardware differential gameplay test was possible without a private retail ROM. This release should not be described as complete 1:1 Genesis parity.

## Independent hardware references

- Genesis Plus GX VDP system/line progression: https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/system.c
- Genesis Plus GX Mode-5 sprite parsing: https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_render.c
- Sega Genesis Reference Sheets (VDP status register bits): https://segaretro.org/images/c/cf/SegaGenesisReferenceSheets_1992-11-05.pdf

## Build and test

```sh
make -j4 all
make -j2 test-r178-sprite test-r177-raster test-r176-window test-r175-hint test-r174-sprite test-r166-smooth test-r165-cheats
# Optional with your own retail ROM (not included):
make test ROM=/private/path/to/ZeroTolerance.bin
```
