# Zero Tolerance RE #5 — R126 recovered native branch (2026-11-16)

**Not playable. No ROM distributed. No incomplete release packaged.**

## Actual source provenance

Working tree: copied from the local R125 recovery branch, which descends from native R100 and original reverse engineering R91. The claimed later R118–R121 native worktrees are not available and have **not** been silently merged or certified. The original R91 source directory contains 129 `.c` and 129 `.h` files, many isolated and incomplete, not a ready-to-link game engine.

## Change this session

- Imported original (byte-identical) R91 `player_corner_r12`, `player_update_r11`, and `player_update_r12` C/header sources.
- Linked the recovered R12 post-displacement four-neighbor/corner adjustment into `zt_port_step_player_slice` after the R10 input and R11 collision passes, but only when R11 returns CONTINUE, preserving the original branch sequencing.
- R12 failures abort before the native RAM transaction commits; original game C sources remain unchanged.
- Added a native synthetic solid-east-wall fixture verifying the authentic ROM shape-table-based 8.8-position clamp from fractional X 0xE1 (after movement) to 0xDF.

## Tests

- GCC and Clang native targets compile with `-Wall -Wextra -Werror -pedantic`.
- 48 original retail maps and 1,536 R10/R11/R12 native player slices pass with identical RAM digest `31489336b65f7e9e`.
- Original R91 R12 corner tests passed under both compilers, including 100,000 randomized table-oracle corner cases per compiler; standalone R10/R11/R12 composition tests passed.
- GCC/Clang ASan+UBSan native motion tests passed.
- All 17 copied original R91 C/header files are byte-identical to source.
- Retail 2 MiB source data checked against SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb` for temporary verification. Temporary ROM binary deleted.

## Incomplete

No native real-time first-person world rasterizer, actor/enemy AI, weapon-hit/damage, proper Z80 FM/PSG/DAC music and SFX scheduler, or full original 68000 game-loop sequencing. Program entry point still loads and verifies maps and offers a development GUI, *not* an actual game. The user does not want this incomplete build released. R126 is only a legitimate step toward the native engine, not a complete one-sweep port.
