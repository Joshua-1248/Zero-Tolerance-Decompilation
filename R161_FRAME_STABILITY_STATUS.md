# Zero Tolerance (Sega Genesis) — RE #7, R161

## Summary

R161 continues directly from R160 `89d2921`. The opt-in **Stabilize Frame Rate** enhancement is implemented in the *native original game*, rather than simply adding a menu entry. Original Sega Genesis timing stays the default. No generated original 68000 C, R91 reconstructed C, original game mechanics, movement rules, wall rendering, or actor AI were edited.

The enhanced mode targets a **15 original-game main-loop passes/sec** cadence (one `$1442` pass per four NTSC VBlanks) by adjusting how many effective virtual 68000 CPU cycles can run within each 60 Hz host VBlank. Busy-waits, original VBlank handler `$0AA2`, gameplay, and VDP state updates remain executed; the native game is never fast-forwarded by skipping actor/gameplay callbacks. This deliberately changes emulated *effective CPU throughput* under load. It is not a claim of faithful Genesis cycle timing with the enhancement enabled.

Implementation:

- `src/native_frame_stability_r161.[ch]`: deterministic bounded adaptive cycle-budget controller. It measures the original main-loop pass workload, targets 4 VBlanks/pass, smooths workload changes, and only increases budget above the R158 baseline (up to a 12× bound).
- `src/native_game_r158.[ch]`: original VBlank IRQ scheduling now reads the effective budget; HV counter/VDP status use the corresponding interval; a sampled workload is fed back after each completed original pass. An API can toggle the enhancement only while the native game is parked at VBlank. The **disabled** mode uses exactly the original 128,005 cycles/VBlank and does not adapt.
- `src/native_enhancements_r160.[ch]`: saved `stabilize_frame_rate=0/1` in `zt_enhancements.cfg`, default Off.
- `src/gui_x11.c`: real F12 Enhancements On/Off toggle, saved and applied before the native game starts; can change safely while F12 pauses the game.
- `tests/test_r161_frame_stability.c`, `tests/test_r161_game_stability.c`, and `tests/test_r161_frame_x11.py`: deterministic controller tests, native original-ROM gameplay comparisons and live X11 integration.

## Native measured results (local original retail ROM)

Every test runs **1,200 60 Hz VBlanks** from the identical private original `$0E10` scene state in each mode, with no player input:

| Scene | Original game passes in 1,200 VBlanks | Stabilized passes in 1,200 VBlanks | Stabilized passes over final 599 VBlanks |
|---|---:|---:|---:|
| Docking Bay | 225 | 281 | 150 |
| Bridge 1 | 140 | 278 | 149 |
| Bridge 2 | 223 | 279 | 150 |

GCC and Clang agree exactly on all three observations. Bridge 1 originally ran at ~7 loop passes/sec in this scenario and converged to ~15 passes/sec with the enhancement. The improvement is based on *native game-loop pass counts*, not an external FPS display.

## Verification

- `make -j2 all`: **PASS** GCC and Clang native Linux executables.
- `make -j4 test ROM=...`: **PASS** full inherited ROM-backed regression suite.
- `make test-r161-frame`: **PASS** GCC and Clang ROM-free deterministic controller tests.
- `make test-r161-game ROM=... R161_PRIVATE_START=...`: **PASS** both compilers with Docking Bay initial capture. Repeated for Bridge 1 and Bridge 2.
- `make test-r161-x11 ROM=...`: **PASS** GCC and Clang, including intro, character selection, Modern original-game controls, window resizing, 15 Hz Stabilize Frame Rate toggle, saved configuration, other R160 presentation enhancements and clean exit.
- `make test-r160-bridge ROM=... R160_BRIDGE2_STATE=...`: **PASS** the R160 6,000-VBlank crouch/contact regression under both compilers, with original timing.
- `make test-r161-bridge ROM=... R160_BRIDGE2_STATE=...`: **PASS** the *same* Bridge 2 scripted 6,000-VBlank attack/crouch/contact regression under both compilers with Stabilize Frame Rate **On**. The test-runner flag `ZT_R161_STABILIZE=1` is for this ROM-backed test only.
- GCC and Clang **AddressSanitizer + UndefinedBehaviorSanitizer**: **PASS** for R161 deterministic tests and the full 1,200-VBlank original-game timing comparison (R161 host modules instrumented; previously generated original-game objects unchanged and not separately instrumented in this run).
- All `original_c/` files and both `src/native_*_r158_gen.c` original-game generated sources are unchanged.

Reference ROM required for runtime/tests is original retail, 2,097,152 bytes, SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. **No ROM, ROM captures, or proprietary art are distributed.**

## Remaining issues / boundaries

- The 15 Hz *native gameplay cadence* is stabilized in the measured scenes. An insufficiently fast host or scenes exceeding the bounded effective CPU budget could still miss the target. It is not GPU/display-frame-rate smoothing or an optimization of the original instruction count.
- **Window-Resolution 3D** is still pending. Actual native resolution rendering requires a separate variable-resolution geometry/wall/sprite projection path; scaling the fixed original 128×80 3D viewport does not qualify.
- The first-level enemy projectile/damage crash is still **unreproduced and unresolved**. R160's `zt_native_fault.txt` reporting remains in place. The Bridge missing callback `$0117C4` fix remains active.
- Original Z80/YM2612/PSG audio and the authentic complete main-menu frontend remain pending.
- Enhanced gameplay timing intentionally differs from original Genesis timing. Switch Off for native original-code differential checks or hardware-faithful pacing comparisons.

## Build/run

Unpack the ZIP. Supply your own verified retail `Zero Tolerance` ROM in the executable directory. Run `./zt_pc` or `./zt_pc_clang` (Linux/X11). Press F12, select **Enhancements → Stabilize Frame Rate**. The host settings file saves the toggle and the default is Off.

The original Genesis game remains directly reconstructed in native C. No emulator/JIT is bundled or linked into the runtime.
