# Zero Tolerance RE #9 — R230: observed shading and independent presentation continuity
Parent: R229 `114b35d`.

User verified that the wide first-person viewport now stays enhanced, but reported incorrect lighting/fog and intermittent Smooth Presentation. Preserve R229's live trace and asynchronous performance architecture.

## Implemented
- Wall columns capture the actual shading mode from the first original texture-store instruction, not the projected-height/clipping heuristic or nominal dispatch table. The 420 A3-indexed shade-store instruction addresses are derived from the unchanged generated original code. For those stores, capture the actual A3 lookup table; for direct stores, use identity. Do not publish a valid column until a texture store has been observed. One table capture per accepted column.
- Independent presentation uses the newest valid completed snapshot on a positively identified playfield even if an older snapshot happens to match current VRAM exactly. Older matching raster remains available to the legacy exact path.
- Independent smooth interpolation uses completion times consistently, rather than changing its interpolation origin when the snapshot subsequently becomes visible via DMA. The legacy displayed-raster interpolation retains its previous behavior.
- If the selected snapshot has no live geometry, reuse a verified earlier trace for up to six VBlanks, with matching level and generation and no future scene. Existing compatible high-resolution viewport cache is preserved.
- Window title adds Smooth replay/fallback status and cumulative scratch failures/timeouts. This reports the scratch presentation stage, not the measured rate of distinct interpolated high-resolution frames.

## Verification
- `make -j4 all test-r206-original test-r229 test-r215 test-r217 test-r209 test-r223 test-r224` exit 0, 7 focused regression targets, 60 PASS log entries (overlapping fixtures). Freshly linked optimized GCC/Clang executables both identify R230. Existing optimized generated objects reused, not older executables.
- Actual original $CCB6 fixture exercises shaded six-row and direct close-wall stores. Additional synthetic table dispatches at the 80-row threshold and with the nominal direct table selecting a shaded scaler prove actual-store classification. These synthetic entries do not prove the retail ROM's table contents. The generated comparison at $CE4C/$CF8A uses CC_HI despite the bhis annotation; this remains a separate original-translation audit item, not modified here.
- Live-source fixture verifies monotonic source selection when older VRAM exactly matches, bounded fallback, and camera x=40 before and after the visibility event, then x=50 on the next VBlank. Original live-trace raster/DMA parity tests pass.
- Host ASan/UBSan on original wall observer and asynchronous scratch-worker fixtures with both GCC and Clang; all four completed with no reported sanitizer findings. Generated original test objects not instrumented.
- All 59 tracked original C files and three generated original translation modules unchanged.

## Limits
No retail ROM was available. This is not proof that the reported in-game fog is now exact or that Smooth Presentation is consistently active in retail gameplay. The renderer can still fall back if replay times out or faults; no new performance/FPS claim. Independent interpolation is bounded by completed original snapshots and the asynchronous worker; it is not a guarantee of host-refresh-rate scene generation. 15 Hz automap, 10 Hz AI scheduling, 15 Hz animated textures unchanged, including previous limitations. Original source and enhancement-off rendering preserved. Focused sweep, not the full hardware regression suite.
