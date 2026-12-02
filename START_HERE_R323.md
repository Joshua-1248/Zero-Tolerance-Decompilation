# Zero Tolerance RE #12 R323 — inventory synchronization

Run `zt_pc` (GCC) or `zt_pc_clang` (Clang), with the verified retail ROM beside it. Both report R323 with `--version`. Existing configuration files remain compatible. No revision suffixes on executables.

R323 fixes stale logical inventory/HUD ammunition for fractional native weapon debits. At each actual gameplay-loop head, the active expanded inventory is reconciled from the native inventory bytes, without writing game RAM, executing additional native instructions or touching VDP registers. The original five-slot mode is unchanged. No change to the centered 15-slot carousel design.

The earlier user's spontaneous runtime crash at $011284 has not been reproduced. Automatic crash logging from R321 and the detailed cycle diagnostics from R322 remain enabled. If another crash occurs, retain the unique `zt_crash_*_runtime_*.log` or `zt_crash_*_native.log` report. A new fault code family `323000xx` identifies a failed main-loop inventory reconciliation; the low byte is the negated `ZT_SYNC_*` error. Cycle diagnostics in such a report may describe the last cycle, not the new failure. No errors are ignored.

See `R323_STATUS.md` and `verification/r323/` for exact verification scope. Quicksave/Quickload remain at the R320 development stage and are not yet available in normal gameplay.
