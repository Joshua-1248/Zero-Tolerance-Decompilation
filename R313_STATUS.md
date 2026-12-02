# R313 — Standard release executables and live carousel regression

Parent R312. Retail ROM external; SHA-256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb.

## Changes
- `make all`, `make gcc` and `make clang` now produce the current inventory-enabled game at `build/zt_pc` and `build/zt_pc_clang`, not the old R301 fallback. Explicit `make r301-reference` builds old reference binaries in `build/reference_r301/` only.
- Standard root executable names `zt_pc` and `zt_pc_clang`, both reporting R313 experimental through `--version`. Removed obsolete R311/R312 and R301 root executables from this release to prevent accidental launch. Historical source and diagnostic tests are retained.
- The R312 centered continuous carousel, private-copy HUD rendering and ammo depletion hooks are unchanged. Original game source remains unchanged. The host uses the same R312 compilation flags; the generated gameplay CPU still uses the diagnostic -O0 profile. No optimization claim.
- New real-X11 keyboard regression starts the original campaign with Extended Inventory On, uses Modern Controls E/R for 15 presses each direction and compares the actual visible top HUD captures; checks wraparound and the exact reversed visual sequence. Also checks process survival and native fault messages. This is a stronger GUI test than R312's menu-only X11 smoke test, but it is not a physical controller test or a full campaign.

## Verification
- GCC and Clang standard executables linked successfully. Unchanged source and generated-code inputs were SHA-256 compared to R312 before reusing existing CPU/library build objects; this was not a fresh clean CPU rebuild.
- Both R313 binaries passed actual F12 toggle, save and exit smoke tests; both passed the 30-keypress X11 carousel test with seven distinct HUD captures in each direction, exact visual return to the start, and reverse-path equality. No native fault observed.
- R312 core regression rerun on each compiler: 300 inventory transitions, 1,500 SAT sprite position checks, 3,855 retail icon/digit comparisons, 70 injected pickups, 26 weapon debits, five complete weapon depletions. Disabled-mode 1,500 VBlank hashes per compiler matched R301. All 59 original source checks passed.
- The precise R311 crash reported by the user is not independently reproduced. Full HD texture combinations, extended password restoration, full campaigns and optimized CPU build still pending. Original passwords remain supported, but cannot save a full expanded inventory.
