# Zero Tolerance RE #9 R219 — burst reservation and original gameplay-pass accounting

Parent R218 `3bad2a4`. The focus remains performance recovery. This revision does not claim a fix for the severe slowdown reported in the user's retail gameplay recording.

## Changes
- Replace per-slot reservation of external 68000 DMA, internal Copy and Fill, and display-mode retiming with exact rank selection in the existing modeled scanline calendar. Whole frames and scanlines can be skipped during reservation; actual memory accesses still commit individually at their unchanged deadlines. Includes the existing blanking refresh-loss distribution. No virtual CPU budget, transfer bandwidth, original instruction, or interrupt behavior is intentionally altered.
- Record the last complete original main-loop pass's elapsed CPU cycles, virtual bus-wait cycles, and translated instruction steps, regardless of whether the optional frame stabilizer is enabled. `ZT_RENDER_PROFILE=1` prints these counters. They are deltas from successive original loop heads, not host wall-clock measurements.
- No changes to Smooth Presentation, AI, automap, animated textures, or high-resolution rendering in this revision.

## Validation
- GCC and Clang: 9,216 differential burst endpoint comparisons each, including zero-length requests, up to 131,072 slots, all 32 combinations of H32/H40, display, visible height, origin, and refresh-loss settings. Both ASan/UBSan runs completed successfully.
- Reservation-only benchmark for 240 x 2,560-word VRAM transfers: GCC 20.190 ms -> 0.016 ms, Clang 17.411 ms -> 0.025 ms in the initial run. These extremely small timings are not end-to-end speedups.
- Complete DMA benchmark, five alternating runs per compiler after compilation: median GCC 42.771 ms -> 21.784 ms (1.96x); Clang 36.211 ms -> 18.679 ms (1.94x). Both revisions commit 614,400 words with identical VRAM hash `60b76f85` and total modeled transfer duration 20,597,040 master clocks.
- ROM-independent sweep: 85 targets, 221 lines containing PASS, overlapping coverage; exit 0. New gameplay-pass accounting tests pass under both compilers even when stabilizer is off. Existing DMA, FIFO, VBlank, timing, audio, presentation, actor, and window-resolution fixtures pass. Both freshly linked optimized executables identify as R219. Unchanged previously optimized generated objects reused.
- Original 59 C files and three generated game/view/Z80 translation source files unchanged.

## Limitations and next step
No retail ROM loaded or bundled. The full-transfer benchmark saves roughly 0.07–0.09 ms per tested transfer; this does not explain the reported one-second stalls. No measured retail-game FPS or visual improvement is claimed. The current virtual DMA deadlines are preserved, not independently hardware-validated. The most useful next investigation is a live profile distinguishing actual original pass cycles, bus waits, steps, host CPU and host wall time. Run `ZT_RENDER_PROFILE=1 ./zt_pc 2>zt_render_profile.log` for several seconds of movement, ideally with the enhancements separately on/off. Window-Resolution 3D and independent AI cadence remain incomplete.
