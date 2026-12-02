# Zero Tolerance R329

Extract and replace `zt_pc` / `zt_pc_clang` in your writable game directory. Keep your original ROM and existing config / quicksave files.

A new `zt_session_*.log` is created beside the executable immediately upon launch, even on a normal exit. After any unexpected exit or freeze, send the newest session log and any matching `zt_crash_*.log` from that same directory. Nothing is written to /tmp by the crash logger. The old `zt_native_fault.txt` may be stale. See R329_STATUS.md for the changes and verification limits.
