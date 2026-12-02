# Zero Tolerance (Genesis) — RE #6 R137

**This is NOT a playable original-game menu release.** It is a source-recovery
milestone for the authentic retail-Genesis title/main-menu path.

R137 links original ROM-backed R91 C models for the $29DA menu graphics,
$C6362 five-slot menu controller, $2CEC startup/menu, and $2FA0 tile painter.
They are tested on both GCC and Clang against synthetic (not retail) ROM data.
VDP/CRAM/sprites/scene composition and original callbacks are still missing.
No PC-created substitute main menu was added. Normal executable startup was
NOT changed to claim that the authentic menu exists.

R133 SHA-256 ROM autodetection and R136 diagnostic `--play` remain.
Refer to R137_ORIGINAL_GAME_MENU_STATUS.md for details.

Build: `make clean && make -j8 all`.
Front-end source tests: `make test-original-frontend`.
ROM-free regression tests: `make test-native-raster`.
