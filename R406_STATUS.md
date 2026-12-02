# RE #15 R406 — reachable bot goals

Baseline: the later R405 SHARED_HOST source archive, not the earlier corrective sweep. R405 binaries are intentionally excluded from this source-only checkpoint. No changes to reconstructed or generated original sources.

## Changes
- Build a deterministic cardinal first-hop reachability field once per bot command. Reuse it for hostile and co-op human selection and navigation.
- Do not let a nearer unreachable enemy or Deathmatch peer suppress a reachable target. Permit unreachable targets when native line-of-sight and current weapon/range permit an attack. If no eligible hostile exists, follow a reachable living same-floor human in co-op. No friendly fire added.
- Preserve original distance, native direction table, movement/fire command path and R405 spawn policy. No new separate multiplayer executable or server.

## Verification
- `make test-r406-bot-goals`: GCC and Clang pass eight command assertions. Uses actual command implementation and native distance helper with synthetic ROM table/map and mocked sight/effects; not a retail runtime test.
- `make test-r370-multiplayer`: GCC and Clang pass existing host foundation suite.
- Clang ASan/UBSan targeted fixture passes.
- All 59 original_c files match R405 byte-for-byte; only three multiplayer files and Makefile changed among original archive entries before status/README changes.
- Retail ROM not available to this session. Full integrated GCC/Clang executables not rebuilt in this checkpoint. Previous R405 verification logs are historical, not R406 gameplay evidence.

## Next
Door interaction, stuck recovery, exploration, multi-floor co-op following and independent map transitions remain unfinished. Live inventory conversion and remaining enhancement parity still need work. Rebuild full host with `make -j3 build/zt_pc build/zt_pc_clang`; use private verified ROM for `build/test_r405_bot_spawn_gcc` and `_clang` (build targets first). Retest all three retail starting maps and integrated host UI before a playable release.
