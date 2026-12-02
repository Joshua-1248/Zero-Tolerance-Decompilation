# Start here — R505

Put your original ROM beside `zt_pc` or `zt_pc_clang` and launch the program. The startup selector offers Zero Tolerance and Beyond Zero Tolerance. Zero Tolerance retains the existing R504 frontend and gameplay. Beyond currently shows a clear prototype development-status message; its native campaign is not playable yet. ROM detection is exact by size and SHA-256, independent of filename. No ROM is included.

```
./zt_pc
./zt_pc --campaign zero --rom '/path/to/Zero Tolerance.bin'
./zt_pc --campaign beyond --rom '/path/to/Beyond Zero Tolerance (Prototype).bin'
```

The Beyond diagnostic returns 9 for a recognized prototype, rather than silently running the retail game. `make -j2 all` builds both Linux compilers. `beyond_zero_tolerance/` contains the separate source and relocation audit; `R505_STATUS.md` records tested scope and blockers. See `START_HERE_R504.md` for prior multiplayer and video configuration features.
