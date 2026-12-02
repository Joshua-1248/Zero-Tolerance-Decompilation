# Zero Tolerance (Sega Genesis) — RE #8 / R188

## Revision and target

- Parent: **R187** (`ad857d2`).
- Target: Sega Genesis Mode-5 DMA **command decoding** and **seed-data transfer order**, plus the retained FIFO **data latch** needed for non-VRAM DMA Fill.
- All code changes are in the host-native VDP adapter and unit/integration tests. Original reconstructed 68000/Z80 game code, `original_c/`, and generated 68000/Z80 C modules remain unchanged.
- Existing PC enhancements remain present; this revision does not modify high-resolution 3D or Smooth Presentation.

## Previously modeled discrepancies

1. DMA Copy (register 23 mode `11`) only accepted destination code `$30`, but original Mode-5 Copy checks CD4 and ignores CD0–CD3. Commands such as `$31` and `$3F` therefore failed to copy.
2. VRAM DMA Fill started its count-based byte transfers at the seed write's original destination address. The original Mode-5 VDP **executes the seed data-port write first**, advances the auto-increment, and then runs the programmed fill length. Consequently the prior port modeled one fewer increment and placed the last fill byte too early.
3. DMA Fill was only armed for VRAM writes (`$21`). Original Mode-5 DMA arming is controlled by CD5 + register 23 mode `10`, including CRAM (`$23`), VSRAM (`$25`), and invalid destination modes.
4. The VDP had no retained four-word FIFO data latch. CRAM and VSRAM DMA Fill obtain their repeated word from the **next FIFO data slot**, which can differ from the seed write.

## R188 implementation

- Accept DMA Copy whenever CD4 is set; no arbitrary requirement that CD0–CD3 are zero. The non-CD4 hardware lock-up condition remains unimplemented, not silently claimed supported.
- Perform one seed transfer and address increment **before** the N count-based transfers for VRAM Fill. Preserve the established R169 low/high VRAM seed byte lanes; count and wrap the extra auto-increment.
- Arm DMA Fill regardless of CD0–CD3. Recognize CRAM and VSRAM fills, respect the existing CRAM 128-byte address wrap and the native model's 40-word VSRAM address boundary, and advance even for invalid destinations.
- Retain a four-word FIFO data-latch ring. The seed write advances the ring; CRAM/VSRAM Fill use its next slot, while VRAM Fill uses the seed's high byte.
- Preserve DMA source/length register completion and word-count diagnostics.
- Update the old R169 test expectations that assumed seed and count-based Fill overlapped at the same address. Leave all the other old test cases in place.

### Critical accuracy boundary

The four-word ring stores **data** only. It does not emulate the FIFO's physical slot occupancy, drain timing, open-bus bits, DMA scheduling, 68000 CPU wait states, or midscanline effects. VRAM, CRAM and VSRAM fills execute immediately in the native model. These tests verify Mode-5 logical behavior against reference implementation rules, **not cycle-exact cartridge hardware**. In particular, the VSRAM boundary follows the project's existing 40-word accessible VSRAM model, not an independently captured invalid-region bus test.

## Independent failure reproduction

A new minimal DMA Copy alias testcase was compiled with the **unchanged R187** `native_menu_vdp.c`: it failed its copy assertion (exit 134). The same test compiled with **R188** passed (exit 0). This distinguishes a corrected behavior from a test constructed to pass an unchanged implementation.

## New tests

`make test-r188-dma`

- CD4 aliases `$30/$31/$33/$3F` in copy mode;
- 3-byte VRAM Fill including seed/auto-increment and crossing `$FFFF → $0000`;
- CRAM Fill with a distinct seed word and next-FIFO-slot data;
- VSRAM Fill at the last accessible register pair;
- invalid destination Fill that clocks the address without changing VRAM.

`make test-r188-game`

- Repeat DMA Copy alias and CRAM Fill through `zt_r158_io_write`, the **playable reconstructed 68000 I/O dispatch**.

Both GCC and Clang passed both new targets at `-O2 -Wall -Wextra -Werror -pedantic`. The standalone new test also passed **GCC and Clang AddressSanitizer + UndefinedBehaviorSanitizer**.

## Inherited verification

- Both complete native game executables (`make -j2 all`) rebuilt with GCC and Clang. The already-compiled original reconstructed modules and original source archives were unchanged.
- All selected inherited ROM-independent R169–R181 DMA, CPU bus, H/V status, IRQ, SAT/cache and sprite tests passed (GCC + Clang).
- R167–R187 selected ROM-independent visual/VDP tests passed, including H32/H40 sprite budgets, Mode 2 interlace, X-zero masking carry, shadow/highlight and original VDP compatibility fixtures.
- R160 controls, R161 frame-stability, R163 depth, R164 sound-chip, R165 cheats, R166 Smooth Presentation and R176 Window-Resolution 3D tests passed.
- ROM-backed gameplay comparisons and the original-intro test **were not run** because no retail ROM was available in this environment.

## Reference material

- Genesis Plus GX, `core/vdp_ctrl.c`, `vdp_68k_ctrl_w`, `vdp_68k_data_w_m5`, `vdp_bus_w`, `vdp_dma_fill`, `vdp_dma_copy`:
  https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c
- Charles MacDonald, *Sega Genesis VDP Documentation* v1.5f, control and DMA sections.

Reference source was **inspected**, not copied verbatim. No original retail ROM, BIOS, or external source code is bundled.

## Next goals

1. Clock the VDP FIFO according to H32/H40 active/blanking bus access slots, with CPU reads/writes stalling only when real hardware requires it.
2. Replace synchronous DMA completion with scheduled DMA accesses and real 68000/Z80 bus contention.
3. Recover and dispatch the original level-4 68000 IRQ handler only after reliable ROM-backed confirmation.
4. Differential-test the game against original cartridge footage/hardware state (currently unavailable).

**Complete 1:1 behavior is not yet established.**
