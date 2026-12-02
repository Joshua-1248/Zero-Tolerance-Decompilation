# RE #18 R527 — shared ray enumeration primitives

Shared implementation remains the highest priority. One engine across retail, BZT and multiplayer. Only genuine BZT-specific code belongs in `src/bzt/`. ZTU is out of scope.

## Changes

`src/native_shared_ray_enum_r527.h` contains the shared ray-angle preparation, counter advancement and limit comparison. The retail gameplay and presentation implementations use these primitives at the original instruction sites. The existing BZT first-ray adapter uses the same angle preparation with the prototype's relocated table and RAM offsets instead of its own expression. The split retail entry `$BB30`, original call sites, branch decisions and bounded tail transfers remain in place. No new parallel renderer or gameplay path was introduced. Shared counter advancement accepts a stride; BZT's actual stride-loading instruction and full loop are not connected to live execution yet.

The R526 ROM audit was rerun: 129 angle words identical; retail `$BB00/$BB28` and BZT `$C23E` use the same seven-instruction angle setup and limit 128. Retail counter and heading displacements are `$8E74/$8E04`; BZT uses `$8E9E/$8E12`. Tables are `$9124/$8A4E`. BZT reads its stride from `$DEC2` relative to A6. The first-wall boundary `$D756` contains an RTS (retail equivalent `$CF2E`); the remaining return path through the ray caller must be recovered before the BZT stride and ray-loop orchestration can execute. This is a primitive-level consolidation, not a complete common renderer loop.

## Verification

- `verification/r527/run_ray_enum.sh`: genuine ROM hashes and table correspondence, 198,144 angle preparation cases and 196,608 counter/limit cases on each compiler, including split entry and parameterized stride. These are arithmetic/state fixture checks, not independent hardware execution. The sanitizer run of the same test passes.
- Clean GCC and Clang production builds pass; all 269 original indirect-transfer guards remain. Four prior C/H/INC files changed, 927/931 unchanged. `original_c/` untouched; source layout check passes.
- Cross-ROM wall callbacks: 10,368 checks per cartridge and compiler; 2,048 BZT full wall spans per compiler. Both campaigns' menu hashes match R526; all five cold starts on both compilers retain raster FNV1a `0d49e4dc`, 3,520 nonzero raster bytes, 44 depth words.
- Refer to the archived regression log and exit status for additional test results. No independent interactive play or original-hardware timing validation.

## Remaining

BZT still stops at `$D756`, has no complete displayed gameplay viewport, and audio remains silent. Full ray orchestration and special modes, campaign/frame dispatch, actor population and gameplay remain incomplete. The next step is to reconstruct the original return chain after `$D756`, connect the common iteration primitives to the full ray loop with the BZT stride field, and integrate that path into the shared engine rather than add another renderer.

## Reproduce

```
make -j2 all
make check-bzt-layout
export ZT_ROM=/path/to/retail.bin BZT_3M=/path/to/july.bin
bash verification/r527/run_ray_enum.sh
bash verification/r521/run_cross_rom.sh
bash verification/r519/run_tests.sh
```

The full `verification/r519/run_tests.sh` suite finished with exit 0 on both compilers, including the native death/respawn test, navigation and live audio settings.
