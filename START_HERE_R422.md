# Zero Tolerance RE #15 R422

Read R422_STATUS.md. Both root executables (GCC and Clang) were rebuilt from this source. `sha256sum -c R422_BINARY_SHA256.txt`. Original retail 2 MiB ROM required, not included. Rebuild: `make build/zt_pc build/zt_pc_clang`. New production ground regression: `make build/test_r422_ground_gcc build/test_r422_ground_clang`; pass the private ROM path to each. See verification/r422 for current tests. This remains a staged migration, not a fully unified game session.
