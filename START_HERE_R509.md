# R509 — Start here

Both Linux binaries (`zt_pc`, `zt_pc_clang`) are included. Place external original ROMs beside the program or use the existing command-line ROM options. The startup campaign selector is retained, but Beyond still enters a development diagnostic. The new native menu fade/drawing/input routines are separately testable; no playable Beyond campaign yet.

Build: `make -j2 build/zt_pc build/zt_pc_clang`. Set `BZT_3M` and `BZT_JUNE` to the 3 MiB and June ROM paths and run `bash verification/r509/run_tests.sh` for both compilers. See `R509_STATUS.md` and `beyond_zero_tolerance/research/R509_MENU.md` for original boundaries and limitations. ROMs excluded.
