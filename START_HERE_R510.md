# R510 — Start here

Place your original Zero Tolerance ROM and/or supported Beyond Zero Tolerance prototype ROM beside `zt_pc` or `zt_pc_clang`. Start the executable and choose a campaign. Beyond now opens its real native main menu; Up/Down chooses Start or Options, Enter accepts, Esc closes. The menu is a development boundary; neither Start nor Options is implemented beyond native confirmation yet. Zero Tolerance continues to use its existing native port.

Explicit launch: `./zt_pc --campaign beyond --rom '/path/to/Beyond Zero Tolerance.bin'`

Headless identity/map check: `./zt_pc --beyond-probe --rom '/path/to/Beyond Zero Tolerance.bin'`

Headless native menu frame: `./zt_pc --campaign beyond --rom '/path/to/Beyond Zero Tolerance.bin' --dump-menu-frame menu.ppm`

Rebuild: `make -j2 build/zt_pc build/zt_pc_clang`. For tests set `ZT_ROM`, `BZT_3M`, `BZT_JUNE` to external ROM paths; run `bash verification/r510/run_tests.sh` (Xvfb, Python Xlib and Pillow for window checks). See `R510_STATUS.md` for limitations. ROMs excluded.
