# Zero Tolerance RE5 — R122 recovery-branch sweep (2026-11-16)

## Provenance and scope

The later R118–R121 native worktrees were **not** available in this runtime. The surviving native source is the R100 ZIP, supplemented by the original R91 archive (129 native-style C modules and 129 original headers). This is **not** a validated full sweep of R121.

The retail 2 MiB ROM was reconstructed temporarily from the recovered byte-exact assembly **only for local testing**, verified by SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`, and removed after the checks. The ROM is not distributed.

## Native recovery fixes (host files only)

- `tests/verify_native.py`: corrupted-ROM test uses `tempfile.TemporaryDirectory` rather than writing alongside the user's real ROM.
- `src/gui_x11.c`: register and respect X11 `WM_DELETE_WINDOW`; avoid destroying a window already destroyed by the server.

Original R91 C/header modules were not edited.

## Verified

- Clean GCC+Clang builds of R100 native host: PASS.
- Both native binaries: 48/48 ROM-backed level-grid byte comparisons, High Rise spawn, reject wrong SHA-256: PASS.
- X11 `WM_DELETE_WINDOW` via an actual X11 client message under Xvfb: both native binaries exit: PASS.
- 129 original R91 C modules: strict `-std=c11 -Wall -Wextra -Werror -pedantic -fsyntax-only` with both GCC/Clang: PASS (258 translation-unit compiler checks).
- R91 legacy `make test`: PASS.
- Direct R91 R16–R23 sound test executables: PASS, including 162 exact-ROM sound descriptors.
- Direct R91 R31 and R32 raster/marker test executables: PASS.
- GCC and Clang ASan/UBSan original-code tests: sound-command stream, R31 sprite columns and R32 marker wrappers: PASS (6 tests).
- R100 source comparison: all 11 copied original files match R91 exactly; R91 C/H total=258.

## Historical test caveat

The newer R91 tree fails some older R16–R18 strict progress/annotation count scripts, because they assert historic total instruction counts from frozen earlier revisions (examples: 33551 current vs 2542+118 expectation). The executable C routines and ROM-backed command tests pass. Do not misreport those historic-progress checks as a comprehensive pass.

## Unverified / not yet functional

Missing R118–R121 native code cannot be validated. The R100 executable is **not playable**. Complete first-person renderer, live enemies/weapon damage, original YM2612/PSG music and SFX orchestration, live full game loop, and the 22 legitimately unobserved indirect-call sites remain outside these verified native tests.
