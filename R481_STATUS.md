# RE #17 R481 — parallel wall rendering within one multiplayer viewport

Reconstructed from the uploaded R480 complete source archive; the prior R481 archive was not recovered. Both production executables were built from source in this session, with GCC and Clang, including newly generated original-code objects. The 62 previously protected files and two additional generated headers match the R480 archive byte-for-byte.

## Implementation

- Extract the exact R480 high-resolution wall pixel loop into a range worker. Preparation, palette proof, wall-run construction, output clearing and sample coordinates remain serial and unchanged. Worker and caller write non-overlapping column ranges, use read-only snapshot data and accumulate separate statistics, then join at a condition-variable barrier before edges, actors or other compositor passes.
- One persistent additional helper for the entire process, shared across all multiplayer viewport jobs. A nonblocking reservation avoids nested worker proliferation; contending callers render serially. The split is near half width, rounded to 16 pixels. The helper is eligible at width >=128 and area >=200,000 pixels. Creation failure falls back to serial; process shutdown joins the worker.
- The multiplayer compositor opts in on cold geometry jobs, including one human plus bots. Existing secondary-view parallelism is retained. ZT_MP_SERIAL=1 disables both levels of MP composition threading for A/B comparisons. Edited HD world mode remains excluded from parallel execution; original single-player path remains unchanged. This is wall-overlay threading, not parallel native scene generation or complete simulation decoupling.
- Production modifications: src/native_window3d_r176.c, src/native_window3d_r176.h, src/gui_x11.c, src/main.c. No gameplay code, original source, licensing or asset modifications.

## Verification (retail ROM supplied privately; not packaged)

ROM SHA-256: 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb.

- Exact independent R480 loop oracle: each compiler compared 48 retail frames across all three regions, four wall/stripe modes, two sizes (960x672 and 2057x1440), 98,914,944 normal pixels plus 35,389,440 pixels in 192 missing/mismatched metadata cases. All pixels, padding and statistics matched; 96 actual helper dispatches. Smaller cases deliberately use serial fallback. Mean wall case GCC 3.419 -> 2.606 ms; Clang 3.838 -> 2.981 ms. These are isolated mixed-size wall measurements, not FPS.
- Exact complete MP compositor serial/parallel test: per compiler 96 cold batches, 480 viewer comparisons, 240 cache hits, 144 secondary-view worker jobs, 99,434,568 exact destination pixels; 24 single-view helper jobs, 80 total helper jobs GCC / 83 Clang. Includes one-human/one-bot and 2–4-human matches in all three regions, co-op and deathmatch, checkerboarding/striping toggled, moving poses. All counters matched. Cold batch mean GCC 11.652 -> 8.457 ms, Clang 11.797 -> 7.569 ms. This compares all MP threading enabled against all MP threading disabled; it does not isolate the new helper alone.
- Actual X11 production smoke test at 2560x1440 on virtual display: both builds passed one-human/one-bot match, movement, firing, exact server/submitted RGB capture, exact native scene disk replay and clean exit. Smooth Presentation, geometry, gradients, stripe and checkerboard enhancements enabled, no edited HD world. GCC 68 recompositions: native 8.554 ms, present 20.593 ms, compose batch 10.532 ms; Clang 74: 8.621, 18.402, 9.126 ms. Tests ran concurrently on virtual display; not physical fullscreen FPS or controlled R480-vs-R481 live performance comparison.
- Initial wall test link had duplicated mode object (included by test); corrected and both final tests linked and passed. All logs and test source retained.

## Remaining limits

Physical display/VSync FPS, long-duration play, race-detector testing, full original-engine fidelity, previous graphical corruption and edited-world-art parallelism are not established by this revision. The shared helper bound and size threshold are implementation choices, not recovered facts about the lost R481. No ROM included.
