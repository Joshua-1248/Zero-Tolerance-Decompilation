# RE #17 R482 — native-lane wall texel reuse

Parent: released R481. Host edits only: `src/native_window3d_r176.c`, `src/main.c`. No changes to original gameplay or generated native source (64 original/generated files verified byte-identical against R481 zip). Retail ROM SHA-256 verified; ROM not distributed.

Within each projected column and native row, cache the last integer texture row and its final shade/stripe color index. Sentinel 16 preserves rejected base textures; index zero still follows the original transparent/lower-layer path. Reset cache at each native lane. Every output pixel still evaluates the unchanged vertical projection, ownership eligibility, transparency and palette checks; exact counters retained. The optimization is worker-local, shared by serial and parallel renderers; no new threads, scheduling changes or approximate projection arithmetic.

## Measurements and validation

Same test workload compiled with the unchanged R481 renderer (snapshot in verification/r482) and R482. Sequential runs, not concurrent. Mean isolated wall pass over 192 normal cases:

| Compiler | R481 serial | R482 serial | R481 parallel-enabled | R482 parallel-enabled |
|---|---:|---:|---:|---:|
| GCC | 3.525 ms | 2.899 ms | 2.744 ms | 2.209 ms |
| Clang | 3.176 ms | 2.853 ms | 2.723 ms | 2.111 ms |

Parallel-enabled timings include small serial-fallback cases. No controlled physical FPS measurement. Independent R480 loop retained as oracle: per compiler, 48 retail frames across three regions, four stripe modes and two resolutions; 98,914,944 normal pixels compared against both new serial and parallel outputs, plus 35,389,440 pixels in 192 missing/mismatched metadata tests (parallel-enabled). Exact statistics and row padding; 96 helper dispatches. Existing complete MP overlay regression exercises 1–4 human views, one-human plus bot, movement, cache, all three regions and worker dispatch. See logs for exact results.

GCC and Clang production binaries freshly linked with recompiled renderer, frontend and revision entry point; unchanged R481 cached objects reused, not a clean full rebuild. Both report R482. Build verification script uses the R481 production command and cached objects from the working environment; on an extracted source-only release first use `make all` to regenerate original objects. Original R481 renderer snapshot included for independent comparison. Physical fullscreen/VSync, live X11, graphical corruption and edited HD world threading were not independently retested in R482. No changes to the original renderer's threading threshold or HD mode policy.
