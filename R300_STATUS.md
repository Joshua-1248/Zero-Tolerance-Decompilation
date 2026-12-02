# R300 — Immediate proportional analog turning

Parent R299, all 2,698 archived files matched before edits. Retail ROM external, SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

## Implementation
Modern Controls look-stick input is tagged separately from digital turn bindings. At the existing native motion hook ($DBE2), set the current yaw velocity ($FF0E7E) equal to the requested yaw velocity ($FF0E80) for analog input, making the original smoothing routine ($DC3C–$DC70) a no-op. The original angle integration, wrap and ROM direction table lookup ($DC74–$DC94) still execute. On the first neutral tick following analog input, clear yaw velocity immediately. Digital turning retains the original acceleration and release ramp, even with a gamepad connected. If digital turn buttons are held simultaneously, the existing combined input mapping uses the digital ramp. Original Controls and scripted phases are untouched. Native full-speed turn magnitude remains 16 units per game tick (512 units per revolution); the existing rescaled deadzone, symmetric integer quantization and minimum one-unit nonzero input are unchanged. No new toggle or sensitivity curve. Translational momentum, cadence, graphics and texture data unchanged. Analog yaw can respond during airborne motion instead of waiting on the original ground-dependent acceleration step.

## Verification
- `make -j4 all test-r160-direct test-r159-host`: GCC and Clang builds, prior input bindings and direct action tests pass. Both final executables report R300.
- `make test-r300`: 393,216 raw axis/deadzone combinations per compiler (all 65,536 raw values at six deadzones from 10–60%), including monotonic signed speed, immediate release/reversal, digital and scripted gates. Targeted ASan/UBSan tests pass both compilers.
- `make test-r300-retail ROM=...`: seven phases of six matching original main-loop heads per compiler. Analog full right +16, half travel after deadzone +8, full left -16, quarter travel -4, center 0. Actual heading deltas equal current speed and original ROM direction vectors match. Digital full right first +2, sixth +10; release first +5, sixth 0. Identical logs both compilers. Host gamepad axes supplied by diagnostic, no physical controller latency test.
- `make test-r292 ROM=...`: both previous/next, independent kick, simultaneous fire and original backward kick checks pass. All six production CPU object hashes unchanged. All 59 archived files under `original_c/` and 1,199 archived PNGs unchanged. Every previous archive path retained. Expanded inventory remains R298 groundwork; not enabled in gameplay.

## Limits
Analog turning is immediate at the next original motion tick, not a new high-frequency yaw path. Native angle quantization is retained. No independent Beyond Zero Tolerance comparison, physical controller test, live X11 session or full campaign sweep in this revision.
