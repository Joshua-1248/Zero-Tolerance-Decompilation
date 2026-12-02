# R345 — 30 Hz yellow automap cadence

R344 baseline. Enhanced source-backed automap service and legacy pixel cache use `vblank / 2` rather than `/ 4` (30 samples per nominal 60 VBlanks). Shared slot helper is used by the Modern Controls zoom renderer: successful 5x5/20x20 samples are reused within the slot, with immediate refresh on zoom, level, invalid layout, or quickload. Invalid samples are not retained. Native-layout recognition accepts the retail plane B C000 arrangement as already verified by R342, as well as the older plane A fixture; original 100 name-table words are still checked. The original marker blink phase remains `/4`, and texture/AI/gameplay cadence is unchanged. Smooth Presentation OFF preserves the native 10x10 original presentation, while zoomed views still sample at 30 nominal Hz. At low frame rates or virtual-clock stalls some samples may be missed; no catch-up rendering is performed.

GCC and Clang production builds and focused cadence tests passed: both layouts, 30 per 60 VBlanks, repeat calls, floor/layout invalidation, unchanged blink phase, scratch-only writes, off bypass, and both zooms at simulated 60/120/144/240 Hz. Existing R344 2,000-case pixel differential passed on both compilers. Actual retail ROM and recovered quicksave Xvfb regression passed on both: all zoom levels, F12 rebinding and persistence, clean shutdown, unchanged save. Physical GPU/gamepad not tested. No original C, generated CPU code, inventory code or save serialization changed. Original spontaneous crash not reproduced by this test. See verification/r345.

Focused test (substitute clang as needed):
```
gcc -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc -Ioriginal_c -ffunction-sections -fdata-sections tests/test_r345_map_cadence.c src/native_game_r158.c src/native_present_r158.c -Wl,--gc-sections -pthread -lm -o /tmp/zt_r345 && /tmp/zt_r345
```
