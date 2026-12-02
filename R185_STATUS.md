# Zero Tolerance — RE #8, R185: Mode-5 sprite-pixel budget fidelity

## Ancestry, intent, and preservation

- Direct parent: **R184 `f357598`** (Interlace Mode 2).
- Correction to the **original Mega Drive VDP Mode-5 sprite renderer**, not a new enhancement.
- The original recovered 68000 gameplay source, generated 68000/Z80 translations, ROM research tools, and existing game systems are unchanged.
- Smooth Presentation, F12 host options, original audio, cheats, and experimental Window-Resolution 3D remain intact.

## R184 discrepancy

The native VDP sprite scanline routine skipped X=0 sprite entries without counting their widths against the hardware limit. However, the real Genesis sprite rendering budget counts full sprite widths before evaluating whether a sprite is drawn. In particular, X=0 is not the same as a zero-width sprite: its pixels remain invisible but it consumes pixel-fetch budget. The downstream linked sprites could wrongly show after the 256-pixel (H32) or 320-pixel (H40) limit.

Reference: Genesis Plus GX `core/vdp_render.c`, `render_obj_m5()` and `render_obj_m5_im2()`, specifically its `pixelcount += width` preceding the visibility/mask check.

## R185 change

- In `src/native_menu_vdp.c`, account for the full width of X=0 sprite entries even when they produce no visible pixels.
- Stop scanning remaining linked sprite pixels when that entry exhausts the H32/H40 sprite-pixel allowance.
- Preserve the existing mask interpretation: X=0 after an encountered X-nonzero sprite hides subsequent sprite output.
- Preserve original SAT ordering, per-line sprite count, shadow/highlight, and IM2 8x16 pattern paths.
- The shared sprite routine serves both CPU-timed collision/overflow evaluation and host VDP rendering. No additional PC-specific game tick is created.

## Validation

- New `test-r185-budget` passes GCC and Clang, all eight combinations of H32/H40, IM2 on/off and shadow/highlight on/off. Tests include exhausted budget and a partially drawn final 32-pixel sprite with 24 budget pixels left.
- As a regression sanity check, this new test **fails** against the previous original R184 renderer and **passes** against R185.
- New test passes GCC and Clang AddressSanitizer/UndefinedBehaviorSanitizer.
- Complete native GCC and Clang game executables rebuilt successfully.
- ROM-independent inherited test targets R164 sound chips, R165 cheats, R166 smooth presentation, R167/168 VDP, R169 DMA, R170–R175 ports/status/interrupts, R176 window 3D, R177–R183 CPU raster/sprites/SAT/rendering and R184 IM2 passed under GCC and Clang.
- The playable original-68000 CPU bus adapter tests R169/R170/R171/R172/R173/R174/R181 passed under GCC and Clang.
- `test-r164-audio` could not execute: it **requires the retail ROM**. This is not counted as a passing test.
- Original cartridge gameplay and image-level parity comparisons were NOT run: retail ROM not available.

### Unmodified generated original CPU objects

Original 68000/Z80 objects were reused only after byte-for-byte verification that the 66 checked recovered/generated source files and headers were unchanged from the prior trusted build, with the same C compiler flags. The modified native VDP and all other host code were compiled and linked anew into both executables.

## Known limits / next steps

This fixes one sprite-pixel budget discrepancy, not cycle-exact VDP emulation. Cross-scanline sprite masking/fetch timing, VDP FIFO and DMA arbitration, the unverified original 68000 level-4 IRQ handler, and hardware/retail-ROM differential testing remain outstanding.

## Build and run

```sh
make -j2 all
make test-r185-budget test-r184-im2 test-r183-blank test-r182-hscroll
# Requires a user-supplied exact cartridge for the ROM-dependent suite:
make test ROM=/path/to/user_owned_verified_Zero_Tolerance.rom
```

This release excludes the retail ROM and does not claim complete 1:1 gameplay parity.
