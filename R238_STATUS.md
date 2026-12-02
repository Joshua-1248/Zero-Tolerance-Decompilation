# Zero Tolerance RE #10 — R238: original table-scaler source-row anchors
Parent: R237. Exact supplied retail ROM SHA256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb` privately verified; no ROM included.

## Implementation
- `tools/gen_wall_rows_r238.py` derives source-address descriptors for all 2,146 table-scaler store PCs in the unchanged generated original view module. Direct A1/A2 displacement and postincrement stores use the address before the write; D0 and shaded stores use the preceding original load's effective address (including compensation for postincrement), checked against the actual D0 byte. The host observer checks each source against the captured metatexture pair and ROM bounds. It retains R237's direct-loop observation and the existing centered height anchor; the existing non-centered interpolation now consumes the additional observed rows. Original code, gameplay state, palette tables and depth/foreground ownership are not changed.
- No arbitrary subpixel or world-space perspective accuracy claim: this is native-grid source recovery and bounded interpolation. No artificial fog, lighting changes or changes to enhancement-off rendering.

## Retail tests (per compiler)
- 60 live snapshots and 120 private scratch-only vertical variants (+16/-16), same input sequence as R237. All 60 live 10,240-byte rasters byte-exact; live game RAM unchanged by the scratch replays.
- All 1,276,016 non-centered packed wall samples excluding protected actor writes matched the observed texture row and final packed palette byte. This includes all 160,182 previously unobserved samples in the R237 audit. R237's 1,115,834 direct observations are retained. The old continuous height formula matched 1,095,515 of the combined set (180,501 mismatches); 81,503 of the additional 160,182 samples previously selected a different row under that formula. This is a source-row audit, not a count of visibly different pixels.
- 109,489 additional centered table-scaler samples verified independently against the captured source row and palette; all match. Combined 1,385,505/1,385,505 per compiler. No unknown samples in the tested set. Other levels, poses and arbitrary subpixel samples are not proven.
- `test-r237`, `test-r236`, `test-r234`, `test-r233`, `test-r206-original`, `test-r223`, `test-r224` passed GCC and Clang (20 PASS lines, overlapping fixtures). ASan/UBSan on the original-segment observer fixture passed both compilers; generated original test objects were not instrumented. Both retail boot modes passed title-to-New Game, 39 vs 1172 VBlanks to title.
- All 62 original recovered/generated files byte-identical to R237 and user's R230 archive. All 812 R237 archive files retained. Both verified production O1 generated objects reused unchanged; host source rebuilt and fresh binaries linked. 2,528 distinct original-address names retained in both. GCC 17,430,000 bytes (+9,240), Clang 12,804,928 (+8,568). Build profile unchanged. No stripping or removed functionality.

- Retail X11 gameplay at 2560x1440 with 240 Hz requested: 12/12 high-resolution and 12/12 smooth-replay samples per compiler, zero reported scratch failures/timeouts in those samples. This is a virtual-display smoke test, not a measured sustained 240 FPS result.

## Remaining
Full campaign coverage, arbitrary high-resolution perspective accuracy, lighting/fog fidelity and sustained presentation performance remain outstanding. No full hardware regression sweep or sustained 240 FPS benchmark performed.
