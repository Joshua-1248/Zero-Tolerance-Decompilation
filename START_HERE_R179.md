# R179 start here

Current release: **R179**, direct parent **R178 2eae14f**. For full findings see `R179_STATUS.md`.

- Native Linux builds: `./zt_pc` (GCC) and `./zt_pc_clang` (Clang); use your own retail game ROM.
- Source builds: `make -j4 all`.
- Focused regression: `make test-r179-sat`.
- Original game source unchanged; VDP host adapter only.
- Experimental Window-Resolution 3D remains available and unchanged.
