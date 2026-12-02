# R319 — Preferences and player pain sounds

Baseline R318. New F12 Preferences submenu; Player Pain Sounds defaults On, toggles immediately, persists in zt_preferences.cfg. Shared sound ID 27 is not globally muted. A source-site scoped local audio filter identifies original unprotected fire damage at $E690 and contact sites $1602C, $196BA, $1A5E0, $1AA10 when the target is local player $FF119C. Enemy attack starts and player melee are not filtered. Original damage logic, link sound messages and original sources retained. Generated hook copy is built by tools/r319_pain_preferences.py.

Both GCC/Clang release builds and Xvfb keyboard menu tests pass. Both targeted original-ROM tests pass 16 scoped contact dispatch cases, two original player melee starts, fire damage health 100 to 84 in either setting, other sound and config checks. Tests use detached CPU/RAM and a mock audio backend for dispatch; not full enemy encounters or an audible playback test. Further dynamic call-site audit and natural gameplay testing remain possible. No save-state implementation in this revision.

Reproduce targeted tests: `make test-r319-pain ROM=/path/to/retail.bin`. Menu regression: tests/test_r319_menu_x11.py. Logs under verification/r319.

Default-preference/disabled-enhancement parity (`make test-r319-off ROM=...`): both compilers match R318 hashes across all five characters, 300 VBlanks per character. All 2,968 previous archived file paths retained, including 59 original C/header files and three generated original CPU sources byte-identical.
