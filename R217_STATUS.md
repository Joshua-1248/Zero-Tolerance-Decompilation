# Zero Tolerance RE #9 R217 — asynchronous high-resolution overlay

Parent R216 `55378cd`. Goal: remove optional high-resolution sampling from the GUI/gameplay handoff path, not alter original game logic or claim the reported retail slowdown is fixed.

## Implementation

The GUI formerly generated the wall, subpixel edge and actor overlays synchronously. A separate CPU-only worker now performs the same three functions on private copies of the trace, raster, ownership, palette, original RGB frame and CRAM. ROM is immutable and remains valid until the worker is joined at shutdown. A single outstanding job bounds the backlog; the GUI uses `pthread_mutex_trylock` and swaps completed buffer ownership without copying the high-resolution result. No X11 calls are made on the worker. Cache acceptance checks scene serial, texture tick, VDP ownership fingerprint, pose, level, cadence generation and fit size. Completed work for a changed scene is discarded. Ready work can trigger presentation even when the previous native frame was unchanged. On a cache miss the native frame is presented; there is no synchronous high-resolution fallback. Profiling reports worker completions, rejected jobs and elapsed worker time separately.

## Verification

- `make -j5 all $(cat R217_REGRESSION_TARGETS.txt)` exited 0; 82 requested ROM-independent regression targets, 195 lines starting with PASS (overlapping coverage). Both fresh linked optimized executables identify as R217. Existing unchanged optimized generated objects reused.
- The actual GUI overlay path compared all 327,680 synthetic viewport pixels against the synchronous reference, with 126,976 wall replacements, including copied-input isolation and stale scene/pose rejection. Both GCC and Clang passed. Initial controlled submission took 0.522/0.395 ms respectively; final sweep 0.498/0.584 ms. These are single synthetic submission measurements, not gameplay FPS. Worker elapsed time across three completed jobs is listed in the performance log; it includes possible scheduling delay.
- GCC and Clang ASan/UBSan tests passed. Original C and generated original-game translation files unchanged. No retail ROM loaded or bundled.

## Limitations / next

The optional renderer now has two asynchronous stages, scratch and overlay. A result can be rejected when the scene, pose or texture changes before completion; visual enhancement may therefore fall back to native resolution more often at low presentation rates or under load. The exact composition, scaling, final overlay copy, X11 upload and gameplay VBlank handoff are still synchronous. No new independent geometry or gameplay cadence changes were implemented. The prior 15 Hz automap, partial 10 Hz AI and 15 Hz visual textures remain as before. Retail ROM and live profile are required to verify the actual slowdown and enhancement coverage. Next priority: measure the gameplay handoff itself, and address asynchronous result starvation without accepting mismatched frames.
