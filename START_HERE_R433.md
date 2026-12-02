# R433 — active native High-Rise effects

Fresh Linux GCC and Clang executables: `zt_pc`, `zt_pc_clang`. Verify with `--version` (R433). Original retail 2 MiB ROM required; not included. See `R433_STATUS.md`, `R433_BINARY_SHA256.txt` and `verification/r433/` for implementation details, tests and limitations.

Build: `make -j4 gcc clang`. Native active-effect tests: `make build/test_r433_active_effect_gcc build/test_r433_active_effect_clang`; execute each with the path to the exact retail ROM. Retail controlled render test targets: `build/test_r433_effect_render_gcc`, `build/test_r433_effect_render_clang`.

The multiplayer coordinator is still experimental; original single-player remains in place. R433 is an intermediate migration, not complete engine parity.
