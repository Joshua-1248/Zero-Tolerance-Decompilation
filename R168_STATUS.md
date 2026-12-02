# Zero Tolerance — RE #8 R168: Genesis Mode-5 Shadow/Highlight Fidelity

## Parentage / preservation

The direct parent is **R167 `38db28f`**, itself a descendant of R166 `c7296be`
and R165 `4632568`. Original recovered 68000 and Z80 game code, original R91 C
sources, original gameplay rules, cheats, controls, audio and R166 smooth
presentation are unchanged. This revision changes only the host-side VDP
compositor, its regression tests, the Makefile test target and documentation.

## Implemented

Genesis Mode-5 **S/TEN** (`VDP reg 12, bit 3`) shadow/highlight processing:

- Independent 4-bit output intensity levels from original 3-bit CRAM channel:
  shadow = `xxx`, normal = `xxx0`, highlight = `xxx + 7` (range 0..14).
  The host RGB output scales these 15 linear levels to 0..255; exact analog
  Genesis DAC / CRT brightness is **not** claimed.
- Low-priority plane A/B pixels and backdrop display shadowed; high-priority
  tile attributes restore normal intensity **even when their pixel is transparent**.
  Window priority behaves as scrolling plane A priority.
- Normal low-priority sprite pixels follow shadow state; high-priority sprite
  pixels display at normal brightness. Sprite colors `0E/1E/2E` retain their
  documented special normal-intensity exception.
- Sprite palette-3 color `3E` is a highlight operator: shadow -> normal,
  normal -> highlight, showing the underlying non-sprite color.
  Sprite palette-3 color `3F` is a shadow operator: underlying color -> shadow.
  Operators respect sprite-versus-plane compositing priority.
- Sprite scanline resolution is shared between S/TEN and ordinary video paths,
  preserving existing SAT link ordering, masking and scanline pixel limits.
- **S/TEN disabled** takes exactly the pre-R168 display path. Existing R167
  golden output tests from unchanged R166 continue to pass.

Research and compatibility references:
- *Sega Genesis Technical Overview*, Section 11 Priority and Section 12 Color Palette.
- Charles MacDonald, *Sega Genesis VDP documentation*, Section 16.
- Kabuto of TiTAN, *Sega Mega Drive / Genesis Hardware Notes*, S/H section.
- Genesis Plus GX `vdp_render.c` 15-level intensity mapping and per-pixel sprite operators.

## Tests

- `make test-r168-shadow` — ROM-independent assertions for CRAM shadow/normal/
  highlight, transparent-tile priority, B-over-A priority, sprite priority,
  special `0E`, `3E`, `3F`, disabled-mode appearance, Window priority (GCC/Clang).
- `make test-r167-vdp` — R167 Window/column scroll and eight R166 unchanged
  image comparisons, GCC/Clang.
- Inherited ROM-independent tests `test-r145 test-r166-smooth test-r165-cheats
  test-r159-host test-r160-direct test-r160-enhancements test-r161-frame
  test-r164-chips` — GCC/Clang and audio sanitizers, all passed.
- `make -j2 all` — final native GCC and Clang executable build; see release
  build log / checksum manifest.

## Explicit limitations

**This is not complete 1:1 ROM or Genesis analog/cycle parity.** The retail
cartridge ROM is not included, and a ROM-backed in-game differential (including
raster timing, shadow intensity against calibrated hardware, screen captures,
AI/physics) has not been run. Mid-scanline state changes, VDP DMA/FIFO timing,
full 68000/Z80 exact cycles, and previously documented analog audio fidelity
remain separate work. The crouch+damage crash is not declared fixed.

## Build / regression commands

```sh
make -j2 all
make test-r168-shadow test-r167-vdp test-r145 test-r166-smooth \
     test-r165-cheats test-r159-host test-r160-direct \
     test-r160-enhancements test-r161-frame test-r164-chips
# A private, verified 2 MiB retail ROM is necessary for game-level testing:
make test ROM=/path/to/private/retail_zero_tolerance.rom
```

Both Linux ELF executables (`zt_pc`, `zt_pc_clang`) and the entire source / Git
history are distributed in the release ZIP, without copyrighted retail ROM.
