# RE #19 R544 — recurring July prototype gameplay

R543 stopped after the first ordinary gameplay loop. R544 resumes the real `$13E0` loop entry in region zero and consumes the previous frame's DMA list. It keeps the existing common R40 queue consumer, native VDP, audio, player collision, native HUD, host input/configuration and F12 overlay. No second multiplayer runtime. Original retail native CPU and original C files are unchanged.

## New implementation
- Original `$1402..$144E` periodic background scroll update; `$14A8..$1662` signed scroll delta and the two VBlank/column-refresh branches. The BZT-specific adapter uses the common native VDP implementation. The unchanged-heading path retains `$166C`; rotation resumes at `$1688` without repeating that scroll write.
- `$169C` populated DMA queue uses the same original R40 consumer as retail, with a checked queue terminator, descriptor register words, source/destination bounds and exact transfer count. The same native VDP DMA engine transfers weapon tiles and sprite list payloads. The original Z80 request/release handshake remains; timed busy retry is not implemented.
- `$12A26..$12A66` idle weapon dispatcher and initial-roster idle callbacks for types 0, 8, 12. Weapon raise timer and the original idle sprite descriptors. Fire/active callback/selection paths remain guarded. The original queue layout is shared; BZT-specific idle callbacks and rotation are currently narrow revision-specific adapters, not yet factored into a single common retail/prototype implementation.
- X11 resumes only a valid `$13E0` boundary, redraws during gameplay waits, retains shared F12 pause/overlay behavior and reports unsupported PCs in the window title. Other boundary PCs stay frozen; no fabricated gameplay work is performed.

## Verification (per compiler)
- 320 completed ticks, 64 for each of five characters, using idle, movement, turning and strafing; 145 changed scroll values; 3,261,232 prior raster and queued DMA payload bytes compared against exact RAM/ROM sources. All five weapon-raise timers reach zero. Same results GCC and Clang.
- 55 first-frame input tests, 45 supported paths, 10 vertical-movement guards, 38 unsupported-state guards, 5 cold starts, 2,048 inventory animation combinations. Audio PCM, Music/Voice settings and shared keyboard/ROM identity pass.
- Production X11 F12 tested on actual running July campaign on both builds, including pause overlay and resume. Sustained input subsequently reached the unsupported renderer boundary `$8B50` after 34 GCC/37 Clang ticks (wall-clock test; not deterministic input schedule). Real audio output unavailable (ALSA no device). X11 test emitted a BadWindow warning from the synthetic Escape release after the window closed, exit status zero. No claim of general continuous playability. Retail live multiplayer and June gameplay not replayed this revision. No physical controller/GPU testing.
- Original ROM identities and selected opcode spans audited. These are native integration tests with byte comparisons, not complete differential emulator traces.

## Next
Recover renderer continuation `$8B50`, active actor processing/spawning, combat callbacks, periodic special equipment overrides, vertical wall spans, map recenter, then June native gameplay and shared live multiplayer. Both BZT prototypes still use the shared host configuration and multiplayer setup but live prototype matches remain guarded.

## Rebuild and test
The existing generated common engine objects were inherited from the prior workspace; all changed translation units were rebuilt and complete production executables relinked with GCC and Clang. Full source and Makefile retained. ROMs not distributed. See R543 rebuild prerequisites. With the private ROM environment variables set (`BZT_3M`, `BZT_JUNE_ROM`, `ZT_RETAIL_ROM`), use `python3 verification/r544/build_all.py gcc test_r544_recurring test_r543_bzt_motion test_r543_beyond_cold test_r543_hud_leaf test_r543_bzt_audio test_r543_bzt_host_options test_r542_shared_host` and repeat with clang. Run the new X11 script under Xvfb with binary and July ROM paths. See verification/r544 logs and SHA256 list.
