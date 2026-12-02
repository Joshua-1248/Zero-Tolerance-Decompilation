# Zero Tolerance RE #9 — R208: viewport and independent presentation clocks

Parent: R207 `7a37b2b`. User reported window-resolution 3D not working and insufficiently smooth presentation, requested automap 15 Hz, enemy AI 10 Hz, animated textures 15 Hz only while Smooth Presentation is on.

## Implemented
- R207's active overlay assumed Y=53. The screenshot places the viewport near native Y=40. R208 infers the view's 256x80 location from the original VDP plane-B tile ownership and packed-byte coordinates; requires unambiguous ownership votes. Both wall and actor samplers use the detected origin, and the fitted rectangle follows the native scale. No color-based placement guess.
- Capture pre-render RAM and post-render raster at the original `$16CE -> $B9A6` call; maintain three snapshots. Select by the actual displayed VRAM `$20..$281F`. Smooth interpolation uses render-serial poses rather than later loop-head state. No interpolation between mismatched level IDs. DMA-in-progress stays native.
- Correct window title (old R166 label was stale) and executable version to R208.
- With Smooth Presentation enabled, sample the HUD automap's 80x80 native display region at a 4-VBlank (nominal 15 Hz) cadence. This is visual decoupling only, not extraction of the original map discovery / update logic `$E816`. It cannot synthesize new map state between original updates.
- Animated metatexture list `$23C2` decoded into an independent transactional RAM routine. Keep the shared main-pass counter at original cadence; animation countdown and list writes follow 4-VBlank deadlines, deferred while renderer is active. Out-of-range descriptors fall back to original update path rather than guessing. Nominal 15 Hz on modeled 60 Hz clock; a long render can cause batched updates.
- Selective mobile-actor cadence: `$138F6..$1395C` initialize the first ten 38-byte descriptors beginning `$AB0C`, sharing movement initialization `$139CA`. Gate only living actors with a matching descriptor callback at `$1327A`, within the normal `$131E8` traversal. Leave other callback families and proxy/list maintenance on the original path. One due opportunity every 6 VBlanks (nominal 10 Hz) at safe dispatch boundaries. If the original pass takes longer than 6 VBlanks, missed deadlines are recorded, not replayed by running unrelated actor logic. No claim that every enemy type or state is covered: retail descriptor data and behavior not tested. Original callback countdowns remain intact.
- Smooth off: clock overrides disabled, original texture and actor functions are invoked. Window resolution remains separately selectable.
- The original 59 C files and three original generated translation modules are byte-identical to R207; build-time adapter `tools/r208_adapt_game.py` inserts opt-in call-site hooks in a generated copy only. Fresh Linux executable builds use host optimization -O2 and newly adapted generated game object -O0, as in prior reduced optimization builds.

## Verification
- Both compiler versions of `make test-r208`: three PASS entries each. Texture table writes compared against actual unchanged `$23C2` for five successive calls; synthetic 60-VBlank timing fixture; selectively gated descriptor vs other callback; actual VDP tile map identifies (32,40) and fitted rectangle; correct snapshot chosen while a newer raster is awaiting VRAM; interpolation and DMA exclusion; map display exactly 15 samples in 60 VBlanks and off-mode bypass.
- Existing 72-target ROM-independent R207 suite exits 0 (145 PASS log entries). New test adds 6 PASS entries. These are overlapping regression checks, not actual gameplay performance or complete coverage.
- Retail ROM unavailable; no live gameplay, FPS, all enemy type coverage, actual viewport origin, or high-resolution visual quality certification. Window-resolution remains a hybrid with original visibility masks, unsupported geometry, floor/ceiling, weapons, and sky at native resolution. Do not describe the user-reported failure as conclusively resolved until tested in game. The requested truly independent map logic and exact 10 Hz all-enemy AI remain incomplete.

## Commands
`make -j2 all R158_GEN_CFLAGS='-O0 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc'`
`make test-r208`
Full selected suite is listed in `R208_REGRESSION_TARGETS.txt`; build/test logs are included.

- GCC and Clang host-side ASan/UBSan fixtures: passed (three PASS entries each); unchanged generated modules linked without instrumentation.
