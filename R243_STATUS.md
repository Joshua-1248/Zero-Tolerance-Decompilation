# Zero Tolerance RE #10 — R243: verified overlapping actor transparency

Parent: released R242. Original recovered and generated source unchanged. Retail ROM verified (SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`) and excluded from the archive.

## Implementation
- The host original-render observer distinguishes unknown underlying bytes (0), observed pre-actor background (1), and a matching earlier distinct actor's packed store (2). The earlier trace must match the actual RAM byte before the new original store; the normal validated source/shade/store checks still apply. No speculative actor is added.
- The production enhanced actor compositor may reveal that verified earlier actor's native palette lane when finer sampling makes an opaque foreground lane transparent. It does not substitute the wall behind the earlier actor. Existing VDP owner, palette, stale-raster and foreground checks remain. Earlier historical overlay APIs retain their background-only behavior.
- Existing 8 Hz optional selective AI scheduling and 15 Hz opt-in stabilized gameplay unchanged. No changes to original gameplay, wall geometry, controller, audio or startup code.

## Verification
- `test-r243-actors`: actual original EDA0 actor scaler exported from the unchanged production host-adapted translation, with synthetic artwork. Both compilers confirm all 112 overwritten actor bytes match a separately rendered earlier actor raster. Normal/large/clipped/mirrored actor and wall-depth tests pass. The separate legacy unadapted module compilation was interrupted; the production-adapted test was used instead, with unreachable host hooks aborting if called.
- `test-r217`: actual asynchronous GUI compositor. Verified earlier sprite color restored through a finer hole instead of the wall or foreground actor. Unknown overlap and unrelated VDP foreground still protected. Both compilers pass. Recompiling the new fixture with the exact R242 observer and compositor reproduces failure (exit 134 at the new prior-actor assertion).
- GCC and Clang ASan/UBSan GUI fixtures pass, including async worker and overlap regression.
- `test-r242-actor-retail`: 100 byte-exact replayed retail scenes/compiler, 2,653/2,653 opaque native sprite samples, 137 protected samples untouched, and 125/125 synthetic mirrored centers. Retail fixture uses diagnostic ownership from actual packed stores, not a claim of exhaustive sprite overlap coverage.
- `test-r240-retail` and `test-r242-clocks`: both compilers pass, 716/716 combined stabilized gameplay and render intervals at four VBlanks, zero misses, 96 selective AI scheduling opportunities per 720 VBlanks when enabled and zero with Smooth Presentation off. Runtime toggling and previous default-mode fingerprints preserved.
- Freshly built and linked GCC and Clang host executables; verified original translation objects retained with established -O1 profile. GCC 17,448,640 bytes (+120); Clang 12,810,456 bytes (+96). R235 provenance audit passes against uploaded R230, with 62 original files identical and 2,528 distinct original-address routines in each build. All 863 R242 release files retained.

- Final live retail X11 tests at 2560x1440 with saved stabilizer, 240 Hz presentation setting and Smooth Presentation: both passed, 24/24 high-resolution and active scratch replay samples combined; zero reported scratch failures/timeouts and zero missed gameplay deadlines.

## Limits
This is a conservative repair, not a full independent sprite renderer: the revealed earlier sprite lane remains native-resolution; unobserved silhouettes, unknown overwrites and deeper occluded actor layers are not reconstructed. A synthetic overlap test is not reproduction of the user's screenshots. Full campaign sprite/rendering stress and full legacy test suite not completed. No claim of arbitrary subpixel parity or a sustained 240 FPS.
