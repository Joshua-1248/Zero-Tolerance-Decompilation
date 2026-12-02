# R336 — reported-save reproduction and external exit diagnostics

Original R330 GCC and Clang playable executables unchanged. All R335 archive entries retained byte-identically. No production fix is claimed; the reported failure has not reproduced.

The user-provided save is valid: 436127 bytes, R324-v1 GCC 14.2.0 LE tag, verified SHA-256 trailer and retail ROM hash. Saved VBlank 32852, selector 32 (0x20), local floor 0, position 0x0933/0x1DD9. Save options: expanded inventory, responsive movement, disable knockback, muted player pain, smooth, window3D, infinite health, infinite ammo and invincibility on; no clip off. The uploaded save and ROM are intentionally NOT included. The reported session ended without final exit or fatal signal at VBlank 37178, 72 seconds after last save completion.

## Tests

All four 90-second live X11 runs loaded the exact save via F9, used 1920x1080 virtual X11, modern controls, logged enhancements, 60 Hz presentation and null ALSA audio. HD textures off. First pair: other cheats and knockback override off, movement inputs. Second pair: saved cheats and disable knockback on, mixed fire/movement/next/previous/turn input. Both pairs advanced beyond the reported last VBlank. No crashes or runtime-fault reports in the test runs. Memory sampled every 2.5 seconds; modest growth observed, not proof of leak freedom. Additional 15-second matched-option runs used F5 to save changed campaign state and verified its checksum. Both preserved the original upload. Input sequences are synthetic and not the user's exact play history. Other settings not recorded by the save or session log may differ (including texture assets, audio hardware, presentation refresh and GPU/desktop conditions).

## External launcher (optional)

Put `zt_diagnostic_launch.py` beside the executable, then from the game folder run `python3 zt_diagnostic_launch.py zt_pc` plus any original arguments (e.g. `--rom /path/to/rom.bin`). The wrapper preserves working directory and arguments, records game stderr/stdout and child exit status, terminating signal and process memory/thread snapshots in `zt_process_*.log` beside the executable. No /tmp fallback. Verified exit 0 from both real --version commands and SIGKILL from both real executable launches, with status 137. It cannot log the outcome if the launcher itself is killed or storage becomes unavailable, and SIGKILL alone does not prove OOM. Send the matching process and session reports if the problem occurs again. No game code or saved game changes are made by the launcher itself.

Regression scripts in tests require Xvfb and X11/Xtst; invoke with RETAIL_ROM EXECUTABLE REPORTED_SAVE baseline|matched. The save-offset helper documents the serialization-derived offsets used in this investigation. The user's private save and original session log are not redistributed.
