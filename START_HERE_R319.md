# Zero Tolerance RE #12 R319

Run `zt_pc` (GCC) or `zt_pc_clang` (Clang) alongside the verified original 2 MiB retail ROM. Build with `make -j2 all`. Both executables report R319.

Open F12 > Preferences > Player Pain Sounds. On is the original behavior and default. Off suppresses the identified local player damage grunts, not the player's melee attack sound. Changes apply immediately and are saved in `zt_preferences.cfg`. Back returns to the F12 main menu.

Extended Inventory and Responsive Movement are retained. See START_HERE_R318.md for optional inventory continuation instructions. Quicksave and Quickload are still pending.
