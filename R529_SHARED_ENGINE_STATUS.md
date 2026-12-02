# RE #18 R529 — full cold-start wall raster through shared cardinal ray scan

Baseline: R528. Shared implementation takes precedence over campaign-specific reconstruction. All new July-specific layouts/adapters reside under `src/bzt/`. ZTU is untouched.

## Changes

- `src/native_shared_cardinal_r529.h`: common axis-aligned ray scan, origin-shape selection, property callback, direction stepping, signed bounds, duplicate suppression, hit/texture-record construction and tail selection. The full retail presentation scan uses this implementation for all four directions; the retail gameplay reconstruction shares the contiguous step and hit-record blocks, retaining its pre-existing split-entry control flow. These split-entry paths and BZT's temporary outer renderer adapter still require consolidation. No second engine or independent BZT scan algorithm was added.
- `src/bzt/bzt_cardinal_r529.h`: July-specific RAM displacements and four directional entry/face addresses. Original July extra persistent-map pointer write is part of the common record implementation, enabled by layout. July's BSR to `$8B50` is only admitted when the actual ROM table resolves to the verified `CLR.W D3 / RTS` leaf. Special property `$25` is explicitly blocked because the dispatcher has an additional side effect. Other special handlers and unimplemented diagonal face drawing remain explicit boundaries. Cold adapter uses temporary stack scratch and restores it; BZT modeled instruction cycles are not asserted equivalent to independent 68000 execution.
- Both-ROM audit validates all 584 retail and 616 July cardinal instruction bytes, including relocated operands, BSR destinations, extra write, branch expansion, face-tail targets, back edges, and four RTS opcodes. Retail tests compare the common scan to the R528 native presentation blocks retained in a test-only reference; they use a bounded identical special-handler stub. BZT tests check relocation plus actual prototype adapter behavior, not independent CPU traces.
- All five genuine July cold starts on both compilers now return from all 129 rays; 10,240 nonzero raster bytes, 128 populated depth columns, FNV-1a `7e0f365c`, last hit `$FFA715`, next PC `$C268`. This is a complete **initial wall raster**, not a displayed gameplay frame. The post-enumeration block at `$C268` (retail `$BB4E`) still needs integration, as do actor/sprite rendering, raster-to-display transfer and the gameplay loop. Other scenes and special modes have not been verified end-to-end. BZT audio remains silent. June prototype live execution is unverified.

## Verification

- 16,384 exact retail RAM/register/condition-code/step/modeled-cycle comparisons per compiler; 16,384 relocated July comparisons per compiler, plus 6,144 July adapter cases and four invalid-entry guards per compiler. Isolated Clang ASan/UBSan tests pass (not the full production binaries).
- Both genuine ROM identities verified. Cross-ROM column tests and R528 return tests pass. Both final production builds report R529. Original source-layout guard passes. Both campaigns' menu frame hashes match R528.
- Historical R528 cold test and R518 non-cardinal ray tests retained. Full regression runner now invokes R529 equivalents, since the old cardinal rejection and partial raster assumptions no longer apply. See logs in `verification/r529/` for actual scope and results.

## Reproduce

```
make -j4 all
make check-bzt-layout
export ZT_ROM=/path/to/retail.bin BZT_3M=/path/to/july.bin
bash verification/r529/run_cardinal.sh
bash verification/r528/run_ray_return.sh
bash verification/r521/run_cross_rom.sh
bash verification/r519/run_tests.sh
```

The final full R519 regression runner exited 0, including the two native multiplayer death/respawn tests, audio toggles, bot goals/navigation, stairs, elevators and triangle routes. Both production builds completed successfully and the packaged executable copies match the build output hashes. 929 of 935 pre-existing C/header/include files remain byte-identical; original_c is unchanged. All 269 original indirect transfer guards (179 unique sites) were preserved.
