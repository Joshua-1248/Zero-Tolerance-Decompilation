# R100 validation results — 2026-11-15

Original retail ROM SHA-256: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`

Environment: Linux x86_64, GCC 14.2.0, Clang 17.0.0; libcrypto, optional X11 compiled.

- GCC built `build/zt_pc` with `-std=c11 -Wall -Wextra -Werror -pedantic -O2` and all five unchanged recovered modules (in `libzt_recovered_gcc.a`).
- Clang built `build/zt_pc_clang` with same warning strictness, plus `libzt_recovered_clang.a`.
- GCC: **PASS** 48 of 48 original map reproductions, valid original starting cell, and wrong-ROM rejection.
- Clang: **PASS** 48 of 48 original map reproductions, valid original starting cell, and wrong-ROM rejection.
- All three world source blocks checked at each of 16 level slots; every resulting 1,024-byte grid compared to the original ROM **in the test harness**, independently of output C source.
- R98 independent 32x32 High Rise first-floor map confirmed: native `--world 1 --level 0 --dump-grid` matches every row.
- ROM staging is 22,800 bytes for each reported level. Unimplemented bus read/write counts are zero during these isolated tests.
- X11 GUI compiled but not executed in this headless environment. It is a diagnostic map viewer only.
- No new **genuine, naturally executed** traces of the 22 indirect sites or rooftop sniper are claimed.
- No claim of playable status, all-world gameplay fidelity, sound, or completed decompilation.

R91 was the latest **recoverable full source archive** available in the conversation's Library; later R97 digest and R98 analysis existed without the corresponding later complete source ZIP. The R91 archive is bundled unchanged for continuity.
