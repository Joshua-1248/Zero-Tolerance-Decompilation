# Zero Tolerance — RE #8, R184: Genesis Mode-5 Interlace Mode 2 rendering

## Source ancestry and scope

- Direct parent: **R183 `d2bae7b`**.
- This is a VDP renderer fidelity update, **not a new PC-only graphical enhancement**.
- The recovered original R91 C, generated native 68000/Z80 routines and game logic are not edited.
- Smooth Presentation, Window-Resolution 3D (experimental walls), modern controls, cheats, original audio and all F12 features remain preserved.

## Incorrect behavior in R183

R183 exposed the odd/even VDP status field, but its normal and shadow/highlight compositors always decoded Mode-5 patterns as ordinary 8×8, 11-bit-index tiles. In **Interlace Mode 2** (VDP register 12 bits 2:1 = binary `11`), Genesis background, window and sprite patterns are 8×16 pixels, with a **10-bit** pattern number. The physical line is `2 * host_field_scanline + odd_field` and the tile map advances after 16 physical pattern rows. Sprite Y positions similarly use physical-line units, with the IM2 sprite anchor offset of 256 rather than 128.

## R184 changes

- Use 8×16 / 64-byte patterns and 10-bit tile-number wrapping only when `reg[12] & 0x06 == 0x06`.
- Decode the even/odd physical field row in Plane A, Plane B, the Window plane, and ordinary or shadow/highlight presentation.
- Use 16-line vertical tile cells for scroll maps and window maps, preserving 8-pixel cell width and existing hardware horizontal scroll.
- Preserve vertical scroll in physical interlace lines and apply 16-row vertical flip addressing.
- Evaluate sprite Y/height in interlaced physical-line units, 16 pixels per tile; preserve linked SAT order, sprite pixel limits, and cached SAT fields.
- Leave non-IM2 8×8 patterns and existing interlace-field status logic unchanged.

## Validation (no private cartridge required)

- New `test-r184-im2` under GCC and Clang: **PASS**. Tests even/odd fields, interlace rows across cell boundaries, vertical scroll and flip, Window, high-priority sprites, H32/H40, normal and shadow/highlight renderers.
- New tests under GCC and Clang AddressSanitizer + UndefinedBehaviorSanitizer: **PASS**.
- Existing R167-R183 ROM-independent VDP rendering, sprite-status and timing tests: **PASS** under GCC and Clang.
- Existing R164 sound-chip, R165 cheats, R166 Smooth Presentation and R176 Window-Resolution tests: **PASS** under GCC and Clang.
- Playable CPU bus integration regressions from R169-R181: **PASS** GCC and Clang.
- Full native GCC + Clang application executable rebuilds: **PASS**; original generated CPU objects reused unchanged, all modified host code recompiled and linked.
- Cartridge-dependent startup and visual differential tests: **NOT RUN**; no verified retail ROM provided.

## Scope limitations

- This presents **one interlaced field per host frame**. It does not implement an optional full 448/480-line two-field weaving or motion-adaptive deinterlacing.
- The render pipeline remains a VDP **frame snapshot**: mid-scanline changes, cycle-accurate sprite fetches, FIFO occupancy, and DMA bus stalls remain incomplete.
- Original 68000 level-4 exception dispatch remains unverified. Full hardware or retail-game 1:1 parity is **not claimed**.

## Build and tests

```sh
make -j2 all
make -j2 test-r184-im2 test-r183-blank test-r182-hscroll test-r180-display test-r176-window
make test ROM=/path/to/user_owned_verified_Zero_Tolerance.rom
```

## Hardware references

- Sega, *Genesis Technical Overview* (interlace mode 2 patterns 8×16).
- Sega, *Genesis Software Manual* (Mode 2 sprite vertical size).
- ekeeke/Genesis-Plus-GX: `core/system.c` (`im2_flag`), `core/vdp_render.c` (`render_bg_m5_im2`, `render_obj_m5_im2`, `parse_satb_m5_im2`).
