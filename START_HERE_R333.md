# R333 — No-clipping stress regression (parent R332)

Production code and playable executables unchanged (R330, `zt_pc` and `zt_pc_clang`). No retail ROM is included. The regression uses the exact external retail ROM SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

Run `make test-r333-noclip-replay ROM='/path/to/Zero Tolerance.bin'`. The original generated CPU objects used by R332 were reused for this test. Both GCC and Clang compiled the new host-side diagnostic using strict existing flags. Both final logs are identical and both exit codes zero.

Per compiler:
- 44 disk save/load replay sequences (16 original inventory, 28 expanded), 352 matching replay gameplay-loop heads, 748 position-bound checks, 144 observed movement-head changes, 476 expanded inventory consistency checks, 15 ammunition reductions and 9 inventory selection changes.
- Selectors 00, 10, 20: actual original map initialization, both inventory modes, 6 matched wall collision Off/On pairs (12 trials), 24 boundary approaches (2,400 controller-driven VBlanks) all reaching the expected 0x0100 or 0x1eff coordinate without exceeding the safe interior. Wall traversal uses the original controller input, not simulated raycasting.
- Two original floor 0->1 transitions with no-clipping enabled, controlled elevator setup via original tile/event state. Expanded bank and passive equipment retained.
- Initial artificial placement at arbitrary parked VBlanks caused stale facing on three Alien Ship approaches, reproduced with knockback off. The corrected test sets position and direction at the original gameplay-loop head, clearing yaw and translation velocity for the fixture. All 24 approaches then reach their limits. This was a diagnostic fixture issue, not a confirmed production defect. `verification/r333/initial-edge-*.log` and `parked-placement-*.log` preserve the preliminary observations; final `gcc.log` and `clang.log` are authoritative.

Limits: Character zero, initial floor in each of three worlds, invincibility enabled to isolate movement (not infinite health or ammo), frame stabilization on, original controller inputs, controlled wall and edge placements. Not all maps or characters, not a complete manual campaign, not a test of all Window-Resolution 3D/HD rendering modes. No graphical X11, audible audio or physical gamepad test. The previous user-reported crash was not reproduced. No production fix was required by this sweep. Normal game logs remain beside the executable.
