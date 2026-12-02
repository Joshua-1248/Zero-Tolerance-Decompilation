# Zero Tolerance RE #16 R440

Read R440_STATUS.md and verification/r440/ for exact changes, tests and limitations. Fresh GCC `zt_pc` and Clang `zt_pc_clang` are at archive root. Provide your own verified retail ROM. R439 is the rollback baseline. Multiplayer remains experimental and retains a separate frame coordinator.

ROM-free focused tests: `make build/test_r440_sat_gcc build/test_r440_sat_clang`, then run each test binary. The previous R439 ground-contact test is also retained.
