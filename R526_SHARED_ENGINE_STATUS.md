# RE #18 R526 — shared endpoint clipping and renderer mode selection

Shared implementation is always the highest priority. There is one engine, with variant-specific data/layout and only genuine BZT-specific C/header code under `src/bzt/`. No parallel gameplay, rendering, audio or multiplayer pipeline is authorized. ZTU is out of scope.

## Production changes

- `src/native_shared_clip_r526.h` holds the original clipping and four-way rendering-mode decision in common code. The retail game and presentation closures and BZT span adapter now call this common code. Removed the independently maintained BZT clipping sequence and the repeated retail clip/mode calculations. Existing split gameplay entry points remain valid; early returns, register/flag state, and modeled instruction steps/cycles are preserved by the helper, including the original RTS behavior.
- Both original ROM hashes verified. Retail `$CCB6..$CCF1` and July BZT `$D4E4..$D51F`: 60 bytes / 15 corresponding instructions, eight relocated A6 operand words. Retail `$CE0A..$CE27` and July BZT `$D634..$D651`: 30 bytes / eight corresponding instructions, four relocated RAM operands and three relocated branch extensions. Original four-way mode dispatch: normal, special, scaled, masked. BZT calls the shared selector, but only the normal drawing mode is integrated. Its atlas/profile validation remains; special/scale/masked drawing does not become implemented because their selection is shared.
- Original gameplay's wait path and presentation's existing wait skip remain separate host execution policy; BZT retains the bounded wait placeholder. The BZT adapter continues to use existing shared pointer, interpolation, dispatch, column and advancement functions. No separate new renderer added.
- Makefile tracks the new shared header for generated and host build dependencies; BZT-specific adapter modifications are only in `src/bzt/`. All 269 original indirect transfers (179 unique guest sites) remain guarded by the existing reversible-source build check. 921 of 925 prior C/H/INC files are byte-identical; four changes are the two generated retail closures, BZT adapter and host revision identifier. `original_c/` unchanged. Historical references in verification remain test-only.

## Tests

- `verification/r526/run_clip.sh` uses both ROM fingerprints and byte-level instruction correspondence; exact pre-R526 retail C references and relocated July references are included for test only. GCC and Clang each pass 32768 full clips, 32768 split-entry clips and 32768 mode decisions *per cartridge* (196608 complete register/RAM/flag/PC/step/timing comparisons per compiler). All four mode branches and both acceptance/rejection outcomes exercised. GCC ASan+UBSan passes the same focused tests. These are differential native models, not independent hardware execution.
- Existing R524 dispatcher tests pass 32768 state comparisons for each cartridge and 4096 close-range wall spans per compiler. Cross-ROM R521 tests pass 10368 column comparisons per cartridge and 2048 complete normal BZT wall spans per compiler. Both campaigns' four menu dumps match R525 byte-for-byte. Layout check passes. All ten BZT cold-start checks (five characters on each compiler) preserve the first-wall raster FNV1a 0d49e4dc and 44 depth words. See actual logs under `verification/r526/`.
- Both release executable builds compiled from source, not stale copies or reused previous objects. `build.exit`, `build.log`, `menu-hashes.log`, `production-sha256.txt` and regression logs record results. Root binaries are copied from the freshly compiled outputs.

## Ray-loop migration audit

`verification/r526/audit_ray_loop.py` independently verifies the original ROM tables and loop operands. Retail `$BB00` and `$BB28` use fixed strides 2 and 1, the original ray function `$BC90`, and table `$9124`. BZT `$C23E` instead loads stride from A6 displacement `$DEC2` (RAM offset `$5EC2` with A6=$FF8000), calls `$C3AA`, and uses relocated table `$8A4E`. Its cold start at `$1382` writes stride 1. All 129 angle-table words are byte-identical; both loops use upper bound 128. The evidence supports a single configurable ray-enumeration loop in the common renderer. The full loop and special-cell path are not integrated yet; other stride writers have not been exhaustively characterized. See `ray-loop-audit.json`.

## Remaining limitations

BZT still stops at `$D756`, renders one wall in RAM only, is not playable and audio remains silent. The entire renderer orchestration, actor population, game frame dispatch and BZT multiplayer integration are not yet shared. June prototype not tested (ROM unavailable). Functional/state-equivalence testing and modeled cycles are not cycle-exact original-hardware validation. No interactive visual test or long autonomous multiplayer soak. Underground untouched.

## Reproduce

```
make -j2 all
make check-bzt-layout
export ZT_ROM=/path/to/retail.bin BZT_3M=/path/to/july-prototype.bin
bash verification/r526/run_clip.sh
python3 verification/r526/audit_ray_loop.py "$ZT_ROM" "$BZT_3M"
bash verification/r524/run_dispatch.sh
bash verification/r521/run_cross_rom.sh
bash verification/r519/run_tests.sh
```

Full R519 regression suite also completed with exit 0: both compiler BZT projection, wall face, ray/scale, cold-start, character/options, runtime and 33-floor window cases; retail quick-turn, bot combat/ammo, live audio settings, live multiplayer death/respawn, graph goals, waypoint/triangle navigation and floor traversal. The tests remain bounded to their existing fixtures and native execution scenarios.
