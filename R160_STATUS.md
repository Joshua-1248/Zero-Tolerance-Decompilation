# Zero Tolerance (Sega Genesis) — RE #7 R160

**Branch:** `zt-r160-direct-modern-crash`  
**Baseline:** R159 full-sweep QA `221c5eb` (R159 game `3f6defb`; Claude R158 `e527c62`).  
**Runtime:** Native C reconstruction of the original Genesis game, *not* an emulator.  
**Reference ROM:** retail, 2,097,152 bytes, SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`; user-owned ROM required at runtime and for ROM-backed tests, **never distributed**.

## Finished in R160

1. **Actual native Modern controls.** Replace R159's invented Genesis A+direction combo injection with independent signed target values for forward/back, lateral strafe and turning. Direct Modern movement is applied inside the reconstructed original player movement routine at `$00DBE2`, after the original pad-target decoder but before its original smoothing, inertia, movement/collision and attack code. Holdable crouch and edge-triggered jump update the original player's motion variables directly. Pressing left-stick X no longer triggers attack; keyboard/gamepad Fire and Next Item use original B/C bits (`0x10`/`0x20`) rather than A. Full analog values are proportional after a dead zone, not analog-to-digital thresholds. Diagonal forward plus strafe and simultaneous turning work. Original Genesis scheme is unchanged.
2. **Bridge enemy crash.** Deterministic R159 Bridge 2 input replay reached previously missing computed original ROM callback `$0117C4` and faulted at about VBlank 3842. The missing callback is now reconstructed and in the original-game dispatcher and generator configuration. The exact replay completes 6000 VBlanks on GCC and Clang without a native fault. All original enemy behavior is retained; no fault-ignore fallback or damage-rule changes.
3. **Native fault report.** When the live game exits with an explicit original-code fault, write `zt_native_fault.txt` in the executable's current working directory. Contains failing original PC and indirect target, interrupt PC, registers, level selector, player pose and input scheme; no retail ROM bytes. An OS-level crash *before* the fault handler may not produce this report.
4. **Enhancements submenu under F12.** Independently saved flags in `zt_enhancements.cfg`. **Remove Vertical Striping** and **Smooth Floor/Ceiling Gradients** implement viewport-limited, presentation-only color-pattern blending without altering the original RAM, VDP, texture references, actors, HUD or original timing. Both default Off and can be toggled during gameplay. The filters are visual approximations; they do not redesign the original high-resolution renderer or recover new Genesis palette information.

## Not finished — do not misrepresent as completed

- **First-level enemy-projectile/damage crash:** The report was investigated but *not reproduced or solved*. 24 randomized level-one control replays of 4200 VBlanks each and a further 1500-VBlank idle sequence completed with no native fault. These replays do not prove the attack and damage combination was exercised identically to the user's actual playthrough. The new `zt_native_fault.txt` is the preferred next diagnostic if the game reports an original-code fault; preserve the console message too.
- **Stabilize Frame Rate:** Shown in the Enhancements menu as **Pending engine timing work**, disabled. R158's game pass count depends on estimated original 68000 execution cycles, so bypassing that cost naïvely would speed up gameplay. No frame-stability enhancement is claimed here.
- **Window-Resolution 3D:** Shown in the Enhancements menu as **Pending native renderer work**, disabled. The original renderer uses a fixed 128×80 four-way interleaved raster. Scaling 320×224 output or filtering colors is not genuine full-window 3D rendering, and no such claim is made.
- Audio and the original main menu remain outstanding from R158/R159.

## Tests performed

- Both final Linux executables rebuilt with **GCC and Clang** and verified runnable (file mode `0755`).
- `make -j4 test ROM=/path/to/verified-ROM` — **PASS**; inherited ROM-backed tests, 68000 semantics, R159 host controls, R160 native Modern and filter regressions now run in standard suite.
- `make test-r160-modern-game ROM=... R160_PRIVATE_START=/private/start.full` — **PASS** on both compilers: 650 VBlanks, 104 original main-loop passes, simultaneous proportional forward, strafe and turn, jump and crouch. No original-game fault.
- `make test-r160-bridge ROM=... R160_BRIDGE2_STATE=/private/Bridge2_start.full` — **PASS** on both compilers, 6000 VBlanks with the original failure input script.
- `make test-r159-x11 ROM=...` — **PASS** on GCC and Clang: original intro and selection, native gameplay, Modern control configuration, resizing, F12 Enhancements submenu, saving two visual options.
- `make test-r158-x11 ROM=...` — **PASS** on GCC and Clang; original gameplay screenshot/startup harness.
- GCC and Clang **ASan+UBSan unit tests** for R160 direct input and presentation enhancements — **PASS**.
- Original R91 source modules were not modified. All private ROM-derived `start.full`, trace data, and cartridge bytes are excluded from the release.

## Runtime / reproduction

Put the *user-owned* original retail cartridge ROM beside either `./zt_pc` or `./zt_pc_clang`; file autodetection uses its SHA-256. Launch on Linux/X11. Press F12 for Host Controls, select **Modern** for actual direct input, or open **Enhancements** to toggle the two visual filters. The original input profile remains available at any time.

A fatal original-engine dispatch error prints a PC and target on stderr and writes `zt_native_fault.txt` in the working directory. That report can be provided with the original screen description to investigate the unresolved first-level projectile/damage crash.

**No emulator is bundled or linked into the native executables. No retail ROM, proprietary screenshots, or original-ROM state captures are distributed.**
