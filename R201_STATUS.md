# Zero Tolerance (Sega Genesis) — RE #9 R201 full sweep

Parent R200 `9902791`. The original reconstructed game code is unchanged. R201 fixes the host adapter's FIFO-full wait after a long internal DMA reservation. R200 called the standalone FIFO helper before advancing CPU time, so it could drain a future DMA burst and commit a queued CPU write before intermediate host VBlank handoffs. This is a chronological ordering bug in the existing model, not a claim of measured hardware bus timing.

## Implementation
- Share the incremental R197/R199 external DMA bus-wait scheduler with the playable DATA-port FIFO wait. Check FIFO occupancy after draining only events due at the current time; if full, wait for the head entry's reserved access deadline, count the wait once, and accept the incoming word only after the CPU reaches that time. No 68000 original instruction or interrupt handler runs during the suspended access. Raster, VDP, host frame handoff and Z80 timing continue in chronological order. Frame budget is recomputed after each modeled VBlank. The standalone VDP FIFO interface is unchanged. A quit/fault during the wait aborts acceptance.
- Smooth Presentation and Window-Resolution 3D fall back to the actual VDP frame during active internal Fill or Copy, as already done for external DMA. Other enhancement algorithms and simulation remain unchanged.

## Verification
- R200's GCC baseline aborts at the new intermediate-frame assertion: the internal DMA is already inactive. R201's threaded integration test passes for 65,536-unit Fill and Copy in both GCC and Clang, with enabled/unmasked VINT, audio on/off and a frame-budget change. It checks remaining DMA progress, pending FIFO occupancy, memory contents, chronological host handoffs, pending IRQ and exact modeled stall accounting. It also compares interpolated and actual framebuffer output using a deliberately different cached view: when DMA is active the output is identical to the unmodified VDP frame.
- `make -j5 -k all` plus 70 named ROM-independent targets completed with exit 0 and 179 PASS log entries (overlapping checks, not unique scenarios). See the included target list, full log and supplemental presentation regression log.
- All 59 tracked files in `original_c/` and the three generated 68000 game/view and Z80 translation sources are unchanged. Both Linux x86-64 executables freshly linked with R201 host code at -O2; unchanged generated game/view objects reused at -O0, Z80 GCC -O1/Clang -O0. Both `--version` commands report R201. No ROM was present or tested; live gameplay and performance validation remain outstanding.

## Remaining issues / next sweep
A new standalone reproduction (`tests/repro_r201_dynamic_slots.c`, `R201_DYNAMIC_SLOT_REPRO.txt`) changes display-enable from off to on during a timed 100-byte Copy with a later queued CPU write. At the stale FIFO reservation deadline 4157 MCLK, the CPU word 0x1234 has committed even though 89 Copy bytes remain. This violates the current model's own FIFO/DMA ordering rule. R202 should retime outstanding access reservations when display state or horizontal mode changes and test both bandwidth directions. Exact physical refresh-slot positions, midscanline pixel fetching, concurrent DMA reprogramming and original level-4 handler verification remain outstanding. Window-Resolution 3D remains experimental. No claim of retail gameplay parity.

## Build / run
`make all test-r201-game`. Use your own retail ROM with either included executable. Source ZIP excludes original retail ROM and full Git history.

- GCC and Clang combined AddressSanitizer/UndefinedBehaviorSanitizer runs passed the final R201 regression including framebuffer checks (host sources instrumented, unchanged generated objects reused).
