# Zero Tolerance — RE #8 R179: Genesis Mode-5 sprite table capacity and alignment

## Parent / source integrity

This revision is based directly on **R178 (`2eae14f`)**. No recovered original Motorola 68000 or Z80 routines, original R91 sources, gameplay logic, PC control configuration, Smooth Presentation, or Window-Resolution 3D enhancement were modified. R179 changes only the native VDP sprite table evaluator, adds a dedicated regression test, and includes fresh GCC and Clang binaries.

## Correction

The previous sprite evaluator always traced a maximum of **80 sprite-table links** and used all seven low VDP register-5 bits to locate the Sprite Attribute Table. The original Genesis Mode-5 hardware has *mode-dependent SAT capacity and alignment*:

- **H32 / 256 pixels**: 64 sprite entries, 512-byte SAT alignment.
- **H40 / 320 pixels**: 80 sprite entries, 1024-byte SAT alignment (register 5 bit 0 ignored for SAT base).
- A link pointing beyond the currently supported sprite-table capacity stops list parsing instead of treating unrelated VRAM as another sprite entry.
- Both original sprite collision/overflow status generation and the final on-screen sprite compositor use this corrected evaluator. The existing per-line limits (16/20 sprites, 256/320 pixels) remain unchanged.

These rules match the documented Genesis Mode-5 SAT dimensions and the relevant Genesis Plus GX `parse_satb_m5` limit (`bitmap.viewport.w / 4`). See:

- https://plutiedev.com/sprite-table
- https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_render.c
- https://www.backoldgaming.com/data/medias/files/documents/Genesis_Technical_Overview.pdf

## Validation (no cartridge ROM)

- Full `make -j4 all`: **PASS GCC and Clang**. Distributable binaries rebuilt and included.
- New `make test-r179-sat`: **PASS GCC and Clang**. Tests valid last H32 entry #63, rejection of H32 entry #64, valid H40 entry #79, H40 register-5 bit-0 alias, and distinct H32 half-kilobyte table addresses.
- The same new test with **GCC and Clang ASan + UBSan**: **PASS**. This instruments the standalone VDP adapter, not all generated original-game objects.
- Inherited R165–R178 ROM-independent checks: **PASS**. Covered R165 cheats, R166 Smooth Presentation, R167–R174 VDP mode-5 behavior (including DMA and status registers), R175 H-INT, R176 window-resolution walls, R177 CPU-timed raster and R178 CPU-timed sprite status. The inherited R164 sound-chip test also passed.
- `git diff R178..R179` confirms the recovered source modules and generated 68000/Z80 routines are untouched. Full Git history included.

## Limitations / next work

This is a precise and testable SAT parsing correction, not evidence of complete 1:1 Genesis or retail-ROM parity. The native VDP model still approximates within-scanline sprite prefetch, VDP FIFO operation, DMA CPU stalls and other timing. The original game level-4 exception handler has not been verified from retail ROM. The user must supply their own original retail cartridge for differential testing. No ROM is bundled.

## Rebuild

```sh
make -j4 all
make test-r179-sat
# For ROM-dependent regression: make test ROM=/your/private/retail/ZeroTolerance.rom
```
