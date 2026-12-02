# Zero Tolerance RE #9 — R215: asynchronous optional scratch rendering

Parent R214 (`d7742a7`). Performance recovery remains the priority. No retail ROM was available in this work session; no live FPS or gameplay parity claim is made.

## Implementation

- The X11 game presentation path now submits the optional scratch renderer to a single persistent pthread worker. It only receives a private copy of the selected render snapshot, associated raster and texture-clock inputs. The only shared game resource is the read-only cartridge data. No live CPU, RAM, VDP I/O, X11 or audio calls are made by that worker.
- The GUI uses trylock and submits at most one outstanding job, without a queue. Scratch work has a 25 ms cooperative deadline and the existing instruction limit. A failed job for the current scene is retried only after four VBlanks. Ready results must match the scene serial, visual texture key, cadence generation, level, trace requirement and smooth setting. A result for an older camera pose within that same scene can be used while the next pose is computed. This trades some interpolation precision for reduced synchronous latency.
- The live composition path permits cache hits only; it cannot run a synchronous scratch render if the worker is busy, late or fails. The exact original VDP image is used when no compatible cache exists. Ownership/palette composition and hashing for the experimental high-resolution overlay are skipped when no usable trace exists. The map presentation path is still applied as before.
- Shutdown joins the worker before releasing the live game/ROM lifetime. The original game still advances through its existing synchronous VBlank handoff. No change to the 15 Hz automap, 10 Hz AI scheduler or 15 Hz visual texture cadence. Their existing independence limitations remain.

## Verification

`make -j5 all $(cat R215_REGRESSION_TARGETS.txt)` completed with exit 0 (79 targets, 195 PASS log entries, overlapping coverage). Final GUI edits rebuilt both Linux executables. The strengthened worker test passed separately on GCC and Clang and under ASan/UBSan on both compilers. Tests deliberately block a fixture renderer until the main thread releases it, verify nonblocking polling, copied RAM isolation, cache-only composition, rejected stale results, DMA/level/generation and trace-mode checks, timeout/cooldown, and worker shutdown. This uses a stub original renderer, not retail ROM gameplay. Busy-worker poll about 0.001 ms in the optimized fixture; not a whole-game benchmark.

Both freshly linked executables identify R215. Original optimized game/Z80 objects reused from the unchanged R212 sources; host modules freshly compiled. All 59 tracked original_c files and the three original generated game/view/Z80 translation modules unchanged relative to R214.

## Remaining limitations

Scratch work no longer blocks on its completion in the GUI, but the worker can compete for CPU resources. The original gameplay handoff, exact VDP compose, scaling, high-resolution overlay and X11 submission remain synchronous. The cooperative deadline is not a hard real-time cancellation mechanism. A late result may temporarily fall back to the native view, or render an earlier interpolated pose within the same snapshot. Independent geometry, silhouettes, floor/ceiling/sky are still incomplete. No live gameplay FPS verification, ROM-based rendering comparison, or claim that the user's severe slowdown has been eliminated. Live `ZT_RENDER_PROFILE=1 ./zt_pc 2>zt_render_profile.log` remains useful to distinguish gameplay, scratch, overlay and display submission costs. Scratch counts in the profile now refer to completed jobs observed by the GUI, not synchronous execution time. Next: separate or bound the remaining scaled composition and X11 upload path; investigate original-pass and virtual bus-wait timing if the live profile identifies gameplay itself as slow.
