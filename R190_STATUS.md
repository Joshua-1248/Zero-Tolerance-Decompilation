# Zero Tolerance — RE #8 / R190: delayed CPU-to-VDP FIFO memory commits

## Baseline and scope

- Parent: **R189 `4a57fd5`**.
- Mode-5 FIFO fidelity, not a replacement for retail Genesis ROM behavior.
- Original game translations under `original_c/`, generated 68000/Z80 routines, gameplay mechanics, and existing PC options are untouched.
- No cartridge ROM or proprietary game assets included.

## R190 implementation

1. **Four FIFO entries retain their accepted commands and destinations.** The host captures each CPU data word's 16-bit VDP address, transfer command and value at enqueue time. The VDP address auto-increments immediately, independent of the future bus write. Later VDP register/control changes do not retarget queued writes.
2. **Memory writes occur when entries drain.** `zt_native_menu_vdp_fifo_advance()` executes accepted VRAM/CRAM/VSRAM writes in FIFO order only once the entry's scheduled access time arrives; ordinary DATA writes no longer directly alter memory at enqueue. VRAM odd-address byte exchange remains correct.
3. **SAT write-through cache respects drain time.** A CPU write to sprite Y/size/link bytes cannot modify the R181 internal SAT cache before reaching the VRAM access slot. Thus subsequent CPU-timed sprite scans use the appropriate committed cache state.
4. **The playable reconstructed 68000 services FIFO commits** before completed scanline evaluation, timed data/control/status reads, and VBlank. The original 68000 FIFO wait states, FULL/EMPTY status and four-word latch remain active.
5. **FIFO clock continuity without sound:** In ROM-independent tests with audio disabled, the model includes elapsed VBlank frames in its absolute clock. In normal audio-enabled operation, it retains the existing accumulated master-clock base.
6. **Legacy compatibility:** Untimed direct VDP writes, and DMA Copy, DMA Fill, 68000-to-VDP DMA, retain their existing synchronous paths. DMA Fill seed still occupies a FIFO timing entry but the DMA completes immediately. Timing for DMA/FIFO contention is not reconstructed here.

## Reproduction and verification

- R190 standalone test fails against R189 source at the pre-drain VRAM assertion (`tests/test_r190_fifo_deferred.c`) and passes with R190.
- `make -j2 test-r190-fifo test-r190-game test-r189-fifo test-r189-game`: GCC and Clang pass.
- Both full Linux binaries: `make -j3 all` passed GCC and Clang.
- Broad selected R164–R189 ROM-independent graphics, VDP, 68000 bus, DMA, audio-chip, cheats, Smooth Presentation and high-resolution-option regressions passed under GCC and Clang.
- GCC and Clang AddressSanitizer+UndefinedBehaviorSanitizer: standalone R190 and playable 68000 R190 integration tests passed.
- CPU-path coverage includes status polling, old-value reads before drain, new-value reads after drain, 68K fifth-write stalls and cross-frame time. Standalone coverage includes odd-address writes, SAT updates, FIFO order, command snapshots and untimed behavior.
- Retail-ROM visual and gameplay differential testing: **not performed** (no owned ROM present).

## Remaining limitations (important)

- **Not cycle-exact.** H32/H40 active-display FIFO slots use published emulator timings; blanking access slots remain uniformly distributed estimates. Original CPU instruction cycle estimates and within-scanline video fetch ordering are not hardware-trace validated.
- DMA transfers still operate synchronously and may interact incorrectly with pending FIFO writes; DMA busy/waits, bus contention and refresh slots remain outstanding.
- The host draws a framebuffer from committed VDP memory, not individually fetched per pixel; mid-scanline display/register/pattern changes and complete Interlace Mode 2 field composition remain outstanding.
- Original 68000 level-4 interrupt dispatch not recovered/implemented. PAL hardware path is not reconstructed by this NTSC FIFO scheduler.
- The retail cartridge must be used privately for original behavior comparisons; full 1:1 parity cannot be claimed from synthetic tests.

## References

- Sega Genesis Plus GX `core/vdp_ctrl.c` — original VDP FIFO access-slot tables and CPU write-state behavior: https://github.com/ekeeke/Genesis-Plus-GX/blob/master/core/vdp_ctrl.c
- Charles MacDonald, Sega Genesis VDP documentation v1.5f — 4-entry FIFO status and bus accesses.

No GPL-derived Genesis Plus GX source code is imported. Only independently implemented host code and documented hardware timing constants are used.
