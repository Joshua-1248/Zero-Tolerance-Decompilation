# R334 — Live combined no-clipping / renderer regression

Parent R333. No production code or executable changes; the standard binaries remain R330 (`zt_pc`, `zt_pc_clang`). Exact retail ROM SHA-256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb (not bundled).

New test `tests/test_r334_noclip_render_x11.py` uses the actual X11 binaries with an isolated working directory and executable copy, Xvfb, and synthetic keyboard inputs. Config enables no_clip, invincibility, Extended Inventory, Responsive Movement, Window-Resolution 3D, Smooth Presentation, stabilization and Modern Controls. HD replacements are disabled. One original campaign is launched from the original menus. Three window sizes (1280x896, 1920x1080, 960x672) receive five 1.2-second movement/turn combinations, two inventory inputs, F5, an additional 1.2-second combined movement, and F9. Both compilers pass all three save/load operations, confirm a nonempty save file and positive 3D column and changed-pixel title samples. Each session has 31 settings diagnostics. No native game stop, process exit or crash report during the observed test. GCC reports one scratch failure/timeout in the first sampled title; subsequent sampled titles show zero. Clang samples show zero. This is not an exhaustive failure count. Logs are `verification/r334/live-{gcc,clang}.log`; exit files contain 0.

Initial test erroneously set ZT_RENDER_PROFILE=1 while requesting a Quicksave. `safe()` in `src/native_quicksave_r320.c` rejects `g->r218_profile`; `src/native_game_r158.c` sets it from this environment variable. Both original attempts rejected saving, not a crash. The initial failed test logs `verification/r334/{gcc,clang}.log` are retained, with exit files. Their tail confirms actual nonzero projected renderer samples and zero scratch failures/timeouts in those particular intervals. Normal regression deliberately unsets the profiler, which is not enabled in ordinary play. No production change to the guard.

Run separately for each executable (requires Python/Pillow, Xvfb, libX11, libXtst, xwininfo):
```
python3 tests/test_r334_noclip_render_x11.py /path/to/retail.bin ./zt_pc
python3 tests/test_r334_noclip_render_x11.py /path/to/retail.bin ./zt_pc_clang
```

Limitations: one starting campaign, controlled inputs rather than a full campaign or all maps; no physical gamepad, audio output, or visual pixel-perfect assessment. No independent coordinate check in this live test; R333 covers controlled wall/boundary checks separately. Inventory input delivery is exercised, not each resulting slot's contents. Save/load success uses the runtime messages, not a deterministic state digest (R332/R333 cover replay separately). No fresh production build. All historical source and binaries retained. No specific user crash reproduced.
