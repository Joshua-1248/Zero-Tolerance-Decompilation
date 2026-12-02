# Zero Tolerance RE #8 — Start Here (R175)

**Baseline:** R174 `c82bfc3` -> R175 (commit recorded in R175_STATUS.md after release).

This release is a complete no-ROM PC source tree, including Git history and native Linux `build/zt_pc` (GCC) and `build/zt_pc_clang` (Clang). The original game remains the reference: do not substitute fabricated game behavior for missing ROM-reconstructed routines.

**Change:** Original Genesis VDP register-10 horizontal interrupt countdown and pending/ack model, with approximate 68000 VDP-port synchronization. It is intentionally **not** full level-4 CPU interrupt dispatch; that requires recovering and validating the retail vector handler.

See `R175_STATUS.md` and the R174 report for precise verification and limitations. Build with `make -j8 all` and run `make test-r175-hint test-r175-game`. Provide your own legally obtained retail ROM for ROM-level testing.
