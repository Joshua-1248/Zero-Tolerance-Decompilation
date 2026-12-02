# RE #15 R407 — Spycam arrow-key bindings

Baseline: R406 complete source checkpoint (R405 shared-host lineage).

## Changes
- Spycam keyboard capture accepts Left, Right, Up and Down. Only Spycam bypasses the old quicksave reserved-arrow rule. Other reserved keys and duplicate Spycam bindings remain rejected.
- In an enabled multiplayer match with Spycam on, arrows explicitly assigned to an active human's Spy Next/Previous action take priority over gameplay keyboard sampling for all local players. Raw keyboard state still feeds camera input; the existing edge latch prevents repeated cycling while held. The binding does not rewrite any player's movement profile. Unbinding, disabling Spycam, or using an inactive viewer restores normal arrow input. Single-player and menu navigation are unchanged. Pad input is unchanged.
- The Spycam menu explains the priority. CLI, crash label and integrated host window identify R407.
- Retains R406 reachable-hostile and co-op teammate fallback fix.

## Verification
- `make test-r407-spy-arrows`: GCC and Clang, actual X11 keycode mappings under Xvfb, four directions, config round trip, duplicate rejection, edge-triggered camera cycling, movement priority, inactive viewer, unbind and disabled feature.
- `make test-r371-spycam test-r406-bot-goals test-r370-multiplayer`: both compilers pass existing fixtures. These are command/coordinator tests, not retail gameplay.
- Strict GCC and Clang syntax checks of integrated `src/gui_x11.c` and `src/main.c` using release feature macros pass. No complete executable link or retail-ROM interactive menu/play test was performed; no ROM was available. R405 binaries are deliberately excluded, as in R406. Build with `make -j4 build/zt_pc build/zt_pc_clang`.
- No changes to original_c or reconstructed original routines. See verification/r407 for test output.

## Next
Continue bot door interaction, stuck recovery, exploration, independent map travel, and shared gameplay/enhancement parity. Test actual F12/menu arrow capture and match cycling using the private retail ROM after a native rebuild.
