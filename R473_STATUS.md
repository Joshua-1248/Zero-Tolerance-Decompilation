# R473 — foreground-safe multiplayer vertical striping
Baseline R472. Corrects a verified presentation defect without changing gameplay, actor simulation, original game sources or generated native routines.

## Changes
- `src/native_destripe_r265.h`: VDP ownership mask marks UINT16_MAX (foreground/unowned) pixels at native and scaled output coordinates, preserving the existing actor/gradient mask.
- `new/multiplayer/zt_mp_hud.c`: request the native actor trace for standalone Remove Vertical Striping and use both actor and VDP ownership masks; skip that filter if no valid trace is available.
- `src/gui_x11.c`: apply the ownership mask in the shared enhanced viewport compositor. `src/main.c` and GUI report R473.

## Retail regression (GCC and Clang, each)
72 moving/turning/firing multiplayer frames, one human plus one bot, all three environments, native and projected sizes (960x672 and 1257x879), interpolated presentation, invincibility for stable routes. The test exercises the previous filtering algorithm directly on the same source frames, not a complete R472 executable A/B. Native: 25,563 unowned pixels tested, 2,027 modified by legacy standalone filter, zero modified by corrected path. Scaled RGB filter: 308,022 unowned pixels, 50,761 modified by legacy filter with actor mask only, zero modified by corrected path. Geometry-enabled path: 308,022 protected output pixels unchanged, 8,188,124 wall replacements. Native filter still changes 364,393 eligible pixels. Disabling the filter yields 1,474,560 identical native viewport pixels and no actor trace requested by this option. All results identical for both compilers.

Production GCC and Clang builds pass, reusing unchanged native objects. R472 X11 capture smoke test passes with both R473 binaries at 1648x895 in Xvfb, using R472 disk replay reader (capture format unchanged), normal partial upload with GCC and forced full upload with Clang. Two consecutive in-process matches, input, F12, resize, and clean exit. Two actual captured viewer scenes per build replayed exactly; submitted and X11 server images identical. 62 protected original/generated files unchanged. Build and test logs in verification/r473. Test commands use generated native build objects and host-specific paths; adapt locally. Generate compositor extract with `python tests/extract_r470_compositor.py` before compiling the regression.

## Limitations
The wall distortion in the user's original screenshot has not been conclusively reproduced or attributed to the filter. This revision fixes a separate confirmed foreground-filtering defect, not proven wholesale graphical corruption. The standalone multiplayer stripe filter now needs tracing, with additional CPU cost not benchmarked here. Physical GPU output, full campaign playthrough, enemy/pickup regressions and edited HD replacement artwork were not tested in this sweep. Existing capture facility remains available. No ROM included.
