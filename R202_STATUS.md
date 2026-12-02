# Zero Tolerance (Sega Genesis) — RE #9 R202 full sweep

Direct parent: R201 `a36bcf0`. R202 fixes outdated FIFO/DMA access-slot reservations after changes to VDP display enable, 224/240-line height or H32/H40 horizontal mode. The existing model scheduled DMA steps using the new calendar but retained FIFO deadlines and burst-end reservations calculated using the old calendar. In a 100-byte Copy, a queued CPU write committed at 4157 master clocks while 89 Copy bytes remained. R202 leaves that CPU write queued at the same clock.

## Implementation
- Keep the latest drained absolute master clock and the first reserved access slot of each FIFO word. The playable CPU CTRL-port adapter already drains through the current master clock before writing a control register. Untimed startup/fixture behavior is unchanged.
- When relevant mode bits change, rebuild remaining reservations using the new slot calendar, maintaining the old chronological ordering of active DMA and queued FIFO transactions. Fill seeds retain their associated burst reservations; half-completed VRAM CPU writes, Copy reads and external DMA reads retain their progress and require only their remaining slots. The external DMA completion clock and overall FIFO cursor are recalculated as well. Retiming itself does not commit memory or re-read previously latched source data. Unrelated register changes do not trigger retiming.
- The underlying slot-rate model, game rules, renderer algorithms, audio and optional enhancements are unchanged. This is a correction to internal scheduler consistency, not measured physical slot-by-slot hardware behavior.

## Verification
- Baseline reproduction in `R202_BASELINE_REPRO.txt`; R201 fails the new ordering regression, R202 passes.
- Standalone tests cover both display transition directions, H32/H40, visible height changes, partial FIFO words, active and queued Fill, Copy and external DMA source-latch preservation. The playable CTRL-port integration test verifies current-clock synchronization and that an unrelated register write leaves reservations alone. Both new tests pass under GCC and Clang.
- `make -j6 -k all` and 71 ROM-independent regression targets (exit 0), plus the separate `test-r202-game` target (exit 0): 72 targets, 183 lines beginning with PASS in the two logs. These are overlapping checks rather than 183 distinct scenarios. Other successful output does not necessarily begin with PASS. Combined AddressSanitizer/UndefinedBehaviorSanitizer passed for the new standalone test under GCC and Clang.
- All 59 tracked files in `original_c/` and the generated original 68000 game/view and Z80 translation sources are unchanged. Both x86-64 Linux executable links were rebuilt with R202 host code at -O2. The existing generated game/view objects were reused at -O0, and Z80 objects GCC -O1/Clang -O0. Both executables report R202. Source bundle excludes the original retail ROM and full Git history.

## Remaining limitations / next sweep
- No retail ROM was available; no live gameplay or performance verification. Exact physical blanking refresh slots, mid-scanline pixel fetch timing, simultaneous reprogramming of the same DMA engine and the original level-4 interrupt handler remain unresolved. Window-Resolution 3D is still experimental.
- Next investigate original DATA-port reads: the current playable adapter drains only events due at the current clock, then reads directly from VRAM/CRAM/VSRAM, without modeling the read-prefetch pipeline or its memory arbitration. Establish hardware behavior before implementing changes.

## Build / run
`make all test-r202-slots test-r202-game`. Supply your own original retail ROM. See both regression logs and the sanitizer log for test output.
