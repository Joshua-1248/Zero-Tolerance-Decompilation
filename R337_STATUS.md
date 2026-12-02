# R337 — built-in crash reporting and process supervision

Run `zt_pc` or `zt_pc_clang` normally. No Python launcher or settings change is required. Before starting the game, the executable creates a small native supervisor and forks the game child. The supervisor waits for the child's actual termination with `wait4`, records its exit code or signal, peak resident memory (KiB), last host phase, and the shared flight recorder. Normal exits are recorded too. The supervisor forwards SIGTERM, SIGINT and SIGHUP to the game. A parent-death signal prevents an orphaned game if the supervisor itself is killed. The command returns the child's ordinary exit code, or 128 + signal for signal death (as in shell conventions). `--version` skips the supervisor.

Every report is written next to the actual executable (resolved using `/proc/self/exe`), never in `/tmp`. An unwritable directory is reported to stderr; the game falls back to its internal reporter if the supervisor cannot initialize. The supervisor and game have separate PIDs; the `zt_process_*.log` identifies both, and the child PID matches the `zt_session_*.log` and crash reports.

- `zt_process_*.log`: external-to-game termination status, peak RSS, latest phase, and recent flight history on abnormal termination.
- `zt_session_*.log`: regular two-second heartbeats with richer player, original CPU, cheats and input snapshots; existing transaction markers remain.
- `zt_crash_*_native.log`: signal, fault address when available, host IP/SP/BP on x86-64, module mappings from `/proc/self/maps`, and recent flight history.
- `zt_crash_*_runtime_*.log`: original runtime fault details and latest parked snapshot; existing runtime diagnostics retained.

The shared bounded flight recorder contains up to 128 committed host snapshots, normally one every four VBlanks (~8.5 seconds at 60 Hz), with additional samples on state, level, settings or fault changes. Repeated paused frames do not overwrite the history. Snapshots include last original instruction, interrupted original PC, ticks, VBlank, level, game state, cheats, enhancement mask, player coordinates/angle/vertical/health, exact signed 16-bit modern axes, motion flags, controller bits, visible expanded inventory selection/kinds/amounts and original CPU fault fields. All fields are published at host-side parked boundaries; the signal handler never dereferences a live game object. Samples are not fault-time dumps or full inventory banks. Atomics and commit sequence detect partially written records. Native report copies up to 256 KiB of memory mapping text, not memory contents.

## Verification

Clean GCC and Clang production rebuilds from the R336 source, including freshly generated CPU objects, completed successfully. Using the user's original R324-format save as an external test fixture, both actual game binaries passed forced SIGKILL (137), SIGSEGV (139), X11 display loss (1), and supervisor SIGTERM forwarding (143). The forced-termination tests loaded level selector 32 with the user's recorded cheats (`0x17`, No-Clipping off), moved/fired for three seconds, and recovered 87 committed snapshots through VBlank 33041 in each run. The game and its working directory were separate from the executable directory; all reports were beside the executable. The original save was not modified or included. A normal debug-init exit also passed for both compilers. See `verification/r337/` for logs. The reported spontaneous crash itself has not been reproduced by these forced-failure checks.

## Limits

The supervisor cannot report its own death or simultaneous termination of both processes, nor infer why a SIGKILL was delivered (OOM requires kernel logs). It does not automatically diagnose a hang, record stderr, or generate a full core dump. A native crash on a worker thread still uses that thread's available stack; memory mapping and signal-handler output are best-effort. The parent has no access to live game pointers. An abnormal exit still has a process report even if the native handler cannot run. Standard game filenames, save format, gameplay rules, original source and generated CPU source unchanged. No ROM, personal save, or personal session report is distributed.

Live X11 transition regression passed for both compilers: paused heartbeats, cancellation, return to menu, F9 restoration, repeated return and fresh original campaign.
