# Zero Tolerance RE #9 R218 — game-thread sprite status and profiling

Parent R217 `ed1c932`. Focus on gameplay-side CPU work and locating the severe reported slowdown. This does not claim the retail slowdown is fixed.

## Changes

- Mode-5 sprite scanlines generated only for hardware status previously built two complete arrays of palette and priority data. The shared sprite-line routine now supports a status-only occupancy bitset, avoiding color/priority stores. Once collision is latched, texture sampling can be skipped until a CPU status read clears it. Per-sprite fetch budgets, overflow, links, clipping, X=0 mask carry, interlace and status read-clear retain the same modeled rules. Host RGB composition uses the same helper with full output arrays; clipped pixels count against the fetch budget without being sampled.
- The playable adapter avoids redundant calls to sprite scanning when the current raster line has already been processed.
- Opt-in `ZT_RENDER_PROFILE=1` prints cumulative game-thread CPU time between handoffs, explicit sprite-scan time and call count, audio VBlank CPU time, inclusive virtual bus-wait CPU time, last main-loop pass span in VBlanks, and the stabilizer's last observed pass cycles (only meaningful when the optional stabilizer is enabled). The CPU timer excludes condition-variable sleeping and scheduling descheduling. Bus-wait numbers overlap sprite and audio timings and can include a partial interval before the next handoff; do not sum the categories. Profile calls have overhead when enabled; clocks are not sampled by these counters otherwise.

## Tests

- Baseline R217 and new status scan match the deterministic digest `c183370242ebe098` across 37,120 scanlines with mid-frame pattern edits, SAT cache variants, H32/H40, IM2, display changes and status reads. GCC and Clang independently match. The existing R214 96-scene RGB/owner/palette/status digest remains `0d6e138a809ac135`.
- New test `make test-r218` asserts reference digest. Sequential 1200-frame benchmarks saved in R218_PERFORMANCE_LOG.txt; dense status cost falls from 0.277 to 0.070 ms/frame GCC and 0.305 to 0.093 ms/frame Clang. These are sub-millisecond savings, not an explanation for the recorded 1–2 FPS updates.
- `make test-r218-profile` enables instrumentation in the existing threaded FIFO-full fixtures; audio on/off, Fill and Copy, seven or fourteen virtual frame handoffs, counters and original timing assertions pass under both compilers.
- Full `make -j5 all $(cat R218_REGRESSION_TARGETS.txt)` run in two parts (83 regression targets plus profile target). 197 PASS entries in the base sweep and 10 further PASS entries in the profile run, overlapping coverage. Both runs exit 0. ASan/UBSan status differential passes GCC and Clang. Both newly linked executables report R218; existing unchanged optimized generated objects reused. Original 59 C files and three generated game/view/Z80 source modules unchanged.

## Limits / next

The original gameplay handoff is still synchronous; no changes to virtual timing, original AI, automap, texture cadence or independent high-resolution geometry in R218. No retail ROM was loaded or bundled. Without a live profile or retail gameplay, cannot determine whether wall-clock CPU execution, virtual frame count per original pass, audio, or another path causes the recorded stalls. Run `ZT_RENDER_PROFILE=1 ./zt_pc 2>zt_render_profile.log` for several seconds of movement; compare Smooth Presentation and Window-Resolution 3D individually on/off. The new CPU counters plus prior host wall time and bus-wait cycle counters distinguish slow host processing from deliberate modeled delays. This should be the next investigation before adjusting original timing or adding new rendering features.
