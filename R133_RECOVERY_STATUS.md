# RE #6 R133 — native Linux ROM autodetection

Previous code baseline: R132 `aca388c`.

## What changed

- New `src/rom_discovery.[ch]` finds the unchanged retail game image without a filename requirement.
- Each Linux executable uses `/proc/self/exe` to derive its actual containing directory, independent of CWD, shell alias or `argv[0]`; executable symlinks resolve to the real binary.
- Candidate regular files (including symlinks to regular files) must have the exact 2,097,152-byte size and exact original SHA-256. Files with incorrect size/hash are ignored. If several match, choose the lexicographically first filename deterministically.
- SHA-256 is calculated with OpenSSL's streaming EVP API; the original `zt_port_load_rom` performs its existing independent SHA-256 check before it modifies game state (covers file replacement after detection).
- `--rom /path` is preserved and takes precedence; absence of `--rom` triggers automatic discovery. Invalid/missing ROM reports the expected fingerprint and suggests manual selection.
- Only host code and tests were changed. No original game behavior, console-derived C code, or hardware emulation was touched.

## Verified in this revision

- Clean GCC and Clang build: PASS.
- Discovery C unit fixtures: 87 assertions per compiler, 174 total; include hash and size rejection, arbitrary name/extension, deterministic duplicate selection, symlink entries, CLI argument-independent lookup, and errors.
- CLI integration: four scenarios per compiler (8 total) with copied real Linux executables and a synthetic 2 MiB incorrect-hash fixture in the executable's own folder. `--rom` takes precedence; invalid options continue to report usage errors.
- Discovery C tests under GCC/Clang ASan+UBSan: PASS, 87 fixture assertions per compiler.
- Previous ROM-free R130–R132 tests: PASS, 691,318 native properties with both compilers.
- Original imported C/header sources: 34/34 byte-exact against R91 reference.
- The successful runtime original-ROM branch cannot be tested here because the matching proprietary retail ROM is unavailable; this release contains no cartridge data.

## Continuing blockers

R132 gameplay/renderer/audio blockers are unchanged; this is a host-side ROM-location convenience addition, NOT a playable-game feature. Manual original 68000/Z80 reconstruction remains the goal. Neither static recompilation nor an emulator engine is used in the native game.
