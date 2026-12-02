# Zero Tolerance RE #9 — R228 persistent enhanced viewport
Parent: R227 `1bc21d6`.

## User-reported symptom
Window-Resolution 3D on R226 occasionally displays visibly finer walls for one frame after pause/unpause, then reverts to the original low-resolution first-person raster. The target is the wide first-person viewport only, not the surrounding HUD. Earlier gameplay slowdown has been reported resolved.

## Changes
- `zt_r220_source_snapshot` permits a completed private renderer snapshot through active VDP DMA only when the verified playfield tile layout remains present. Completed snapshots can survive long original gameplay passes (fallback source age bounded below 90 VBlanks and the existing gameplay/level/cadence guards). The previous six-VBlank source limit was shorter than some original gameplay passes.
- `r221_present_owned` permits an already accepted asynchronous raster to be composed on a private VDP copy during DMA. The legacy strict path, exact mode, and live DMA/VRAM state are unchanged. Automap composition remains guarded during DMA as before.
- The overlay job's issue time now reflects its own submission rather than the scratch renderer's older origin time.
- An exactly revalidated scratch or overlay cache refreshes its validity timestamp. This prevents a stationary cache from immediately expiring when motion resumes. Nonmatching complete frames retain the existing six-VBlank handoff bound; discontinuities, level/configuration changes and palette guards remain in place.
- Both worker threads remain asynchronous. No new geometry algorithm, live original renderer instrumentation, or gameplay timing changes were introduced.

## Verification
- Optimized GCC and Clang executables freshly linked, both identify as R228.
- 13 focused ROM-independent targets completed, 90 overlapping PASS log entries: R205 window, R206 segments/original, R207 actors, R208, R209, R210, R212, R214, R215, R217, R223, R224.
- Both compilers pass new worker and actual GUI compositor fixtures: private raster during DMA, a 12-VBlank source age, stationary pose revalidation, changed scene handoff, old scratch timestamp on a newly submitted viewport, alternating DMA, and resumed movement. The synthetic viewport records 131020 independently changed pixels. Original live VRAM is unchanged in the worker test.
- R227 baseline fails the private snapshot test; R227 GUI with the updated snapshot implementation fails the fresh-overlay timestamp test. Both tests pass after the respective corrections.
- Combined AddressSanitizer/UndefinedBehaviorSanitizer worker and compositor tests pass under both compilers.
- All 59 tracked original C files and all three original generated translations unchanged. No retail ROM included.

## Limitations
The user's pause/unpause observation identifies a likely presentation lifecycle problem. The defects are reproduced in controlled tests but actual cartridge-backed gameplay and the user's machine have not been retested. The existing partial high-resolution renderer still retains native fallbacks for unsupported geometry and layers. Smooth Presentation's shared cache path is improved, not guaranteed fully restored; no new independent AI/map/animation timing changes. Focused tests only; not the entire regression suite. Delayed complete frames can still be up to six VBlanks old after a nonmatching input, and source snapshots may be older during long original passes. No measured retail gameplay FPS claim.

If the issue persists, `ZT_RENDER_PROFILE=1 ./zt_pc 2>zt_render_profile.log` records actual accepted/changed pixels, snapshot/trace state and rejected jobs.
