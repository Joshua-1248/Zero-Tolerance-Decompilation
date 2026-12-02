# Zero Tolerance RE #12 R327 — Quickload across different settings

Launch `zt_pc` (GCC) or `zt_pc_clang` with your original retail ROM. F5 saves in gameplay, F9 loads from startup, title, menus, F12 or gameplay. Bindings remain configurable under F12 > Preferences. Existing R324–R326 quicksaves are supported under the tested compiler ABIs.

Quickload restores the saved campaign's inventory capacity, even if the current Extended Inventory setting differs. The current controls, cheats, player preferences, pacing and rendering settings are applied after the replacement runtime safely parks. Existing configuration files are not overwritten. The Extended Inventory menu now shows both the actual runtime mode and the next-launch setting. To change the inventory capacity without a save, restart as before.

Missing, damaged, mismatched-ROM or unsupported ABI saves still fail safely. Only load trusted local saves. See R327_STATUS.md for scope and verification.
