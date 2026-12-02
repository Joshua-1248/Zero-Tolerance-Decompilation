# Start here — Zero Tolerance RE #8 R185

**Git parent:** R184 `f357598`. **R185 focus:** original Genesis sprite-pixel limit when invisible X=0 sprites appear in the SAT chain.

- Read `R185_STATUS.md` for the change, test matrix, and remaining accuracy limits.
- Use `zt_pc` for GCC or `zt_pc_clang` for Clang on Linux; supply your legally obtained original cartridge ROM using the normal project startup procedure. No ROM is bundled.
- `make -j2 all` rebuilds Linux executables.
- `make test-r185-budget` tests both compilers without a cartridge, in H32/H40, Mode 2/non-Mode 2, and normal/shadow-highlighting paths.
- All recovered original game routines remain unchanged. F12 enhancements, audio and presentation options are retained.
- The complete source ZIP contains the `.git` revision history.
