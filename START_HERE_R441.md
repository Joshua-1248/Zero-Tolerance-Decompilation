# Zero Tolerance RE #16 R441

Read R441_STATUS.md and verification/r441/ for the scope, tests and limitations. Fresh GCC `zt_pc` and Clang `zt_pc_clang` are at archive root. Supply your own verified retail ROM. R440 remains the rollback baseline. Multiplayer remains experimental with a separate frame coordinator.

ROM-free tests: `make build/test_r441_objective_radio_gcc build/test_r441_objective_radio_clang`, then run the two binaries.
