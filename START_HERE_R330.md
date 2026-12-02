# Zero Tolerance R330

Use `zt_pc` (GCC) or `zt_pc_clang` (Clang). Replace the old executable, keeping your original verified retail ROM, settings and saves. No revision suffix in executable names.

A unique `zt_session_*.log` is created next to the executable on launch, even from another working directory. After an unexpected exit or freeze, send the newest session log and any `zt_crash_*.log` files with the same session timestamp. A heartbeat now continues in F12 without advancing the game. The log records runtime changes including Quickload and Return to Main Menu. The old `zt_native_fault.txt` may be stale. No logging fallback to /tmp. See R330_STATUS.md.
