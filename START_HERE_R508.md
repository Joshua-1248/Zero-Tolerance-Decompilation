# R508 — Start here

Both GCC and Clang Linux binaries are freshly relinked: `zt_pc`, `zt_pc_clang`. Make executable if necessary (`chmod +x zt_pc zt_pc_clang`), place your original ROM(s) beside the executable, then run `./zt_pc`. Zero Tolerance remains playable as before; Beyond Zero Tolerance remains a development diagnostic. No ROM is included.

Both Beyond ROM profiles remain fingerprinted by SHA-256. Native implementation: `beyond_zero_tolerance/source/`. See `R508_STATUS.md` and `beyond_zero_tolerance/research/R508_FRONTEND_GRAPHICS.md` for verified original addresses and boundaries. For reproducible tests, build with `make -j2 build/zt_pc build/zt_pc_clang` then set `ZT_ROM`, `BZT_3M`, `BZT_JUNE` to the three external ROM paths and run `bash verification/r508/run_tests.sh`. Requires GCC, Clang, OpenSSL, X11, Xvfb and Python Xlib for GUI testing. Neither the native fade nor a full playable Beyond campaign is included in this revision.
