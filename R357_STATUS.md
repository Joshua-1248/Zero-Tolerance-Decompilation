# R357 — bounded text and animation stream tail-flow groups

R357 eliminates two of the 24 remaining explicit-tail-flow SCCs from R356: text output ($0422/$0424/$0430/$0432), and animation-data processing ($23D8/$23F0/$23F2/$23FC/$2400). Nine instruction bodies, eleven internal host tail transfers. `tools/r357_tail_groups.py` transforms the generated R356 CPU copy; entry wrappers, real guest subroutine calls and instruction bodies are retained. Reversible source verification reconstructs R356 exactly. Static audit now reports 22 candidate cyclic groups (not a proof of runtime leaks or full call graph coverage). No original game source or serialization changes. Revision strings updated in host executable, diagnostics and GUI.

Controlled actual linked CPU fixture: terminated synthetic character stream and synthetic animation word stream using test-only bus callbacks. At 128 items, old/new guest instruction counts, cycle totals, output checksums, selected register/flag values and termination agree. GCC old stack span 22352 bytes (text), 12192 (animation); Clang old 20320, 10160. New span zero in all four cases. Old GCC/Clang each faulted with SIGSEGV on both 100000-item streams on a deliberately restricted 512 KiB stack; new GCC/Clang each completed both streams, with zero measured growth. Long fixtures are stress tests, not claims of retail text/animation lengths or normal gameplay crash causes. First GCC fixture compilation stopped on a misleading-indentation warning; test formatting corrected and all builds rerun.

Production GCC/Clang builds completed, both report R357. Retail ROM SHA256 matches expected. Headless frontend/roster/gameplay soak checksums equal R356 (2400/1800/600 VBlanks respectively per compiler). Both lifecycle tests pass in original and expanded inventory mode: deterministic replay, floor progression, death/successor, world transition, second quicksave/quickload, final death/menu/fresh campaign. This pass does not include a fresh live X11/gamepad/physical display test; existing automap implementation unchanged apart from revision label in GUI. R354 gameplay loop, R355 worker fault reporting and R356 frontend corrections retained.

Reproduction:
```
make -j2 all build/test_r357_old_gcc build/test_r357_new_gcc build/test_r357_old_clang build/test_r357_new_clang build/test_r357_lifecycle_gcc build/test_r357_lifecycle_clang build/test_r357_soak_gcc build/test_r357_soak_clang
python3 tests/test_r357_tail_transform.py build/native_game_r356_hooks.c build/native_game_r357_hooks.c
python3 tools/r355_tail_cycle_audit.py build/native_game_r357_hooks.c
./build/test_r357_old_gcc text 128
./build/test_r357_new_gcc text 128
(ulimit -c 0; ulimit -s 512; ./build/test_r357_new_gcc text 100000)
(ulimit -c 0; ulimit -s 512; ./build/test_r357_new_gcc animation 100000)
ZT_AUDIO_DEVICE=null ./build/test_r357_lifecycle_gcc '/path/Zero Tolerance.bin'
ZT_AUDIO_DEVICE=null ./build/test_r357_soak_gcc '/path/Zero Tolerance.bin'
```
Repeat for Clang. Old 100000-item tests deliberately SIGSEGV at 512 KiB; do not use restricted stack for normal gameplay. Evidence in `verification/r357`. No private ROM or quicksave is included.
