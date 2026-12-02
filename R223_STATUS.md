# Zero Tolerance RE #9 R223 — continuous wall projection

Parent R222 `899b76d`. A focused renderer pass, not a claim of fully independent window-resolution geometry.

## Changes

- Interpolate height and texture position between adjacent accepted original columns only when segment identity, metatexture, pitch and offset match, and the observed differences agree within one native fixed-point unit with the original step. Discontinuities retain local half-column projection. Shading remains selected by the original column. This is a continuous approximation of the captured fixed-point anchors, not reconstructed subpixel world-space depth.
- Evaluate top/bottom extents over both half-columns and their center. For a steep edge, allow multiple background rows beyond the first or last observed wall store. Each candidate still requires correct VDP ownership, actor protection and palette provenance. Unsupported columns and foreground pixels are not reconstructed.
- Include the half-host-pixel center offset in noninteger window-fit row eligibility. This retains coverage where a sample center crosses a native row despite the source index remaining on the preceding row.
- Both asynchronous rendering workers and optimized gameplay/audio objects are unchanged. No new gameplay or independent-clock changes.

## Verification

- `test-r223`: GCC/Clang pass continuous texture anchors, separate segments, invalid columns, changed materials, discontinuous texture coordinates, multi-row projected wall edges, actor/foreground protection, and a 639x449 noninteger fit. R222 fails the new continuity and multi-row baseline assertions. See `R223_BASELINE_REPRO.txt`.
- Final `make -j5 all` and 86 ROM-independent regression targets exited 0, 241 PASS log lines (overlapping coverage). Includes original generated $CCB6 raster comparisons, existing renderer/actor tests, async worker and actual GUI compositor fixture, X11 and DMA regressions. Both binaries freshly linked against the existing optimized original objects, report R223. Focused GCC/Clang ASan/UBSan tests pass. All 59 original_c files and three generated original translation files unchanged.
- Flat wall differential benchmark at 1639x512, 662523 wall replacements: all pixels and statistics match R222. Median of three runs each: GCC R222 5.385 ms -> R223 6.530 ms; Clang R222 4.455 ms -> R223 4.444 ms. One Clang R223 run was slower (7.151 ms). The GCC synthetic overlay is ~1.15 ms slower; the work remains on the asynchronous worker. No live FPS claim. See `R223_PERFORMANCE_LOG.txt`.
- To reproduce the benchmark from an R223 git checkout with its R222 parent available: extract the parent source using `git show HEAD^:src/native_window3d_r176.c > /tmp/r222_window.c`, compile it to an object with `-O2 -std=c11 -Ioriginal_c -Isrc -ffunction-sections -fdata-sections`, rename its exported zt_* symbols with `nm -g --defined-only` and `objcopy --redefine-syms` (prefix old_), then compile `tests/bench_r223_continuity.c`, current `src/native_window3d_r176.c`, and that object with the same flags and `-Wl,--gc-sections -lm`. Run using both compilers.

## Limitations

The renderer remains hybrid. New expansion coverage is not independent depth reconstruction and cannot contract all old wall edges because the underlying floor/sky is not captured. Actor silhouettes remain partial; independent floor/ceiling, sky, weapon rendering and full scene depth still require work. Smooth Presentation is not newly fixed in this revision; 15 Hz automap, partially independent 10 Hz enemy AI and 15 Hz visual texture clock remain as in R222. The user confirmed recovered gameplay performance on R218, not R223. No retail ROM is available in this workspace, so neither actual visual fidelity nor actual frame pacing is verified. No retail ROM included.
