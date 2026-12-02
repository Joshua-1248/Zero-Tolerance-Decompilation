# R321 — Automatic crash reporting

Parent R320. New host-only diagnostic module catches SIGSEGV, SIGBUS, SIGILL, SIGFPE and SIGABRT, including an actual invalid-memory test and a controlled worker abort. The fatal handler uses async-signal-safe operations and lock-free atomic samples; it does not acquire locks, unwind or dereference game pointers. It re-raises the fatal signal after logging. Distinct per-process native report and serial-numbered runtime reports avoid overwriting earlier logs. The report includes revision, compiler, signal, process ID, host instruction pointer on x86-64, executable base, fault address where meaningful, sampled game PC, VBlank, level selector and selected enhancement bits. The latest sample fields are individually atomic and are not a coherent fault-time state dump. The fallback directory is /tmp. No automatic upload.

## Verification
- Both standard release binaries rebuilt, report R321.
- Both compilers: normal exit, two distinct detailed runtime reports and seven fatal signal reports PASS (`make test-r321-crash`).
- Both compilers: actual X11 release boot with verified ROM and controlled SIGSEGV; report and fatal exit PASS. This was an injected signal, not a reproduction of the user's spontaneous gameplay crash.
- Both compilers: F12 pain preference toggle, save and exit PASS.
- Original C and generated CPU sources unchanged from R320; checkpoint development source retained.
- No full campaign replay or spontaneous user crash reproduction. No guarantee of a report for hangs, SIGKILL, stack exhaustion on worker threads or storage failures. Runtime diagnostics preserve existing detailed fault data where available.

Quicksave/Quickload remain at the R320 development checkpoint; no permanent save files or bindings yet.
