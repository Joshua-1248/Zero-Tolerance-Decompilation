# RE #18 R523 — shared normal wall-span setup

## Architecture
Shared implementation is always the highest priority. Retail, BZT, eventual ZTU and all player modes must use one engine. R523 consolidates the two consecutive existing retail setup blocks into a single shared native header, `src/native_shared_setup_r523.h`. It replaces BZT's separate texture-record pointer, raster/depth pointer, width, depth/texture interpolation and initial texture carry calculations. The BZT adapter still owns the original early clip stores, special-mode boundary, and malformed record rejection. No new parallel rendering path is introduced.

## Original ROM evidence
- Retail CD06..CD6F and July D534..D59B: 38 instructions, 106/104 bytes, 28 entirely identical instructions (64 bytes). Parameterize FP layout, variable atlas base and the original branch continuation. The retail native source skips its preexisting busy wait before CD06; the BZT special flag path preceding D534 remains unimplemented.
- Retail CD70..CE09 and July D59C..D633: 54 instructions, 154/152 bytes, 72 identical instruction bytes. Parameterize the relocated FP fields, atlas load and PC mapping. The split retail CE00 entry remains supported. Five retail game setup call sites and the retail presentation call site use both blocks; the separate retail CE00 entry calls the shared interpolation code. BZT calls both shared functions. Native flags, modeled cycle counts and original register widths are retained; BZT's bounded adapter rejects invalid texture records.
- The adjacent normal/close-range dispatch (retail CE28..CEB3, July D652..D6DD) was audited: 48 instructions, 46 identical, 130 of 140 bytes identical, two address differences. It is NOT yet integrated. Audit scripts and original retained C reference fragments are under verification/r523. The references are test-only.

## Validation
Per compiler: 32,768 retail and 32,768 relocated July pointer-setup cases, including 16,256 empty and 16,512 visible spans, with seven malformed-record guards; 32,768 full retail, 32,768 split-entry retail and 32,768 relocated July interpolation cases (30,721 record crossings). Compare all registers, RAM, flags, instruction counts and estimated instruction cycles against retained retail C normalized for verified address differences. GCC ASan/UBSan passed both isolated suites. This is functional equivalence, not independent full-CPU or cycle-exact hardware validation.

Both production binaries freshly rebuilt from the combined setup, and report R523. Both campaign menu frames match R522 byte-for-byte. The generator retains all 269 guarded transfers at 179 unique guest sites, including the six bounded tail transfers of group_00ce32. An intermediate build correctly caught an invalid write past the six-entry BZT adapter address-register array; removed before the final build. Cross-ROM tests pass the 10,368 column fixtures per ROM and 2,048 complete BZT spans per compiler. The complete R519 regression script was rerun on the final source; consult verification/r523/regressions-final.log and its exit status for exact results. 1,152 of 1,156 previous C/H/INC/Python files are byte-identical; the four modified existing source files are listed in source-delta.json.

## Remaining work
BZT still reaches $D756 and is not playable. Close-range dispatch, remaining ray/renderer orchestration, frontend/frame dispatch and campaign initialization must be consolidated into the existing engine. BZT audio still silent. June prototype absent; actual July and retail ROMs used in the tests. Underground untouched. No ROM bundled.

## Reproduce
Run `make -j4 all`, `verification/r523/run_setup.sh`, set `ZT_ROM` and `BZT_3M` to original user-owned ROMs, then `python3 verification/r523/audit_rom_setup.py "$ZT_ROM" "$BZT_3M"`, `python3 verification/r523/audit_remaining_span.py "$ZT_ROM" "$BZT_3M"`, `verification/r521/run_cross_rom.sh`, `verification/r519/run_tests.sh`.
