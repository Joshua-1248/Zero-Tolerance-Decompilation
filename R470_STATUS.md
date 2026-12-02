# R470 — Native gradient preparation and matched-scene rendering audit
Baseline: R469. Original commercial ROM excluded. Production changes: src/native_present_r158.c, revision labels in src/main.c and src/gui_x11.c.

The original main-loop calls $D49A at $16C8 before rendering with $B9A6. The scratch renderer replaced the pitch but did not regenerate the original floor/ceiling gradients when the cached pitch differed. Multiplayer's environment prepass already runs this operation. R470 uses the recovered $D49A routine on isolated render RAM with a separate CPU context; no gameplay RAM, snapshot registers or protected generated sources are changed. Reduced-module historical harnesses lacking the full dispatcher retain their legacy path. The production binaries include the full dispatcher.

## Tests (matching retail ROM)
- Live single-player vs multiplayer: 72 original displayed scenes (24 per region), matching player/world state, no additional remote actors. Zero raster-byte differences (10,240 bytes per case); zero RGB differences where VDP ownership matched, and matching CRAM.
- Alternate camera pitches -12, -6, +6, +12: R469 had 264 mismatched cases out of 288 under GCC. R470: zero mismatches in 288 cases per compiler.
- Full-direction sweeps: 288 poses per compiler across nine frozen retail scenes (32 angles spaced 16 native units apart), zero raster differences.
- Shared production compositor: exact code extracted from gui_x11.c; independently captured SP and MP raster/actor/wall traces, identical MP VDP color and ownership data supplied to both. 72 comparisons per compiler, 23,168,304 host pixels, zero differences; 3,029,860 changed samples in the enhanced path, proving it was exercised. Window dimensions 1280x896 and 1257x879, geometry with and without stripe/gradient options. No replacement artwork used. Not an independent comparison of final physical X11 display output.
- Rebuilt R469 parity harness: 240 split-screen frame comparisons (34,406,400 native RGB pixels), 480 marker checks, 384 interpolated/displaced headings per compiler; no discrepancies or gameplay RAM mutation.
- Production GCC and Clang rebuilt and version-checked; unchanged native objects reused from R469. 62 protected hashes pass. Test compilation initially needed missing header-only helpers included; corrected. Final rotation test invocation initially selected the older executable; corrected and both final executables returned 0.

## Limitations
The screenshot corruption itself has not been reproduced. The corrected pitch problem affected the SP scratch comparison/reference path; it is not established as the source of the reported MP corruption. No multiplayer gameplay, scheduler, or X11 presentation behavior changed beyond the shared scratch preparation. No fresh physical display, live frontend, replacement texture, enemy or pickup regression in this revision. Direct comparisons freeze world state and do not establish parity during all live actor/door/texture transitions. The test fixtures alter view angles and pitch only, not gameplay. Native image comparisons do not verify the original hardware display. Further diagnosis should identify the exact video settings and distinguish native viewport from Window Resolution 3D, Smooth Presentation, stripe removal and replacement artwork.

ROM SHA256: 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb.
