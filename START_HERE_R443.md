# Zero Tolerance RE #16 R443

See R443_STATUS.md and verification/r443. Fresh Linux GCC `zt_pc` and Clang `zt_pc_clang` executables at root. Supply your verified retail ROM. R442 remains the rollback baseline. Multiplayer remains experimental with separate coordination. ROM-free new test: `make build/test_r443_lift_objective_gcc build/test_r443_lift_objective_clang`, then execute both targets. The baseline command in verification/r443 uses the original separate R442 source directory.
