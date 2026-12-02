# R294 — Original Quick Kick damage parity

Validation revision based on R293. No gameplay, damage, animation, control, texture-loader or art changes. Only the revision display, README, regression harness and build target are new. The original Quick Kick and HD boot assets remain as in R293.

Retail ROM recovered and verified: SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. The ROM is not packaged.

## Controlled enemy damage comparison

`make test-r294 ROM="/path/to/Zero Tolerance.bin"` boots the original game into map slots 08, 10 and 22, finds original enemy markers and provisions the player near them while parked at VBlank. The original game then spawns enemies with real damage callbacks $0187C8, $01AFC6 and $018B12. The fixture copies each enemy and the live RAM into two isolated scratch snapshots, adjusts the test pose, character word, target floor, distance and health, and compares the original kicking entry $012000 against the production independent kick hook at $011C2C with the handgun equipped. The diagnostic copy of the actual CPU object exposes those two local symbols; the production object is unchanged. Both paths execute real original callback code, not a simulated damage formula. Interrupts are disabled during each controlled comparison. The independent kick retains the weapon and inventory. This is a controlled contact-routine comparison, not a normal playthrough or full frame-by-frame combat simulation.

165 cases per compiler (3 callbacks × 5 character IDs × 11 conditions), all pass with identical GCC/Clang logs. The full 76-byte actor record matches in each comparison, including the health word and knockback fields. For the three tested callbacks, a standing centered close-range hit subtracts 256 raw health units for character IDs 0–2, 824 for ID 3 and 524 for ID 4. Lethal-health setups, alternate height states, out-of-range, rear, off-axis and different-floor cases pass. The standing ID 3 longer-range behavior also matches. The controlled enemy health field values are diagnostic values, not the player's HUD damage units. No change to original damage is necessary for these cases.

## Build and regression

- `make -j4 all test-r294 test-r293 ROM=...` and `make -j4 test-r294 test-r292 ROM=...` completed successfully. The new diagnostic target was also rebuilt from deleted diagnostic objects and executables.
- Both production binaries freshly linked with unchanged compiler flags, using the previous CPU objects after checking their generator inputs, dependency headers and generated adapter against the recovered source. `--version` reports R294 on both. CPU object hashes retained in `verification/r294/cpu-object-sha256.txt`.
- Native Down+Attack reproduction: 15 captures and 4,945 matching opaque pixels per compiler. Independent kick/previous-item and simultaneous firing tests pass on both. R293 HD kick tests pass, 9,604 replacement comparisons per compiler with native/invalid-reference fallback and viewport clipping.
- All 62 protected original source files, all 1,169 existing PNGs and every prior file path preserved (see `verification/r294/archive-comparison.txt`).

## Limits

No live X11 test, new sanitizer sweep, full 48-slot regression or campaign playthrough performed in R294. Three original enemy callbacks tested, not every possible enemy/environment interaction. No new menu/cutscene art or wall renderer changes in this revision. No user artwork overwritten. Original damage, kick timing, equipped-weapon and HD texture behaviors remain unchanged from R293.
