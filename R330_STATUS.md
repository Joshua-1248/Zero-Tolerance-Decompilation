# R330 — Session diagnostics during pauses and runtime replacement

Parent R329. All diagnostic files remain beside the actual executable, with no working-directory or /tmp fallback. No ROM included.

- The session heartbeat continues approximately every two seconds while the host F12 menu is open, without advancing original gameplay. Stage 5 identifies this intentional pause; pause/resume markers record the transition.
- Host phase is a separate lock-free atomic marker identifying VBlank handoff, rendering, pause, Quickload, Return to Main Menu or runtime replacement. Native signal reports include the most recently published phase. A hard kill or a hang cannot update a file after the last completed write; explicit begin/complete/rejected markers for runtime transitions help localize those failures.
- Quickload and Return to Main Menu record begin, replacement and completion/rejection. Successful replacements publish a new parked-runtime sample. Save/load completion notices are logged.
- The settings mask distinguishes active extended inventory (bit 0) from launch-requested inventory (bit 5), plus frame stabilization (bit 6) and gameplay detection (bit 7). This is useful when a loaded campaign uses a different inventory mode from current preferences. Samples are individual fields from a parked runtime, not an atomic fault-time game dump.
- No original game logic, save format or generated CPU source changed. Both normal Linux executables were rebuilt with the R329 production commands using the unchanged previously built CPU objects. No full clean CPU-object build.

Verified in actual Xvfb processes on both GCC and Clang: fresh campaign, F5, more than four seconds of F12 pause with at least two heartbeats and identical VBlank counters, cancel return, confirm return, F9 from original menu with identical saved HUD, second return, fresh New Game, and transaction markers. Save and configuration files remained byte-identical during return. Logs were beside a copied executable, not the separate working directory. See verification/r330/ for observed results. The original user-reported crash has not been reproduced. No full campaign or physical gamepad test in this pass. A writable executable directory is required; no fallback, and power loss or disk failure may still lose logs.

All six executable-directory process tests (missing ROM, normal exit, SIGSEGV, SIGTERM, SIGKILL, X11 loss) passed for both compilers. See session.log.
