# Zero Tolerance RE #9 — R216: direct scaling and bounded X11 dirty-region uploads

Parent R215 (`94ecc4c`). Performance recovery remains the priority. No retail ROM was available for end-to-end testing. This is a host-presentation optimization, not a new high-resolution geometry implementation.

## Changes

- On a compatible 32-bit XRGB X11 visual, the live gameplay window scaler now maps the 320x224 composed frame directly into the fitted window. This is mathematically identical to the previous 320x224 -> 640x448 -> fitted window nearest-neighbor process. The menu still uses its native-size offscreen overlay. The legacy scaling path remains for other visuals and frontend presentation.
- The X11 uploader keeps the last submitted window image and compares rows, then submits one bounding rectangle containing all changed pixels. Identical frames are skipped. Expose, resize, dirty UI transitions, allocation failure or an incompatible pixel format cause a full repaint. Cache lifetime is owned by the GUI and freed on both frontend shutdown paths. X11 calls remain on the GUI thread.
- Added upload payload and identical-skip counts to `ZT_RENDER_PROFILE=1` output. Existing game, scratch, compose, scale, overlay and upload wall-clock timings remain available. The counts are submitted pixels, not measured X11 transport bytes or overall FPS.
- No changes to original CPU, DMA, game logic, AI scheduler, texture cadence, map cadence, or scratch-worker design.

## Verification

- `make -j5 all test-r216 test-r216-x11 $(cat R215_REGRESSION_TARGETS.txt)` exit 0: 81 requested regression targets, 199 PASS log entries (overlapping coverage). Both freshly linked executables report R216.
- GCC and Clang direct-scaler tests each compare 8,809,284 pixel/padding words with the previous two-stage scaler across nine window sizes, including 1x1, 913x639, 1648x880 and 2560x1440. Dirty rectangle and padded-row checks pass. Both compiler ASan/UBSan runs of the scaler test pass.
- The actual GUI upload function was tested on Xvfb with each compiler: 1648x880 full image = 1,450,240 pixels; a 1000x300 changed region submits 300,000 pixels (79.31% reduction in pixel payload); identical repeated image submits zero pixels. Full readback comparisons match after partial upload and after forced full repaint. This is a controlled X11 test, not retail gameplay.
- Original tracked C sources and generated translation modules unchanged from R215. Previously optimized unchanged generated objects were reused; host code and both executables were rebuilt. No ROM bundled.

## Remaining limitations

The dirty rectangle scan consumes some CPU/memory bandwidth; frames with widespread changes can still require a full X11 upload. X11 submission, exact VDP composition, high-resolution overlay generation and the original VBlank gameplay handoff remain synchronous. This does not claim to have eliminated the slowdown in the recorded gameplay. Window-Resolution 3D remains dependent on native-resolution visibility and has no new geometry in this revision. The existing 15 Hz automap/texture visual clocks and partial 10 Hz enemy AI scheduler are unchanged. Live ROM testing and profiling remain necessary. Next: isolate the original game handoff's cost from GUI work and move the expensive high-resolution composition off the gameplay-critical path.
