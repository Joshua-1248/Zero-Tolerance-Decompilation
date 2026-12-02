# Start here — Zero Tolerance RE #8 R184

Latest source release: **R184**, direct descendant of R183 (`d2bae7b`).

- `build/zt_pc` — Linux GCC build.
- `build/zt_pc_clang` — Linux Clang build.
- `R184_STATUS.md` — changes, tests and remaining 1:1 parity limits.
- `tests/test_r184_interlace_mode2.c` — ROM-independent Mode-5 interlace 2 regression.
- `make -j2 all` rebuilds both variants; `make test-r184-im2` runs new tests.

Run with your own original retail ROM. No cartridge data is included.
The R176 experimental Window-Resolution 3D option and all earlier host
features remain intact; this change is specifically about original VDP fidelity.
