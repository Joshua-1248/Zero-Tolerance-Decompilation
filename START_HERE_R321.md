# Zero Tolerance RE #12 R321

Run `zt_pc` (GCC) or `zt_pc_clang` (Clang) with your own verified retail ROM beside the executable. Both report R321 with `--version`.

Automatic crash reporting is enabled without any setting. If the game stops due to a detected runtime fault or a supported native fatal signal, look beside the executable for `zt_crash_*_runtime_*.log` or `zt_crash_*_native.log`. If the executable directory is unwritable, the logger attempts `/tmp` instead. The terminal reports the path when possible. For a prior build, look for `zt_native_fault.txt` in the working directory. Send the log and describe the character, floor, last action and active enhancements. No automatic network upload occurs.

Normal exits do not create reports. A hang, SIGKILL, power loss or failure to write a report is not covered. Signal reports contain the last published snapshot, not a full fault-time dump or a guaranteed stack trace. The alternate signal stack is installed on the initializing thread; worker stack exhaustion is not guaranteed to be caught. Runtime fault logs retain the original detailed fault diagnostics when a fault state is available. Read R321_STATUS.md for tests and limitations.

R320's in-memory checkpoint prototype remains in the source tree; quicksave/quickload files and bindings are not available in gameplay yet.
