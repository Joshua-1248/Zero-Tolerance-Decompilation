# Zero Tolerance RE #19 R541 — first live BZT view and automap

Baseline: recovered R540 from RE #18 (newer than the supplied R539). July 3 MiB prototype only. The retail original-C tree and shared generated engine were not edited. Shared native view, wall-span setup, raster leaves, automap markers and DMA functions remain authoritative; no second engine or guest interpreter is introduced.

## Changes

- Resume original `$1744 -> $C08C` view call from the first motion tick. Cold start and live frame share the same renderer control path.
- Preserve the original `$D520` transfer-flag test and signed column-64 branch. Left spans proceed while the second DMA half is pending. A right-half span suspends at `$D52E`; the ray and trace are retained and the next VBlank transfers the second half before resuming after clipping. Do not restart the ray or consume a second gameplay input.
- Retain the adaptive ray stride (1 or 8); original column limit permits 129 or 17 ray returns respectively. Complete the backdrop and empty-actor return to `$174A`.
- Reuse the original `$F216` automap centre, cell and draw adapters. Preserve `$F282` wait if reached before second transfer. Reuse the common player-marker routine including the three optional projected markers, with bounded stack scratch and queue-capacity checks. Complete the empty-actor marker tail to `$1750`.
- X11 advances both new wait phases using the existing host loop. Audio and F12 option handling remain shared.

## Verified

Both freshly built GCC and Clang production executables report R541. On each compiler, 55 first-frame cases across all five characters pass: 45 reach `$1750`, 10 vertical movement cases intentionally stop at `$1744`. Five of the 45 use 129 ray returns; forty use 17. All 45 resume from `$D52E`, transfer the second DMA half, draw 100 automap cells and retain the first input sample. 30 displacements, 20 turns and 38 existing unsupported-state checks pass per compiler. Both audio and host options suites pass. This is ROM-backed native integration and opcode audit, not an independent full-system differential execution trace.

## Limits

The displayed viewport is still frozen at a verified boundary, NOT a recurring playable BZT loop. The next unresolved call is `$1750 -> $F838` (HUD), then `$1756 -> $F816`, `$175C -> $AEFA`, `$1762 -> $1498A`. Full sprite/DMA queue servicing, recurring VBlank and actor/weapon simulation, nonempty actor paths, scaled vertical spans, map-window recentering, and broader collision and campaign paths remain unfinished. The `$F282`-first alternative is implemented but not reached by these 45 input cases. Ten jump/crouch cases stop before starting the unsupported scaled renderer. Timing uses the existing functional VBlank model, not a cycle-exact interrupt reconstruction. June/other prototypes and retail gameplay were not regression-playtested this sweep; retail original sources are unchanged. No ROM images distributed.

Logs: `verification/r541/final-{gcc,clang}.log`, `rom-audit.log`, `layout.log`, `source-integrity.txt`, `production-sha256.txt`. Earlier R540 tests still record historical boundaries; use the new R541 copies for this revision. Build from the original Makefile or the focused R541 build script after rebuilding the generated engine object prerequisites.

Additional regressions: all five cold-start equipment/graphics paths pass on both compilers, including original raster hash, depth-column coverage, automap, palette, and two original VBlank transfers. Each live neutral tick transfers all 10,240 bytes of the preceding raster exactly to VRAM. Existing real X11 F12 integration test under Xvfb passes menu, Options, character selection and frozen campaign view on both compilers; ALSA hardware was unavailable (PCM verified separately) and the Xlib test reports a harmless BadWindow on exit after the application closes. No physical GPU/audio device or interactive retail playthrough was tested. See `cold-{gcc,clang}.log` and `f12-{gcc,clang}.log`.

Focused reproduction (from the source root, with private ROMs):

```sh
make -j3 build/r399_native_cpu_gcc.o build/r399_native_cpu_clang.o build/gcc_native_view_r158_gen.o build/clang_native_view_r158_gen.o build/gcc_native_z80_r164_gen.o build/clang_native_z80_r164_gen.o build/libzt_recovered_gcc.a build/libzt_recovered_clang.a
export BZT_3M='/path/to/Beyond Zero Tolerance (Prototype).bin'
python3 verification/r541/build_all.py gcc test_r541_bzt_motion test_r541_bzt_host_options test_r541_bzt_audio test_r541_beyond_cold
python3 verification/r541/build_all.py clang test_r541_bzt_motion test_r541_bzt_host_options test_r541_bzt_audio test_r541_beyond_cold
make check-bzt-layout
```
