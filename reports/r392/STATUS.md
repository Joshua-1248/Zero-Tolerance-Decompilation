# R392 — Per-participant native HUD and six-position multiplayer automap

Continues R391. Standalone saved-floor X11 preview, not the production multiplayer launcher. Original gameplay source and production executables are unchanged. Existing R391 preview source is retained. R392 adds `new/multiplayer/zt_mp_hud.[ch]` and `zt_mp_preview_r392.c`.

## Implementation

- Independent 320x224 native frame per viewer. Original scene raster, saved character chassis, original D98E health-tile routine on isolated untimed VDP/RAM, exact R312 five-slot inventory graphics and quantity digits, original 108D6 inventory SAT descriptor generation, and native map tiles and player/heading markers. The selected grid is centered, as in the original ordering. Defeated participants display zero health. The SAT is rebuilt from the native inventory and player-marker records, not copied from another participant. Sprite links are reconstructed for the new list. No live CPU advancement or mutation of source RAM or VDP in the rendering adapter. Validated same-map/floor and same saved character only. Source must be parked at a supported native gameplay layout, with no active DMA or queued writes. Malformed inventory permutation and unsupported layouts fail without publishing output.
- Spycam changes both native view and dynamic HUD to the observed participant. The saved HUD chassis, portrait, radio/objective text and other unimplemented static or stale display areas remain from the source template. Native first-person weapon sprites, remote participants, full radar actor-marker behavior, complete HUD animation, independent character templates and expanded inventory are not implemented. No claim of full visual parity.
- Original-style R388 automap renderer connected to the preview: 10/15/20/25/30/32 cells. F5/F6/F7/F8 cycle the zoom for local viewers 1/2/3/4, wrapping to 10 cells after 32. This is a new preview-only keyboard binding, not the production rebindable automap controls; custom Spycam settings could conflict with these keys. Zoom is per viewer and follows the observed participant's map. The existing R388 production Smooth Automap remains intact; smooth-mode preview integration is not part of R392.
- Full native aspect ratio retained in each split-screen tile at 2x display scale. Diagnostic HP/ammo/score/map labels remain beneath the native frame. Audio, weapon switching, keyboard/controller and lifecycle logic inherited from R391.

## Verification

Both GCC and Clang built the new adapter, preview and test with strict warnings; used recovered same-compiler CPU/view/Z80 objects. The original ROM SHA256 is 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb. Each compiler passed 101 health values and a defeated-zero case against independently calculated original table words; 1,024 map positions (100 tile words each) and native player marker checks; inventory graphics and quantity checks for two independent participants; five zoom-level comparisons (all non-map pixels identical); independent full frames, deterministic repeated renders, split composition, original state preservation and invalid-state rejection. These are controlled presentation tests on the actual saved floor, not a campaign run. Initial fixture build failure was an invalid hexadecimal preprocessing token; corrected and retained the log.

Both compilers passed 180-tick X11 sessions with two independent keyboard participants moving, firing, switching Spycam, and only P1 reaching the 32-cell zoom. Three native audio commands dispatched per run; synthesis enabled, output muted. Each compiler also completed 30-tick four-human Deathmatch and one-human/one-bot Co-Op idle smoke sessions. No claim that the idle Co-Op fixture demonstrates bot kills. No physical controller/speaker testing or new full native gameplay regression in this revision.

## Launch

```
make -j2 build/zt_mp_r392_gcc build/zt_mp_r392_clang
./build/zt_mp_r392_gcc '/path/to/Zero Tolerance.bin' '/path/to/zt_quicksave.dat' 2 0 dm
```

Or run the corresponding prebuilt executable from the standalone preview ZIP. Args: ROM, quicksave, humans 1–4, bots 0–32, dm/coop, optional tick cap. Prior R391 controls and environment options retained. F5–F8 cycle the respective viewer's automap zoom. Escape quits. The source quicksave and ROM are read-only and not distributed.

```
make test-r392-hud ROM='/path/to/Zero Tolerance.bin' SAVE='/path/to/zt_quicksave.dat'
ZT_MP_MUTE=1 ZT_AUDIO_DEVICE=null xvfb-run -a python3 tests/test_r392_preview_x11.py ./build/zt_mp_r392_gcc '/path/to/Zero Tolerance.bin' '/path/to/zt_quicksave.dat'
```

## Remaining

Native first-person weapon graphics, remote-player sprites, full independent HUD/character templates, other weapons and expanded inventory, retail pickup/spawn coverage, native level loading/travel and production menu integration. The experimental preview is not the complete multiplayer game. Existing production binaries remain R388. This is a verified partial continuation focused on presentation rather than a finished multiplayer release.
