# Zero Tolerance — RE #8, R187

R187 continues R186 `b4f341e` with **Genesis sprite X=0 mask carry across a saturated preceding scanline**. The original recovered 68000/Z80 game code remains unchanged; all existing PC enhancements are retained.

Read `R187_STATUS.md` for technical details, hardware references, tests and limitations.

```sh
make -j2 all
make test-r187-sprite-mask test-r186-sat-cycles test-r185-budget test-r184-im2
./zt_pc /path/to/user_owned_verified_Zero_Tolerance.rom
# Or: ./zt_pc_clang /path/to/user_owned_verified_Zero_Tolerance.rom
```

The two rebuilt Linux executables are in the project root. Full Git history is in `.git`. **No retail ROM is bundled.**
