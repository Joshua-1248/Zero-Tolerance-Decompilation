# Zero Tolerance RE #10 — R235: executable provenance and optimization-profile audit
Parent: R234. Reference: user's supplied R230 full-source release, with R231 archive checked independently. This revision addresses the executable-size discrepancy before changing any additional rendering algorithm.

## Root cause
The R230 and R231 release executables contain the generated original view translation compiled at `-O0`. R232 rebuilt that object at the Makefile's `-O1` setting; R233–R235 retain the optimized profile. This was not a source removal or stripping operation. The historical build-profile difference was not documented clearly in the R232 release.

| Release | GCC bytes | Clang bytes |
|---|---:|---:|
| R230 | 19530256 | 14250200 |
| R231 | 19532800 | 14250976 |
| R232 | 17411848 | 12789104 |
| R233 | 17411680 | 12789248 |
| R234 | 17413560 | 12789864 |
| R235 | 17413560 | 12789864 |

- No R230 archive file was removed. All 59 original recovered files and all three generated original translation modules are byte-identical to R230. All 2,528 distinct original-address routine names remain in both full executables. Both are unstripped.
- A fresh `-O0` compile of the unchanged view translation reproduces the emitted sizes of all 479 original-address routines in each R230 and R231 executable. Fresh `-O1` compiles reproduce the optimized view objects. GCC emits 474 view-local routine instances at `-O1` rather than 479; the full executable still retains all distinct original-address names. Clang emits 479 in both profiles. The executable-size delta is overwhelmingly the code generation in this module, not deleted source.
- The newly linked R235 executables were checked for all emitted original-address symbols of the view and host-adapted game objects, and for emitted Z80 symbols. The production view object is freshly compiled under both compilers; the host sources are freshly compiled and linked. Other already-built original CPU objects were reused, not rebuilt from scratch in R235; the original source files are unchanged.

## Build changes
The Makefile pins the production view translation to `-O1`, records its compiler/flags profile with a timestamp-stable stamp, and builds independent `-O0` comparison objects under distinct names. `make test-r235-build-profile` verifies the production object's emitted original-address symbol names/sizes in the linked executable. With `R235_REFERENCE=/path/to/unpacked/R230` it also checks the historical profile and source inventory. `make test-r235-view-parity ROM=/path/to/private/retail.bin` executes a retail scene comparison across GCC/Clang and O0/O1 view translations. The original recovered and generated source is not modified. Runtime changes versus R234 are limited to revision identification; this is a build-integrity/verification revision, not a new lighting or projection fix.

## Verification
- `make -j2 test-r235-build-profile R235_REFERENCE=...`: PASS. All 62 original-source SHA-256 values and actual compiled object and executable SHA-256 values are in `R235_BUILD_PROVENANCE_LOG.txt`.
- `make -j2 test-r235-view-parity test-r231 test-r233 test-r234 ROM=...`: PASS. Four configurations (GCC/Clang, each O0/O1 view object) captured the same 40 retail scenes. All 160 scene replays matched their original 10,240-byte raster. Per-scene FNV-1a fingerprints of the original raster and enhanced overlay matched across configurations, as did shade-table counts, wall-sample counts and aggregate overlay replacements. This is a diagnostic fingerprint comparison, not a mathematical proof of equivalence for all possible input. The prior R234 native-grid audit still matches 119,472/119,472 samples per run; all 4,951 shaded and 169 direct final columns remain accounted for.
- `make test-r165-intro ROM=...`: PASS both compilers. Original title reached in 39 VBlanks with skip or 1,172 VBlanks without skip; original New Game reached gameplay in both modes.
- Actual R235 X11 retail smoke test, 2560×1440 window with 240 Hz presentation setting: GCC and Clang each show 12/12 high-resolution compositor samples and 12/12 smooth replay samples; no reported scratch failures/timeouts in those samples. Not proof of sustained 240 FPS.
- Profile stamp re-evaluated without changes: timestamp unchanged. Release checksums and source manifest are included. ROM not included.

## Scope / remaining work
No new horizontal texture-coordinate, fog or lighting correction was attempted in R235. Full campaign verification and exhaustive cross-optimization testing remain outstanding. The verified optimized executables are intentionally retained; padding binaries or reverting optimization solely to inflate file size would not improve correctness. Subsequent development should continue from R235 and preserve its explicit production profile and source-inventory checks.
