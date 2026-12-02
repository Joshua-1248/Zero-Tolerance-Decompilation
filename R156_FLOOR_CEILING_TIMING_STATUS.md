# Zero Tolerance — RE #7 R156: R155 floors/ceilings and host timing separation

**Baseline:** R154 Git revision `09c11f9`. **Status:** native C development build; NOT an original complete/playable Sega Genesis game or a 1:1 Genesis renderer.

## R155 carried forward — untextured first-person planes

- Added `src/native_planes_r155.[ch]` and its regression suite.
- Original raster reference 128×80, original 80-byte packed 4-bit fallback at ROM `$D074`; sample/index checks passed for the exact retail ROM.
- R155 palette-indexed blue ceiling/brown floor dither shading is **PROVISIONAL**. It is not a byte-for-byte recreation of the unrecovered VDP/floor algorithm; the development palette itself is not proven to be the original gameplay CRAM.
- Preserved R154's exact retail 32×32 wall texture decoding and 4×2 wall metatexture selection.
- Added development projected wall vertical factor from original RAM `$FF0E1A`; this projection remains non-authoritative.
- Fixed an out-of-range source texel/framebuffer clipping case at extreme camera heights.

## R156 — separate presentation from movement, AVP-derived Smooth Presentation

**Original references:** `original_c/engine_boot_r7.c` shows an original `$1442` periodic statistic callback on `FF0EB6 & $003F`, not a general game-wide 15 Hz limiter. `src/native_original_vblank.c` has the recovered partial VBlank implementation. The full gameplay scheduler is not recovered. The previously active R154/R155 frontend accidentally drove its provisional player movement slice on *every* host 60 Hz frontend cycle. That coupling is removed.

- `src/native_host_timing_r156.[ch]`: deterministic 60 Hz **host VBlank-phase clock** for development scheduling; 15/20/30/60 Hz selectable provisional movement *slice* cadence. Default 15 Hz is a **development choice**, guided by observed feel, **NOT** a verified original Genesis rate. Gameplay systems other than movement are not ready for update scheduling; do not invent their rates. Original VBlank IRQ / gameplay frame scheduler are not newly emulated by this host clock.
- Separate AVP/Jaguar-PC-style host presentation rates: **24, 30, 50, 60, 75, 85, 90, 100, 120, 144, 165, 180, 200, 240, 280, 300, 360, 480, 500, 540, 1000 Hz**. Default 60 Hz. These are requested host deadlines and do not force a physical display mode or guarantee that the present renderer can sustain them.
- Smooth Presentation ON by default. Captures actual RAM x/y, view direction and vertical factor at each development movement update. The renderer interpolates these *copies* only at host presentation deadlines, with discontinuity checks (teleports/forced facing/large vertical changes snap immediately). Native RAM, original movement execution, controls, wall texture selection and collision calculations are unchanged.
- F12 -> Host Controls and Video: add Smooth Presentation toggle, PC Presentation Rate selector, and explicitly labeled **DEV movement cadence** selector. Saved to `zt_video.cfg` (separate from unchanged `zt_controls.cfg`). Arrow keys, Enter, gamepad menu navigation and F12/Esc preserved. The new options belong to the PC overlay only, not the cartridge menu.
- Pausing in the host F12 menu discards host scheduling backlog and snaps interpolation poses on exit, so a late host compositor never executes a large burst of movement ticks.
- Legacy API `zt_native_scene_dev_render()` remains exact-authoritative-position and backward-compatible. The new `zt_native_scene_dev_render_pose()` takes an explicit presentation-only view without mutating RAM.

## Verification against original retail reference

- Retail ROM bytes **NOT** distributed; the test ROM was verified as 2,097,152 bytes, SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.
- GCC and Clang `make gcc clang`: PASS. Linux binaries are executable, not read-only.
- Complete inherited `make -j8 test ROM=...`: PASS (exit 0).
- `make test-r154-textures test-r155-planes test-r156-timing ROM=...`: PASS GCC and Clang. R154's 1,228,800 ROM texel checks per compiler and the 48-level scene coverage preserved.
- R155 AddressSanitizer and UndefinedBehaviorSanitizer: PASS for GCC and Clang.
- Original ROM normal-boot/X11 F12 open/dismiss/exit (`test-r152-f12-x11`): PASS both executables.
- New normal-boot/X11 intro -> character select -> provisional level -> F12 changes of smoothing, independent presentation rate and dev movement rate -> resume and exit (`test-r156-x11`): PASS both executables. Real X11 menu saving and reentry checked.
- Exact-pose `zt_native_scene_dev_render_pose()` pixel-identical to old wrapper for authoritative pose; interpolated camera render leaves 64 KiB authoritative RAM unchanged.
- Unmodified source modules (`original_c/`), previous reconstructed game subsystems and release Git history preserved. No ROM or extracted cartridge art is in the release archive.

## Limitations — do not confuse with finished original engine

- Real Genesis gameplay cadence is not yet established; there may not be one universal game FPS cap. Movement 15 Hz is *adjustable, provisional*, not asserted authentic.
- Actor/weapon/audio/animation/AI frame schedulers and all original logic-specific gates must be traced and independently ported once the underlying routines are reconstructed. The scheduler currently implements only the development movement slice.
- Original 3D projection, 16-color CRAM palette, floor/ceiling shade/pattern, sprite overlays, HUD and VDP composition remain incomplete. `ZT_R155_FLOOR_CEILING_PREVIEW.png` shows only provisional visual state.
- 240 Hz or 1000 Hz host presentation deadlines do not guarantee corresponding delivered FPS; renderer/OS/display may skip late slots. No actual Linux desktop hardware 240 Hz benchmark was performed.

## Running

Supply your user-owned verified original `Zero Tolerance.bin` next to either executable, then run `./zt_pc` (GCC) or `./zt_pc_clang` (Clang). F12 opens PC host controls/video. In the original intro use START, confirm an available character; the subsequent scene is still a development-only viewport. Settings: `zt_controls.cfg`, `zt_video.cfg` in current working directory.

The next work should trace true original engine actor/weapon/sprite timing, then replace the still-provisional wall/plane projection with the exact Genesis raster pipeline. Do not tune speeds with presentation refresh.
