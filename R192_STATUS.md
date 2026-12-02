# Zero Tolerance — RE #8 / R192: DMA Fill per-access-slot progress

## Parent, scope, and fidelity boundary

- Parent **R191 `6b2c674`**. This work changes the native PC VDP adapter, its Makefile tests, and synthetic R191 tests with now-obsolete atomic DMA assertions. No original recovered 68000/Z80 routines have been changed.
- In R191, the DMA Fill seed waited for its FIFO drain, but the subsequent count-length burst was applied **atomically at that same time**. R192 commits one subsequent DMA Fill byte/word at each later VDP access slot.
- In the R192 timed path, seed and bulk fill retain their original captured address, command, auto-increment, source, length and fill data. The source/count registers now progress with the committed transfers, and DMA Busy remains high until the last one.
- Subsequent CPU FIFO words reserve drain slots *after* the in-progress fill's slots so they cannot overtake it. Existing four-entry CPU FIFO occupancy and wait-state handling are preserved. Direct/untimed synthetic fixture operations still use the prior synchronous path.
- H32/H40 active scanline slots use Genesis Plus GX's bus-slot positions. DMA fill throughput matches the documented 16 bytes per active H32 line and 18 in H40, although the seed itself first consumes its ordinary DATA-port slot(s).

## What was changed

1. `src/native_menu_vdp.h`: added finite DMA Fill progress state (captured command, address, increment, fill value, source, remaining length, total length and next drain time).
2. `src/native_menu_vdp.c`: seed drain commits the seed only; subsequent `zt_native_menu_vdp_fifo_advance()` calls commit individual bytes or words in chronological order, update the SAT cache through the existing VRAM helper, progress DMA registers, and clear Busy at completion. CPU write enqueue reserves the DMA memory-access slots so later FIFO writes run afterward.
3. New `tests/test_r192_dma_fill_slots.c` checks partial memory and register progress, FULL/EMPTY versus DMA Busy, CPU FIFO ordering, H32/H40 line boundaries, CRAM/VSRAM, and SAT cache timing.
4. New `tests/test_r192_game_dma_fill_slots.c` checks the same partial DMA state through reconstructed original 68000 I/O, no retail ROM required.
5. Previous R191 fixtures were adjusted to expect R192's *later* individual burst commits, rather than R191's atomic completion. Their seed and ordering assertions remain intact.

## Verified in this session

- `make -j8 all`: **PASS**; complete GCC `build/zt_pc` and Clang `build/zt_pc_clang` executables.
- `make -j4 test-r192-fifo test-r192-game`: **PASS**, GCC and Clang.
- R192 standalone and playable 68000 tests with `-fsanitize=address,undefined -fno-omit-frame-pointer`: **PASS**, GCC and Clang.
- Selected R145, R161, R164–R192 ROM-independent graphics, CPU I/O, DMA, SAT, sprite, audio-chip, cheats, Smooth Presentation, and experimental Window-Resolution 3D regression targets: **PASS**; see suite/test logs in this session. 93 PASS result lines were emitted by the parallel sweep.
- R192 standalone test against pristine R191 `src/native_menu_vdp.c`: **expected FAIL**, demonstrating old DMA Fill was not reserved across access slots. New R192 source: PASS.
- Source diff excludes recovered `original_c/` and all generated original game modules. Existing enhancements retained.

## Remaining limits — not a 100% hardware or game match

- **Blanking-period access locations are approximated** as evenly spaced 166/204 slots. Mode switches during an active DMA burst can also change bus timing in ways not represented by the slots reserved at acceptance.
- DMA **Copy** and **68000-to-VDP DMA** remain synchronous, not integrated with the same scheduler or CPU bus-request stall timing. DMA Fill arbitration after register changes and exact refresh-slot contention need further testing.
- Mode-5 mid-scanline raster updates, level-4 68000 interrupt handler recovery, full Interlace Mode 2 field composition, and retail-ROM differential comparisons remain incomplete.
- The retail cartridge ROM and private cartridge-derived fixtures are **not included**. No claim of fully 1:1 gameplay, exact video timing, or complete sound fidelity is made.

## Reference documentation

- Sega Genesis Software Manual, DMA transfer capacities: https://nemesis.hacking-cult.org/MegaDrive/Documentation/GenesisSoftwareManual.pdf
- Genesis Plus GX VDP access-slot and DMA scheduling reference: https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c
- Kabuto Genesis hardware notes: https://plutiedev.com/mirror/kabuto-hardware-notes

All new implementation and test code is independently authored, not copied from third-party emulator code.
