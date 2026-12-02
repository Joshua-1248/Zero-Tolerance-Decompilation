# Zero Tolerance — RE #5 R125 recovery-branch full sweep

## Provenance and scope

This is an extension of the R124 source in `/mnt/data/zt_r124_audit/native_port`, originally recovered from R100 plus R91. The R118–R121 native worktrees are still unavailable and are not certified by this audit. The native executable is **not yet a playable Zero Tolerance game**. The 1994 retail Genesis ROM is required separately and must not be distributed with a native build.

## Source changes

- `src/port.[ch]`: a RAM-backed adapter for original C translations R10 (`0x00DAB8..0x00DD0F`) and R11 (`0x00DD10..0x00DE3D`) reads the input, 68000 big-endian motion state, current 32×32 map RAM, tile properties, and ROM-derived 512-entry direction LUT and 256-entry shape table. It calls the original copied C routines, then atomically commits the recovered portion of movement state to Genesis work RAM on success. It rejects an unimplemented weapon-selection callback and stale/invalid map pointers, with rollback on a failed collision probe. It is a *partial early-player-tick slice* and intentionally omits later game-loop callbacks, camera state, and equipment logic.
- `src/port.c`: strengthened the staged-level-map boundary check to avoid unsigned overflow when checking a malformed `grid_address`.
- `tests/test_port_motion.c`: new 48-level, 1536-step motion/collision slice test, compiler-parity digest, atomic callback rejection, stale grid pointer rejection, and failed-collision rollback.
- `Makefile`: new `test-motion` target included in `make test`; both GCC and Clang.

The original R91 C and header files are unchanged.

## Verification performed this session

- Original 2,097,152-byte ROM reconstructed only temporarily from R91's byte-exact data listing and verified against SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.
- Clean GCC/Clang builds: PASS.
- ROM-backed native test suite, including 48 level slots per compiler and all existing lifecycle cases: PASS.
- 1,536 new original R10/R11 RAM-backed player steps across 48 level slots: PASS. GCC/Clang digest `466ab66027250a3a`.
- GCC/Clang AddressSanitizer + UndefinedBehaviorSanitizer for both movement and lifecycle tests: PASS.
- Historical R91 `make test`: PASS.
- All 17 recovered original R91 audio/rendering binaries rerun: PASS, not evidence of live in-game audio/first-person rendering.
- Strict syntax checks of 129 recovered R91 C source modules under each compiler: PASS.
- All 258 original R91 `.c`/`.h` files compared byte-for-byte against the archive: PASS. All 11 originals copied into native tree: unchanged.
- GCC/Clang X11 launch/`WM_DELETE_WINDOW` clean shutdown: PASS.
- Original 40 saved indirect-edge TSV logs: 7,955,372 records. Hits in the R96 22-site watchlist: 0. Absence does not mean unreachable.
- Both temporary ROM binaries erased after the tests. No ROM or nonplayable release packaged.

## Unfinished

Full world renderer, live actor/enemy AI and damage, complete Z80 original music/SFX scheduling, and full 68000 game-loop sequencing are not implemented in this recovery branch. The R10/R11 bridge is only the recovered early movement and collision path. The R118–R121 native worktree is still unavailable; it should be reconciled before treating this as a successor to those reported versions.
