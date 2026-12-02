# RE #11 R271 — coherent wall source-pair intervals across refined rows

Parent R270. User reported prominent vertical strips in the displayed game. This revision prioritizes wall reconstruction instead of expanding sprite transparency. Retail ROM verified SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`; ROM remains external. R263 recovery caveat remains.

## Changes
R269 grouped repeated source pairs by identical visible native texture row, packed value and ownership, and applied the redistribution only to finer samples within that native row. R271 builds horizontal intervals from the captured connected wall geometry and same packed source coordinate, segment, metatexture, pitch and shade mapping. Each destination packed cell independently requires an opaque original pair, verified source row and shade mapping, matching actual VDP ownership and palette for both lanes, no protected pixels, and no actor or skipped-actor provenance. Within eligible cells, the corrected horizontal lane is used consistently across finer texture rows, including finer rows containing other opaque source colors. Transparent source pairs retain the old path. Occluded cells do not receive new writes. No geometry or visibility decisions are changed in the original game. R269 and unenhanced APIs remain callable; R271 is selected only in the optional high-resolution worker when Remove Vertical Striping (3D) is on. Existing RGB post-filter and sprite compositors retained.

## Validation
- Both GCC and Clang full native Linux x86-64 builds succeeded with unchanged flags. `--version` reports R271 for both. All 59 tracked `original_c` files and three generated original CPU source files unchanged against R270. No changes to original assets or ROM.
- `test-r271`, `test-r269`, `test-r270`, `test-r217` pass on both compilers, including actual async worker option switch. Targeted ASan/UBSan tests pass both. Disabled-path comparison against compiled R270 source across 24 synthetic frames: byte-identical SHA-256 `b4e8dc4acd20d4ac1a14c098580a86b934eac1f86a6cce1e6ea5ff0b4b8612dc` (4,423,680 output pixel values per compiler).
- Retail audit all 48 map slots, 30 scenes each, both compilers: 1,440/1,440 exact original raster replays, 1,440 actual matching VDP audits, 191,873,742 mutually nonzero overlay samples, 1,822,923 changed wall samples across 1,126 scenes in 43 slots, all differences verified in original wall-owned nonzero palette cells. Same-segment horizontal color transitions in the mutually valid wall overlay: 17,275,297 -> 16,771,853 (503,444 fewer, ~2.9%). GCC/Clang per-slot results identical. This is a pre-postfilter overlay measurement at 768x240, not an exact count of visual stripes eliminated or a complete playthrough. No change to live RAM during original raster replay.
- Xvfb 2560x1440 smoke tests without optional striping enabled: 12/12 completed high-res and smooth replay samples per compiler, 60 repaint requests each, zero missed stabilized deadlines in sampled diagnostics.

- Additional GCC Xvfb run with saved Remove Vertical Striping (3D) enabled: 12/12 high-resolution and smooth samples, nonzero destripe activity, no missed stabilized deadlines.

## Limits
The supplied screenshot's exact pose/settings were not reproduced. The improvement is measurable but not proof that the reported artifact is fully eliminated. Untraced/native fallback, wall transparency, packed sprite cases, source projection beyond verified repeated pairs, and post-filter behavior remain open. No performance benchmark of the new wall interval computation. Keep both Window-Resolution 3D and Remove Vertical Striping (3D) enabled for this path. The original path is kept intact.

## Binaries
GCC `zt_pc`: 17,577,296 bytes, SHA-256 `0d2a50992a2b90427a831c760666b6e63f27a22c191f82973675be2fca08f072`.
Clang `zt_pc_clang`: 12,898,480 bytes, SHA-256 `0b3b47ef48caa3cf5d63982604a2f6cc39227514d81030fcab656e9c0e454dcf`.
Launch with `./zt_pc --rom '/path/to/Zero Tolerance.bin'` or the Clang counterpart.
