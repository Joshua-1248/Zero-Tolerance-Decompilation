# R370 — Optional extended menus and multiplayer foundations

## Delivered

Production host enhancement: F12 > Enhancements > Extended Main Menu / Multiplayer (off by default). Enable it to expose the supplementary F2 entry on the original title and Options screens. This is a host-rendered entry and hotkey, not a change to the retail cursor list or menu code. The same setup is accessible through F12. Co-op/Deathmatch, level slot ($00–$2F), one to four local humans, zero to 32 bots, five individual roster character selections, spycam setting, and Deathmatch-only score/time limits are persisted in `zt_multiplayer.cfg`. Limits are adjustable in increments of five (zero means unlimited). Esc returns to the previous screen. Start Multiplayer is explicitly disabled pending a native gameplay adapter. The existing original single-player and link-mode menus are preserved.

New `new/multiplayer/zt_multiplayer.[ch]` is a host-only module with a coordinator for one world per visited level, persistent per-participant state, one tick per occupied world, failure-atomic destination attachment before source detachment, independent viewer frames, cross-level spycam subject selection, match scoring/timing, and full-frame 1–4 view composition. Two views are side-by-side; three/four use quadrants (unused fourth pane is black). It also provides a 32x32 passability-grid route planner and a same-level, visible, aimed, hostile, armed firing gate. These are backend contracts and isolated tests, not playable multiplayer or full AI. No external game assets or game-specific logic were imported. Limits, layouts and roster configuration are initial host decisions.

## Verified

- GCC and Clang production builds succeeded (`make -j2 all`); both report R370.
- Both compilers passed strict host module tests and fatal-on-error ASan/UBSan checks: 36 participant ownership and level moves, retained level state, one tick per occupied world, cross-level spycam, transactional attachment failure, failed render atomicity, score/time limits, teardown, 1–4 layouts, 1024-cell route grid and firing gates.
- Both Xvfb retail-ROM tests passed: enable enhancement through F12, set Deathmatch, map, humans and bot character, verify persisted config, open/close title F2 setup, open/close original Options F2 setup and exit cleanly. First test attempt failed due to absent Xauthority file; fixture was corrected to use the unauthenticated local Xvfb display. Screenshots and successful logs included.
- Four separate native runtime contexts initialized on slots $00, $15, $20, $22 using controlled roster-stage selection. With the retail ROM and no no-clip, each advanced 120 ordinary controller-input VBlanks; interleaved and serial state digests agreed for all four, and GCC and Clang agreed. All four real VDP frames were composed pixel-identically into 640x448 quadrants. This test does not model same-level shared actors, actor transfers, shared pickups or damage.
- Original ROM SHA-256: 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb (not distributed).
- Compared 5,223 inherited files by SHA-256/size against R369. Before README update, 5,217 unchanged; after README update, 5,216 unchanged. Only Makefile, README, three host C files (GUI, main, crash banner) and two binaries changed. All 59 original_c files, generated CPU, renderer, sound and inventory/save source remain byte-identical.

## Reproduce

```
make -j2 all
make test-r370-multiplayer
make -j2 build/test_r370_world_instances_gcc build/test_r370_world_instances_clang
./build/test_r370_world_instances_gcc '/path/to/Zero Tolerance.bin'
./build/test_r370_world_instances_clang '/path/to/Zero Tolerance.bin'
python tests/test_r370_menu_x11.py '/path/to/Zero Tolerance.bin' build/zt_pc verification/r370/gcc
python tests/test_r370_menu_x11.py '/path/to/Zero Tolerance.bin' build/zt_pc_clang verification/r370/clang
```

X11 fixture requires Xvfb, Python Xlib, Pillow. `verification/r370/` holds logs and screenshots.

## Outstanding

The retail runtime owns one player in each native world. Implement a real multi-participant native state adapter: actor state capture/restore, shared world memory ownership, source-backed PvP damage and pickups, elevator/stair transitions (including group arrivals), per-player controller bindings and independent view/HUD render, spycam bindings and live renderer, real bot observations/route/weapon/health/supply/team/objective decisions through native commands, scoring, respawn and multiplayer lifecycle. The current planner is limited to BFS and fire permission, not full bots. No match can start in this revision. No online mode implemented. No physical hardware or full single-player gameplay regression performed this revision. No original source or save format change.
