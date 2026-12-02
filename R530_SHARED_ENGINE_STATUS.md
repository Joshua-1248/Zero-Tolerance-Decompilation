# RE #18 R530 — shared post-ray rendering and camera wrapper

Baseline R529. Both actual cartridges were supplied by the user. One shared engine remains the priority. New variant-specific adapters remain in `src/bzt/`; `original_c/` is unchanged. ZTU not used or changed.

## Shared implementation

`src/native_shared_postray_r530.h` consolidates retail gameplay, retail presentation, and July BZT post-ray property selection, empty-depth backdrop fill, camera-height restoration, temporary camera sampling offset and actor count/chain/pending checks. The retail backdrop full entry, split entry and column leaf now use the common implementation. Other unusual interior entries remain preserved in the generated source. Both branch orders and the empty special-face queue return are verified in the actual July ROM. Nonempty special faces, actor lists, pending sprite work and optional BZT rotation remain explicit unsupported boundaries in the adapter. These are shared checks, not a new actor renderer.

| ROM routine | retail | July BZT | correspondence |
|---|---|---|---|
| Backdrop filler and unrolled column leaf | $7F92 | $78BC | 402 bytes, 396 identical, 3 relocated words |
| Post-ray selector/call order | $BB4E | $C268 | 66 bytes, 12 adjusted words |
| Property decision table | $BB90 | $C2AA | all 256 bytes identical |
| Camera offset / restoration | $B9A6 / $B9BC | $C0B4 / $C0CA | 40 bytes, 8 relocated words |

## Live prototype path

The earlier adapter omitted the unconditional camera translation when July's optional rotation flag was clear. The shared original ASR.W #3/subtract and restore sequence corrects this. The cold start returns all 129 ray iterations, populating all 128 depth columns and 10,240 nonzero raster bytes. FNV-1a is now `1a3dc8a9` (previously `7e0f365c` before the camera correction). The first wall begins with a 6-column span, and the last recorded cell is `$FFA736`. The empty special queue and empty actor chain are verified before allowing the original return to `$139A`. The original camera position is restored. This is the initial wall raster only, not an independent CPU trace, nonempty actor rendering, or a complete displayed gameplay frame. BZT audio remains silent. June prototype not live-tested. Next step is shared continuation of original campaign startup at `$139A`, then genuine actor population/rendering and frame transfer. The temporary BZT orchestration adapter still requires consolidation with the shared frame pipeline.

## Tests

`verification/r530/run_postray.sh` checks the ROM correspondence and executes 1,024 full and 1,024 split retail backdrop state comparisons against R529's test-only reference, 1,024 independent July raster fixtures, 65,536 cross-ROM property/height cases, and 65,536 retail camera offset/restore state comparisons plus 65,536 relocated July camera round trips per compiler. The isolated Clang ASan/UBSan run passes. The revised cold-start test checks restoration, original raster coverage and rejection of nonempty work without RAM mutation. No cycle-exact hardware claim. Both production builds report R530. Menu snapshots match R529. All 269 original dispatch guards are preserved; 936/942 pre-existing C/header/include files byte-identical, six modified, none removed. Layout guard passes.

Reproduce with the user's ROMs (not bundled):

```
make -j4 all
make check-bzt-layout
export ZT_ROM=/path/to/retail.bin BZT_3M=/path/to/july.bin
bash verification/r530/run_postray.sh
bash verification/r519/run_tests.sh
```

Final complete regression runner exit: 0. Both compiler runs passed native sound option toggles, bot melee/ammunition goals, live death/respawn, stairs, elevators and triangle routes.
