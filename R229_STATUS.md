# Zero Tolerance RE #9 — R229: live original-render trace
Parent: R228 `95a1263`.

## Why this revision is different
The user reports that the 256x80 native first-person viewport (the wide screen, not the HUD) still looks native-resolution. R228 continued to depend on a second, time-limited original renderer execution for geometry. R229 captures the actual gameplay wall/actor projection and raster-write data during the original rendering call, so a failed/late scratch render no longer necessarily deprives the compositor of geometry. No generated translation or original C module is changed. The existing CPU raster callback is wrapped only during a requested live trace; its hardware deadline is preserved separately and restored for bus waits. The original trace is published only when its render snapshot is complete. GUI uses an independent cache, so fallback cannot corrupt the scratch worker's accepted result. Smooth Presentation still attempts its original asynchronous replay; high-resolution compositing still runs on its asynchronous worker.

## Verification
- Fresh GCC and Clang optimized executable links, both report R229. Unchanged optimized generated objects are reused, not old executables.
- Actual unchanged original `$CCB6` wall routine executed with synthetic ROM artwork through the production live observer: 3 accepted wall columns, 6,400 independently sampled output pixels, 4,821 changed pixels per compiler. Original RAM, VDP state, instruction count (1,383) and modeled cycles (11,892) equal the observer-disabled run. No scratch renderer invoked for this fixture.
- 65,536-word DMA test with live observer armed: 14 VBlanks, 1,671,352 wait cycles, same CPU/raster/IRQ deadlines, VRAM and audio clock as observer-disabled path.
- Actual GUI asynchronous overlay routes the selected live trace even when the scratch cache is marked invalid; both compilers pass. This test uses synthetic trace/VDP data.
- 11 focused regression targets completed; 60 PASS lines in the first run, plus final GUI rerun including two new live-route PASS lines. Not a complete sweep of all hardware tests.
- New live observer tests pass with combined ASan/UBSan in the host sources under both compilers; generated objects are not sanitizer-instrumented.
- 59 original C files and all three original generated translation modules unchanged. No retail ROM included.

## How to verify in gameplay
Enable Window-Resolution 3D in F12 Enhancements. R229's window title updates once per second and reports the compositor state, accepted wall columns, actual changed output pixels, and live-trace or scratch source. A zero changed-pixel count or waiting/fallback state is not success. `ZT_RENDER_PROFILE=1 ./zt_pc 2>zt_render_profile.log` provides deeper diagnostics. Smooth Presentation can be switched off to isolate the live trace path; the requested timing clocks retain their prior behavior only when Smooth Presentation is on.

## Limitations
The retail ROM and the user's live environment are not available for verification. This fixes a demonstrated dependency on scratch replay, not proof that every gameplay scene is enhanced. Native visibility/geometry restrictions and unsupported layers remain; source snapshot, palette, and scene compatibility guards can still reject frames. Live observation adds some work to the game thread when 3D is enabled; its actual gameplay CPU cost has not been measured, and no performance claim is made. Smooth Presentation still relies on scratch replay for interpolated camera poses; the live fallback itself does not interpolate. The 15 Hz automap, 10 Hz AI scheduler and 15 Hz texture clock are unchanged with previous limitations.
