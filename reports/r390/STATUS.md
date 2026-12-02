# R390 — Atomic match lifecycle and standalone X11 multiplayer preview

Continues R389. All new implementation files are under `new/multiplayer/`. The original game code and existing R388 production binaries are unchanged. This is still not a complete production multiplayer release.

## New implementation

- `zt_mp_lifecycle.[ch]`: opt-in transactional wrapper for the armed coordinator. Every occupied world, player RAM, inventory bank, lifecycle clock, score, and committed journal is staged before the complete session tick commits. Failure in any level rolls back all levels, including the tick count and score. Rejects malformed membership, invalid poses, and aliased RAM/bank buffers. No external callback effects may occur during the transaction. The scratch allocation is intentionally conservative, not performance-tuned.
- Deathmatch respawns after a configurable delay (1–3600 simulation ticks); captures and validates the actual initial participant loadout instead of inventing ammunition and health values. Respawns on the current floor in an interior empty tile, avoiding occupied participant and NPC cells. If no safe tile is found, retries the next tick. Score is retained; no firing in the respawn tick. Match completion suppresses respawning. Co-op has no automatic respawn; this is a new host policy, not claimed as original retail behavior. Tests cover ordinary native inventory; full expanded-inventory firing remains unsupported.
- `zt_mp_preview.c`: separate Linux/X11 executable, starts directly from a read-only retail quicksave and a SHA-256-verified retail ROM. Loads the real native raster template, initializes a shared combat world and distinct participant positions, runs the armed lifecycle, samples independent keyboard input, and presents native first-person split-screen views. Supports 1–4 local humans and 0–32 bots (at least two participants), subject to spawn and actor capacity. F1–F4 cycle each local viewer's Spycam. Draws simple diagnostic health and score labels, not native HUD. Esc exits. Uses the saved character and native five-slot loadout for each participant; expanded inventory is explicitly projected only in this disposable preview. The production Start Multiplayer menu remains disabled.

## Verified

Both GCC and Clang strict builds passed lifecycle and R389 weapon/view regressions. New tests exercise a native PvP kill, exact respawn delay, blocked spawn retry, occupied cell avoidance, captured inventory restore, no firing on respawn tick, score retention, cross-level atomic rollback/retry, destination-floor respawn, invalid pose guard, score-limit termination, Co-op no auto respawn, and all 36 participant slots. Cross-level fixtures use controlled worlds, not live native elevators or full retail level loads.

Actual X11/Xvfb integration using the exact private saved Basement map 32/floor 0: both builds completed 120-tick two-human Deathmatch runs with external XTest keyboard injection. Both participant movement, weapon-sound journal and Spycam masks were 0x3. Both four-human idle layouts and one-human/one-bot Co-op idle sessions completed 60 ticks per compiler. The saved world had no active NPCs; these are not complete retail combat playthroughs. No physical gamepad or audio-device test. Audio output is explicitly disabled; weapon events are journaled only. Wall-clock performance and 60 Hz timing are not verified; preview sleeps 16.7 ms in addition to processing/render time.

## Run the standalone preview

```
make -j2 build/zt_mp_preview_gcc build/zt_mp_preview_clang
./build/zt_mp_preview_gcc '/path/to/Zero Tolerance.bin' '/path/to/zt_quicksave.dat' 2 0 dm
```

Arguments: ROM, quicksave, humans (1–4), bots (0–32), mode (dm/coop), optional tick limit. Requires X11, native build dependencies, and a compatible gameplay save with an idle supported weapon selected (8/10/12/14). Default preview policy is a 10-kill score limit, 180 simulation-tick respawn delay. No writes to the supplied ROM/save. Quit with Escape. Keyboard profiles: P1 WASD + Space; P2 arrows + Enter; P3 IJKL + O; P4 numeric keypad 8/2/4/6 + keypad Enter. F1–F4 Spycam. No controller support in this preview.

## Remaining blockers

Remote participant sprites and native per-player HUD/weapon rendering, all weapon types and expanded inventory, pickups and retail actor spawning/callback coverage, real level travel, independent native VDP templates for different levels/floors, actual audio playback, controller input and the production match launcher. Native unsupported branches stop the preview with a diagnostic rather than silently simulate substitute behavior. Co-op does not yet have a revival policy. Preview binaries are standalone experimental builds, not replacements for the R388 game binaries.

## Reproduce tests

```
make test-r390-lifecycle ROM='/path/to/Zero Tolerance.bin'
make -j2 build/zt_mp_preview_gcc build/zt_mp_preview_clang
# With an Xvfb DISPLAY and libXtst installed:
python3 tests/test_r390_preview_x11.py ./build/zt_mp_preview_gcc '/path/to/Zero Tolerance.bin' '/path/to/zt_quicksave.dat'
```
