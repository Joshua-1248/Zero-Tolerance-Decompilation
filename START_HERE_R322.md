# Zero Tolerance RE #12 R322 — inventory crash investigation

Run `zt_pc` (GCC) or `zt_pc_clang` (Clang) with the verified original retail ROM beside it. Both report R322 with `--version`. No revision suffixes on the executables.

Automatic crash logs remain enabled. A detected runtime fault creates `zt_crash_*_runtime_*.log` beside the executable (or under `/tmp` if necessary). Send that file if the inventory fault recurs. It now includes the stage of the latest inventory cycle, before/after stack pointers, all 15 logical items, and raw native RAM at the entry, original return, post-transaction and fault. These are runtime diagnostic copies, not a guaranteed snapshot of a fatal Linux signal.

R322 adds a concrete bounds correction to the inventory adapter. It does **not** establish the cause or resolution of the earlier `$011284 / 30520000` crash. Read `R322_STATUS.md` for details. Extended Inventory remains optional. If repeated faults prevent play, temporarily disable it and restart; this changes inventory mode and should not be used to discard an active expanded bank.

Quicksave/Quickload development from R320 is retained but not exposed in gameplay.
