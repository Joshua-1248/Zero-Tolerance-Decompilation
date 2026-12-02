# Zero Tolerance — RE #5 R123 recovery-branch full sweep (2026-11-16)

## Provenance and what was actually tested

This tree descends from **R100 with the R122 recovery fixes** and the authentic RE #4 R91 archive. The previous R118–R121 native worktrees are **not present**; R123 is not a release or a sweep of those missing native implementations. The executable remains a native map/level development foundation, **not a playable game**.

Original 1994 retail ROM SHA-256:
`02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.
The temporary 2 MiB ROM reconstructed from R91's byte-exact data baseline was verified with SHA-256 for local tests, then removed. No ROM is distributed. The original game RAM/ROM representation in the recovered code is not a full game reimplementation.

## R123 host fixes

1. **Atomic ROM replacement:** `zt_port_load_rom` verifies size, bytes and SHA-256 *before* releasing any existing validated ROM. A malformed or missing replacement cannot erase the previous ROM, level, RAM or bus state. Successful reload invalidates all previous level-derived state and resets the bus bindings.
2. **Idempotent cleanup:** `zt_port_free` now zeroes the host object (including bus function pointers and old map metadata) after freeing the ROM. Caller must zero-initialize a new object before its first load.
3. **Atomic level initialization:** `zt_port_load_level` stages the recovered R4/R6 routines on independent RAM. It publishes their results only after successful level copy, layout, spawn and map bounds checks; failure leaves the previous active level intact.
4. **Regression coverage:** `tests/test_port_lifecycle.c` checks incorrect/missing ROM reloads, repeated valid ROM loads, all 48 level transitions, invalid selectors, interrupted level copy, bus-pointer ownership and repeated cleanup. `tests/run_lifecycle.py` creates only a temporary invalid copy and removes it automatically. `make test ROM=/path/to/user/ROM` now includes these lifecycle tests for **both GCC and Clang**.

## Validation completed

- GCC native executable and Clang native executable: clean rebuild PASS.
- Native `make test`: 48/48 exact retail ROM maps for each compiler, rooftop start, wrong-ROM SHA rejection, plus new lifecycle tests PASS.
- GCC and Clang AddressSanitizer/UndefinedBehaviorSanitizer on lifecycle tests: PASS.
- Original R91 `make test`: PASS.
- 17 direct R91 original audio and rendering unit suites: PASS (note: tests of isolated routines, not audible/playable game).
- All 129 original R91 C modules: `-std=c11 -Wall -Wextra -Werror -pedantic -fsyntax-only` with GCC AND Clang: PASS.
- All 258 R91 original C/header source files: byte-for-byte match against the original R91 ZIP.
- 11 original files copied into the R100 port: SHA-256 match to R91, untouched.
- X11 `WM_DELETE_WINDOW`: both native binaries exit normally when sent an actual client message under Xvfb.
- R96 remaining-22-site watchlist checked against 40 historical original-ROM indirect-edge log files (7,955,372 records): zero hits. *Not evidence of unreachability*; the recorded scenarios are incomplete.

## Scope limits / known failures

- The legacy R16–R18 strict **historical annotation-count** scripts still require a frozen older source snapshot; previous R122 audit observed their version-count mismatch. The corresponding 17 executable audio/rendering tests passed here.
- Complete first-person world rendering, live actor AI, weapon damage, full 68000/Z80 game scheduling and in-game YM2612/PSG playback remain missing from the available native tree.
- Successful ROM-backed *subset* tests are not a claim of playable parity, hardware timing parity, or verified R118–R121 implementations.
- The user does not want a partial download; no ZIP or ROM has been created for distribution.
