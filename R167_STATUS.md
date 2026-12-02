# Zero Tolerance — RE #8 R167 Original Genesis VDP Fidelity

## Parent and preservation

**Direct parent:** R166 `c7296be` (whose parent is R165 `4632568`).
This revision does not edit original recovered 68000/Z80 instructions, original
R91 C files, gameplay, cheats, modern controls, audio, pacing, or input.
Only the existing host-side mode-5 tile compositor is extended.

## Hardware behavior implemented

- Genesis **Window plane** (VDP register 3 name-table base, register 17 H
  split in 16px / 2-cell units, register 18 V split in 8px / 1-cell units).
  The horizontal and vertical areas combine as in original hardware, and
  wherever Window is selected it **replaces** scrolling plane A. No Window
  pixels use H/V scrolling; transparent Window pixels expose plane B/backdrop,
  not plane A. Window uses normal plane-A priority against sprites and plane B.
- Correct H40 64-cell and H32 32-cell **Window name-table pitches** and the
  H40 restriction on window-base register bit 1.
- Genesis VDP register 11 bit 2 **2-cell vertical scroll**: VSRAM contains
  independently selectable A/B scroll words for every 16-screen-pixel column
  pair. The existing full-plane vertical scroll remains unchanged when off.

Authoritative specification: Sega Genesis Technical Overview 1.00,
Vertical Scroll pages 51-52, Window pages 55-60.
Reference: https://manualzz.com/doc/13948468/sega-genesis-technical-overview

## Tests and compatibility

- `make -j2 all`: reconstructed native Linux **GCC and Clang builds pass**.
- `make test-r167-vdp`: both compilers pass, covering H/V Window quadrants,
  right/bottom splits, union, transparent Window vs Scroll A, sprite priority,
  H32/H40 pitch and base masks, and independently interleaved A/B VSRAM.
- The golden-image-hash guard was generated using the **unchanged R166**
  compositor, not R167. Eight deterministic, non-ROM video scenes with the new
  modes disabled match R166 pixel-for-pixel, both GCC and Clang.
- All previously run ROM-free R145 palette/VDP, R156 timing, R159 controls,
  R160 direct controls/enhancements, R161 timing, R164 audio chips, R165
  cheats/knockback, R166 smooth presentation regression tests passed.

## Limits — do not claim complete hardware/ROM parity

- This is a verified improvement against documented Genesis VDP operation, not
  a demonstration that *every* retail Zero Tolerance scene uses these modes.
- Retail-ROM 68000/Z80 gameplay differential and live X11 image comparisons
  were not completed for this revision: no verified 2 MiB retail ROM was
  supplied for the run. No original ROM or ROM-derived data is distributed.
- Mid-frame VDP state changes, shadow/highlight effects, scanline-exact
  DMA/pixel behavior, 68000 cycle estimates, and the noted YM analog fidelity
  limitations still need additional research and testing.
- The reported crouch + enemy-damage fault is not declared fixed.

## Build/tests

```sh
make -j2 all
make test-r167-vdp test-r145 test-r166-smooth test-r165-cheats \
     test-r159-host test-r160-direct test-r160-enhancements \
     test-r161-frame test-r164-chips
# For original-game integration, separately provide your own verified ROM:
make test ROM=/path/to/private/retail_rom
```

Standalone executable copies are included at top-level as `zt_pc` (GCC) and
`zt_pc_clang` (Clang). Their original-ROM loading checks are preserved.
