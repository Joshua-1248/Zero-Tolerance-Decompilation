# Start here — R311 experimental Extended Inventory

1. Extract the complete ZIP. Place your verified original Zero Tolerance ROM beside the executables. No cartridge image is bundled.
2. Run `zt_pc_r311_gcc` or `zt_pc_r311_clang`. The old `zt_pc` and `zt_pc_clang` remain R301 rollback executables.
3. Open F12 > Enhancements > Extended Inventory (experimental, next launch). Set On and quit/relaunch the same R311 binary.
4. Start a fresh game. The additional slots begin empty. Cycle through all 15 slots with the normal next/previous controls (previous requires Modern Controls). Five are visible at a time and scroll individually; no pages.
5. Set Off and restart to use original inventory capacity. Do not use the old Genesis password to retain the expanded bank; the PC continuation helpers are not connected to the live password screen yet. This is an experimental playtest build, not a completed release. Report any fault, incorrect icon, missing equipment, or unexpected behavior.

See R311_STATUS.md for tests, limitations, and build instructions. `make r311-candidate` builds the new candidates. The old `make all` builds the unhooked game.
