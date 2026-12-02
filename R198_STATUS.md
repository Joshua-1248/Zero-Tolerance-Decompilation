# Zero Tolerance (Sega Genesis) — RE #9 R198 full sweep

Parent: R197 `4d7dd6f`. All 59 files in original_c/ and the generated original 68000 game/view and Z80 translation modules are unchanged. R198 modifies only the native host timing adapter, test infrastructure, version strings and documentation.

## Corrections
- The instruction-boundary raster hook now advances the modeled hardware frame when the original CPU masks level 6 (SR mask 6 or 7), including within the original level-6 ISR, not just during an external DMA stall. This clocks VDP status, odd field, H-INT/sprite scan completion, Z80/audio and host handoff via the existing R197 deferred event path. A single eligible CPU acknowledge clears the latched occurrence; historical frames do not become multiple level-6 exceptions.
- A disabled-to-enabled VINT register transition re-arms an already-latched VDP VINT occurrence, when it has not already been deferred. Status reads still leave D7 latched. No new frame is counted when the pending interrupt is acknowledged. IRQ entry is still deferred until the next original instruction boundary that permits level 6.
- The next raster deadline is capped at the modeled frame boundary. Normal VBlank updates the next IRQ deadline and raster origin consistently with the current instruction-boundary frame origin and the frame budget. This is still an approximate clock; it does not prove exact hardware phase or eliminate small instruction overshoot.
- Existing DMA, original-code and optional enhancement paths are retained. No new refresh-slot geometry or H-INT handler is fabricated.

## Verification
- A new ROM-free integration test `test-r198-game` fails against the unmodified R197 host at the assertion that three masked frames should elapse; it passes under GCC and Clang after R198. It tests ordinary masked instructions, simulated in-progress ISR, audio/field clocks, single deferred exception entry and late VINT enable. Exception entry is intentionally stopped via STEP limit; it does not claim to run a complete retail ISR.
- `R198_FULL_REGRESSION_LOG.txt`: 63 requested top-level make targets (`R198_REGRESSION_TARGETS.txt`) plus `all`; 62 passed, one (`test-r157-indexed`) blocked by missing private ROM. Make -k continued to completion, exit 2 solely for that missing prerequisite. 125 PASS lines (some targets print multiple cases).
- `R198_EARLY_REGRESSION_LOG.txt`: `make -j5 -k test-native-raster test-r145 test-r147 test-r152-postload test-r153-status` completed with exit 0, 56 PASS lines. The native-raster umbrella includes additional legacy tests and overlaps some earlier tests. The combined 181 PASS lines are not a count of unique tests. The ROM-free command-line tests ran both executable builds.
- `R198_SANITIZER_LOG.txt`: R198 integration passes ASan/UBSan under GCC and Clang, with instrumented host adapter and unchanged generated objects. `R198_BASELINE_REPRO.txt` records the failing R197 assertion.
- `make all` linked both x86-64 Linux binaries, with R198 host sources compiled at normal -O2 -g. Unchanged generated game/view/Z80 objects from R196 retained the prior lower optimization levels: game/view -O0 on both; Z80 GCC -O1, Clang -O0. The build does not use older executables. `--version` reports R198 for each. A complete optimized build is still outstanding.

## Limitations and next work
No retail ROM or private snapshots were available in the working tree or found by the Library search. Full gameplay, intro, renderer/actor/audio parity and FPS are therefore unverified. R198 uses the existing approximate instruction-boundary raster clock and does not claim cycle-exact VINT, VDP refresh positions, simultaneous DMA arbitration or complete level-4 IRQ delivery. Large synthetic CPU jumps outside DMA are not a hardware-exact event scheduler. Window-Resolution 3D remains experimental, and the original-resolution mode remains the reference. Next investigate refresh access-slot positions with authoritative traces, precise VINT enable/disable and IRQ edge timing, and gameplay comparisons with an original cartridge dump.

## Build
`make all test-r198-game test-r197-game` (GCC/Clang, X11, OpenSSL development libraries). Supply your own original cartridge ROM for gameplay. The ZIP includes tracked source, tests and freshly linked binaries at its root; it does not contain retail ROM or full Git history.
