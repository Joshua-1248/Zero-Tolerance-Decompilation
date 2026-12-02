# Zero Tolerance — RE #9 R211: Window-Resolution 3D palette provenance

Parent R210 `32cb56f`. Host-side changes only; no retail ROM loaded or included.

## Implementation

- The VDP snapshot compositor exports the final visible opaque Scroll B raster byte and exact CRAM index together. Plane A, non-raster tiles, sprites, disabled display, left-column blanking, shadow/highlight and interlace mode 2 invalidate the ownership metadata. Original RGB compositing and historical owner-only callers are unchanged.
- Live window-resolution wall and actor overlays select the correct palette from the metadata and validate both the original color index and the RGB value against the traced raster. The RGB-only conservative fallback remains available for historical fixtures. In the synthetic duplicate-palette wall case, R210 rejected all independently changed samples; R211 produces 1,281 changed pixels. Actor fixtures retain 1,018 changed pixels using an exact palette bank with duplicate RGB entries.
- Cache invalidation now includes a 64-bit hash of VDP VRAM, CRAM, VSRAM, registers, active SAT cache and field selection. Same-color layer/palette changes invalidate the cached overlay even without a new game tick or VBlank. CPU-only timing changes do not invalidate it. Static frames may reuse the cache. This adds a hash scan to each enabled overlay draw; no live performance benchmark was performed.
- Original 15 Hz automap/texture and partial 10 Hz enemy AI scheduler from R210 retained, with no new timing changes. Existing native-resolution geometry/visibility masks remain conservative.

## Verification

Final command: `make -j8 all $(cat R211_REGRESSION_TARGETS.txt) R158_GEN_CFLAGS="-O0 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc"`.

Exit 0; 75 distinct ROM-independent targets, 179 PASS log entries (overlapping assertions); see R211_REGRESSION_LOG.txt. Both freshly linked x86-64 Linux executables report R211. Unchanged generated objects reuse reduced optimization settings from R196/R208. All 59 original_c files and the three original generated game/view/Z80 translations unchanged versus R210. Host ASan/UBSan passed under GCC and Clang for the expanded R205/R206 fixtures (four runs, eight PASS entries). The first cache regression accidentally compared unrendered padding; corrected it to compare only the 32x8 rendered region, then reran the complete suite successfully. No retail-ROM or live X11 gameplay/FPS verification.

## Limitations and next steps

This is not a complete high-resolution renderer. Wall and actor silhouette coverage still depends on the original raster, and unsupported wall geometry, sky, floor/ceiling and weapon rendering remain at native resolution. The overlay correction addresses a demonstrated palette ambiguity, not every possible live rendering failure. Other map markers and discovery remain tied to gameplay; AI catch-up cannot guarantee exactly spaced 10 Hz execution during long safe-boundary delays; live animated textures may be deferred. Next prioritize independent depth and silhouette coverage and source-backed floor/ceiling composition, plus actual retail-ROM A/B captures. No hardware timing or cadence changes were made in R211.
