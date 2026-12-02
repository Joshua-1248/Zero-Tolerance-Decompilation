# Zero Tolerance RE #8 — R172: NTSC Genesis VDP H/V and HBlank timing

## Provenance

- **Direct parent:** R171 Git `bcb051c` (Mode-5 data-port fidelity).
- R172 changes the playable host VDP beam/status I/O adapter, adds an independent NTSC beam helper, new tests and this report.
- The recovered original game C files, reconstructed original Motorola 68000/Z80 code, gameplay logic, intro/audio reconstruction and PC enhancements remain untouched.
- This no-ROM release includes complete source, Git ancestry and native Linux GCC/Clang builds.

## Corrected hardware behavior

1. **H-counter discontinuities**: the old synthetic linear `$00..$FF` sweep is replaced by the nominal Mode-5 H32 (`$00..$93`, `$E9..$FF`) and H40 (`$00..$B6`, `$E4..$FF`) counter ranges, including the horizontal retrace jumps. H32 has an exact 20-master-clock period per count in the standard mode; H40 uses nominal piecewise periods through HSYNC.
2. **Vertical counter progression**: the virtual beam is referenced to the original VBlank interrupt, around V=$E0 instead of an arbitrary line zero. In NTSC 224-line mode the V-counter skips `$EB..$E4` (physical lines 235–261 map to 229–255). The optional original NTSC 240-line mode instead uses the truncated 8-bit physical count, since it does not provide stable NTSC video.
3. **HBlank status bit**: the 68000 VDP status read sets bit 2 in the documented H32/H40 horizontal blanking ranges, including the H-counter reset/wrap portion.
4. **VBlank status bit**: the status read now uses the same beam-line model as the H/V port, rather than the previous independent first-38/262-frame calculation and unconditional `in_irq` shortcut.
5. **Byte lanes and native frame budgets**: the H/V port retains correct 68000 high/low byte selection; counter phase scales to the same reconstructed CPU-frame budget used for original-game VBlank timing, including the optional stability adjustment.

## Validation performed

- **PASS** GCC and Clang full `make -j4 all`; both Linux executables rebuilt from this revision.
- **PASS** R172 beam-unit and 68000 playable-I/O integration tests under GCC and Clang. Tests exercise H32/H40 discontinuities and resets, 224/240-line behavior, V-counter jump, wrap, HBlank/VBlank status, byte lanes and frame-budget scaling.
- **PASS** R172 beam-unit test with GCC AddressSanitizer + UndefinedBehaviorSanitizer.
- **PASS** R171 data-port, R170 control-port, R169 DMA, R168 shadow/highlight, R167 VDP compositing and R166 smooth-presentation tests, both compilers.
- **PASS** R165 cheats/knockback hooks, and original-menu VDP and native-startup regression tests, both compilers.
- No retail ROM was present for a game-to-hardware differential, so **1:1 end-to-end fidelity is not established**.

## Boundaries — do not overclaim

- The standard H32 nominal counter has exact arithmetic; the H40 piecewise HSync timing is a documented nominal approximation, **not a cycle-perfect electrical signal trace**. Nonnormal EDCLK/HSYNC register combinations and display timing changed midline are not modeled.
- Reconstructed 68000 instruction cycle estimates still place reads at approximate virtual beam positions, and the frame-start VBlank anchor is approximate. Field/interlace and PAL timing are not added (this PC port models overseas NTSC by default).
- FIFO occupancy, 68K DMA bus stalls, scanline-accurate VDP writes, HV hardware latch triggering and mid-line register effects remain unimplemented. Existing synchronous FIFO status is unchanged.
- Original-game audio/gameplay equivalence requires further retail-ROM and/or real-hardware trace comparisons.

## Hardware references

- Mode-5 H/V counter ranges and blanking transitions: https://plutiedev.com/mirror/kabuto-hardware-notes
- Genesis Plus GX empirical H/V timing notes: https://raw.githubusercontent.com/ekeeke/Genesis-Plus-GX/master/core/hvc.h
- Hardware measurement discussion: https://gendev.spritesmind.net/forum/viewtopic.php?start=30&t=519

No reference-emulator source code or third-party tables were copied into the released implementation; only the documented counter transition values and timing constants were used.

## Rebuild

```
make -j4 all
make test-r172-beam test-r172-game test-r171-ports test-r171-game \
  test-r170-ports test-r170-game test-r169-dma test-r169-game \
  test-r168-shadow test-r167-vdp test-r166-smooth test-r165-cheats \
  test-native-original-menu
make test ROM=/path/to/your/verified/retail_rom
```

Linux executables: `build/zt_pc` (GCC) and `build/zt_pc_clang` (Clang).
