# Zero Tolerance (Genesis) — RE #5 R124 recovery-branch sweep

## Provenance

**R124 extends the locally recovered R123/R100 native source branch**, not the missing R118–R121 complete native worktrees. It is **not a playable game**. Original RE #4 R91 remains the source of the unchanged reconstructed C routines. The original Sega Genesis retail ROM remains mandatory, externally provided, and **not distributed**.

## Verified host changes in R124

1. `src/port.c`: level initialization now refuses to commit staged RAM/map/spawn data if the reconstructed routines touched any unsupported hardware address (`-8`). Previously placeholder zero reads or ignored writes could potentially publish false success. This is a native validation boundary, not invented hardware behavior.
2. `tests/test_port_lifecycle.c`: new fault injection for unsupported memory-mapped read and write paths, confirming atomic rollback and no corruption of the previous level on failure.
3. `src/main.c`: command-line level/world parsing treats zero-padded numbers as decimal, still supports explicit `0x` hexadecimal input, and rejects negative/positive-signed values. Previously `--level 08` and `--level 09` were rejected and `--level -0` was accepted.
4. `tests/verify_native.py`: checks these CLI cases in both Linux executables.

All reconstructed original-game C and header files remain untouched.

## Tests completed

- Clean native GCC and Clang builds: PASS.
- Original retail-ROM SHA-256 verified: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.
- 48/48 reconstructed native level maps versus original ROM, both compilers: PASS.
- Exact High Rise rooftop starting cell and wrong-ROM rejection: PASS.
- Native lifecycle tests (atomic ROM replacement, rollback, 48 level transitions, unsupported I/O, cleanup): PASS, both compilers.
- GCC and Clang AddressSanitizer/UndefinedBehaviorSanitizer lifecycle runs: PASS.
- All 129 original R91 C modules strict `-fsyntax-only` GCC and Clang tests: PASS (258 invocations).
- All 258 R91 original C/header files: byte-exact match with archived RE #4 R91 ZIP. 11 imported original C/headers are also unchanged.
- 17 recovered R91 audio and rendering unit binaries: PASS, including Z80 DAC/sample-feed, YM command models, R31/R32 sprite columns/markers.
- Original R91 `make test`: PASS.
- X11 real `WM_DELETE_WINDOW` close tests under Xvfb: PASS for both native binaries after `--level 08` and `--gui`.
- Forty historical original-game indirect edge logs, 7,955,372 records: no hits on the 22 R96 diagnostic remaining sites. This **does not** establish unreachability or legitimate execution parity. The R96 watchlist itself reports 38 sites still without unmodified retail gameplay witnesses: the 22 count comes from diagnostic provenance, including modified-ROM investigations.

## Known limitations

- The native executable still only reconstructs maps and provides a development viewer. No complete first-person renderer, live actor AI, weapon damage, complete 68000/Z80 gameplay scheduler, or verified original music/SFX playback.
- Later R118–R121 worktrees are not present in the available materials, so this suite cannot certify those previous claimed integrations.
- Legacy R16–R18 historical instruction-count assertions are bound to older frozen source versions; that issue was not changed in R124.
- The ROM was rebuilt temporarily from an original byte-data ASM listing for local validation and deleted afterward. No ROM binary or partial release ZIP was produced.

See the accompanying audit logs and `build_hashes.txt`. Files in this source directory are a **working session snapshot**, not a persistent uploaded release.
