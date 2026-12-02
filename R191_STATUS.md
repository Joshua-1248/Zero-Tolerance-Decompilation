# Zero Tolerance — RE #8 / R191: FIFO-ordered DMA Fill seed

## Parent, scope and exact claim

- **Parent:** R190 `e45bfe7`.
- Original Sega Genesis Mode-5 VDP bus behavior is the reference. R191 changes the native PC adapter (`src/native_menu_vdp.c`, `.h`), not recovered 68000/Z80 game code.
- The **CPU DATA-port seed of DMA Fill now waits for its scheduled FIFO drain**. Earlier queued CPU DATA writes commit first. The fill's initial seed write and length-counted burst are applied when that seed reaches its access slot, not at 68000 enqueue time.
- **Important:** the length-counted fill burst is currently **atomic at the seed's drain**. It is not a cycle-exact implementation of the separate DMA copy/fill access slots, and DMA Copy/68000 DMA continue to run synchronously. This is a targeted ordering correction, *not* complete DMA/FIFO arbitration.

## Changes

1. **FIFO-ordered seed:** A queued DMA Fill seed is represented by a distinct FIFO event. Normal VRAM/CRAM/VSRAM writes queued before it can no longer be overwritten or incorrectly reordered by an immediate Fill.
2. **Enqueue snapshots:** The seed captures its original 16-bit address, target command, auto-increment, transfer count, DMA source register values, and the separate fill-data-ring word. Changes made to VDP control registers while the seed waits cannot redirect the captured memory operation.
3. **Commit:** The seed and its (currently atomic) fill burst execute when the FIFO entry drains. The R181 sprite cache is updated using the same VRAM-store helper as other VDP bus writes.
4. **Status:** DMA Busy is asserted while the seed is armed or waiting in FIFO and clears when it drains; FIFO FULL/EMPTY status continues to reflect the actual timing queue. The synthetic counters and length registers advance at the atomic completion event.
5. **Untimed compatibility:** Legacy direct `zt_native_menu_vdp_data_write` fixtures remain synchronous, retaining R188 DMA Fill semantics (seed byte lanes, VRAM wrapping, CRAM/VSRAM fill word, unsupported target). No original recovered code or other PC enhancements changed.

## Verification performed

- `make -j4 all` GCC and Clang: **PASS**.
- `make -j2 test-r191-fifo test-r191-game`: **PASS** both compilers.
- `make -j4 test-r188-dma test-r188-game test-r189-fifo test-r189-game test-r190-fifo test-r190-game`: **PASS** both compilers.
- Full selected ROM-independent R145 and R164–R191 graphics, original 68000 I/O, DMA, sound-chip, cheats, Smooth Presentation and Window-Resolution 3D regression suite: **PASS**, both compilers.
- R191 standalone and playable-68000 tests with `-fsanitize=address,undefined -fno-omit-frame-pointer`: **PASS**, GCC and Clang.
- R191 pre-drain regression checked against pristine R190 source: **FAIL on R190 at the old/immediate memory write**, passes on R191. See `/mnt/data/zt_r191_prev_repro.log` for the controlled baseline failure.
- Diff from R190 changes neither original 68000/Z80 recovered C modules nor their generated CPU equivalents.
- Retail cartridge ROM and private fixtures are not present; no cartridge differential or visual 1:1 claim.

## Next substantial accuracy work

- Schedule **individual DMA Fill/Copy slots** rather than executing the fill burst atomically.
- Arbitrate DMA Copy, 68000 bus DMA, and CPU FIFO transfers without fabricating stalls for Fill/Copy (which can run internally with the 68000 executing).
- Complete hardware-verified blanking/refresh slots, DMA BUSY transitions and 68000 DMA bus-request stalls.
- Recover original 68000 level-4 interrupt dispatch only from verified original code; no speculative handler or injection.
- Original-ROM frame, gameplay and audio comparisons remain pending.

## Original hardware references (conceptual, no third-party code copied)

- Sega Genesis Software Manual and Technical Overview, DMA and FIFO chapters.
- [Genesis Plus GX `core/vdp_ctrl.c`](https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c), FIFO slots / DMA fill function.
- Plutiedev Kabuto hardware notes, FIFO and internal DMA interactions: https://www.plutiedev.com/mirror/kabuto-hardware-notes

This revision uses independently authored host code and tests, not imported Genesis Plus GX code. It contains no retail ROM or distributed proprietary game assets.
