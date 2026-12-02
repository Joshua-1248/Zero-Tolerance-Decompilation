# R402 — Host-driven multiplayer mode (experimental)

R400 is superseded. R401's blocking in-process preview failed the same-window tests and is not a release. R402 is the first tested host-frame-driven mode. The actual AvP R639 archive supplied by the user was inspected: `SOURCE/new/pc_host/src/pc_main.c` dispatches multiplayer using its existing video context, rather than relaunching an executable.

The Zero Tolerance main X11 host now owns mode start, input events, VBlank clock, presentation scheduling, resize and match exit. `new/multiplayer/zt_mp_mode.[ch]` exposes start, tick, frame and stop; no second event loop, process launch or window creation is used on the standard build path. The existing diagnostic supervisor and its game child are unchanged; the match uses the same game child and X11 window throughout. Existing native adapters are retained. The host shares the X11 upload path, but the match still has mode-specific HUD rendering, keyboard profiles and native sound context; full enhancement/control parity, inter-map travel, projectile attribution, passive effects and broader enemy behavior verification are unfinished. No claim of fully finished multiplayer. Old preview code remains only for historical tests, not linked to the production executable. The prior R401 source and test failures are not erased.

## Fresh verification
Both standard executables ran two separate two-human DM matches via the real F12 menu under Xvfb with the retail ROM. Window and process identities were checked on each launch and exit. Both players moved and fired in both matches; the first match was resized and received zoom input. Actual Spycam/zoom outcomes, physical audio/controller output, single-player campaign completion and multi-level traversal were not verified by this test. The first two attempts used an incorrect readiness log and timed out; the final test observes the actual window title and captures the console directly. See `reports/r402/` for results. Both binaries report R402. No ROM or quicksave included. Original reconstructed source and generated CPU source unchanged relative to R400.

## Reproduce
```
make -j2 all
xvfb-run -a python tests/test_r402_same_window.py '/path/to/Zero Tolerance.bin' build/zt_pc
xvfb-run -a python tests/test_r402_same_window.py '/path/to/Zero Tolerance.bin' build/zt_pc_clang
```

Extract the complete package and launch its root `zt_pc` or `zt_pc_clang`. Enable multiplayer in the existing menu and select Start Multiplayer. Escape returns to the existing host. No companion executable is needed.
