# R434 — actor-triggered native effects

Includes fresh `zt_pc` (GCC) and `zt_pc_clang` (Clang), Linux x86-64. Verify with `--version` (R434). Supply your own exact original retail 2 MiB ROM. Build: `make -j4 gcc clang`. New regression: `make build/test_r434_actor_effect_gcc build/test_r434_actor_effect_clang`; run each with the path to the exact retail ROM. See `R434_STATUS.md`, `R434_BINARY_SHA256.txt` and `verification/r434/`. This is an intermediate migration, not a unified gameplay coordinator or finished multiplayer port.
