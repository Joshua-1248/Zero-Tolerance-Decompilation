# Zero Tolerance — RE #8 R182: Genesis Mode-5 horizontal-scroll register 11 fidelity

## Baseline and source integrity

Direct parent: **R181 `3d4f50d`**. This release changes only the host-native VDP compositor (`src/native_menu_vdp.c`), a new ROM-free renderer test, Makefile test targets, release documentation, and newly linked Linux GCC/Clang executables. The recovered original 68000/Z80 game routines, original R91 C code, and all existing PC enhancements (including Smooth Presentation and experimental Window-Resolution 3D) are unchanged.

## Corrected rendering behavior

Previously, register 11 horizontal scroll mode `01b` was incorrectly treated like `00b` (single full-screen scroll offset). Original Genesis hardware instead repeats the first eight H-scroll table line entries across each eight-line block. This mode is commonly described as reserved/invalid in some older documentation, but reference implementations model its actual behavior.

The normal tile compositor and the shadow/highlight compositor now use **the same** line selection logic:

| `reg[11] & 3` | Horizontal scroll table line index | Effect |
|---|---|---|
| `00` | `0` | Full-screen |
| `01` | `y & 7` | First eight entries repeat every eight visible scanlines |
| `10` | `y & 0xF8` | Eight-pixel cell row |
| `11` | `y & 0xFF` | Every scanline |

The new implementation follows the four `hscroll_mask_table` entries `{0x00, 0x07, 0xF8, 0xFF}` in Genesis Plus GX's `core/vdp_ctrl.c` and the Mode-5 VDP register descriptions.

References:
- https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c
- https://plutiedev.com/vdp-registers

## Tests completed

- Complete `make -j2 all` GCC and Clang **PASS**; both executables freshly linked with the R182 host VDP code.
- New `make -j2 test-r182-hscroll` GCC and Clang **PASS**. Checks modes 00, 01, 10 and 11 in H32/H40 and normal/shadow-highlight rendering, with independent Scroll A and Scroll B offsets and eight-line repetition across screen rows.
- New GCC and Clang **ASan + UBSan PASS** for the R182 regression test.
- ROM-independent inherited R166–R181 VDP, sprite, DMA, H-INT, native 68000 I/O integration, original frame compatibility, sound-chip, cheats, smooth-presentation, and experimental Window-Resolution 3D tests **PASS** in both compilers. Selected earlier tests also passed.
- `test-r165-intro` was attempted but requires the user's private retail ROM, and correctly exited with `Set ROM=/private/path/to/retail_ROM`. It is **NOT** reported as a pass or a code regression.

## Limits and next reimplementation targets

This revision improves the native *snapshot* renderer. It does not provide cycle-exact scanline scroll register latching, FIFO/CPU stalls, the original level-4 interrupt handler, or a retail-ROM visual/gameplay comparison. Full 1:1 hardware fidelity remains unverified. R182 does not change the original game simulation or the high-resolution wall renderer.

## Rebuild and verify

```bash
make -j2 all
make -j2 test-r182-hscroll test-r181-sat test-r181-game test-r180-display
# ROM-backed validation, only with your own authorized dump:
make test ROM=/path/to/your/retail_zero_tolerance.rom
```

No cartridge ROM is included in the source release.
