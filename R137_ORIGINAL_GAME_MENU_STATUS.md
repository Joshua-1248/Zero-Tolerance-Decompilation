# Zero Tolerance RE #6 R137 — Original Genesis game front-end recovery

## Correct target

The user requires **THE ORIGINAL 1994 GENESIS GAME TITLE/MAIN MENU** at
normal native-executable startup, not a PC host menu with 'New Game' and
'Options' labels, not a static menu screenshot, and not the `--play` debug
map/raster view. Original game ROM, original Genesis 68000 code and timing,
original VDP tile/sprite/palette graphics, original Z80 music/SFX behavior,
and real game transitions are authoritative.

The original manual describes the cartridge title/introduction sequence,
selection of the five team members and the original Options fields:
Password, Players, Music, Voice, Sound Test, Exit. Those are not PC-only
options to invent or rearrange.

## R137 progress — recovery, NOT a functioning original front end

Reintroduced three byte-for-byte original R91 manually reconstructed C
modules into the native build, without modifying the prior modules:

* `menu_graphics_r43.[ch]`: Original ROM-backed transfer setup at `0x29DA`.
  Four original palette/background variants and menu VDP writes.
* `menu_input_r43.[ch]`: Five-position source-backed selection controller at
  `0xC6362`. This is NOT a substitute two-choice main-menu implementation.
* `startup_menu_r44.[ch]`: Original startup graphics/input loop at `0x2CEC`,
  with the nested 16x16 VRAM tile painter at `0x2FA0`.
* `zt_r41_bus.h`: Original signed A6-relative Genesis memory map helpers.

The models correctly emit original ROM-based VDP command/data accesses and
carry original call targets as callbacks. R137 synthetic tests verify command
counts, the four graphics variants, five-slot navigation/acceptance and the
startup handoff. Compilers: GCC and Clang. No cartridge bytes packaged.

## IMPORTANT: Still NOT working as original game startup

Current `ZTNativeBus` does **not** implement Genesis VDP ports, CRAM/VSRAM,
plane/sprite composition, native game title/menu frame timing or the chain
of external original startup routines, such as `0x1A34`, `0x1A0C`, `0x1F72`,
`0xE238`, `0x5755E`, `0x804`, and `0x29DA` successor calls. A standalone
callback test that reports success cannot substitute for those routines.
Therefore normal launch remains at the R136 diagnostic state; R137 does NOT
claim to display the original title or menu and does NOT put up a fake PC
menu. The proper default launch change must wait for these dependencies to
be faithfully integrated and compared against the original retail ROM.

`--play` remains a separate original-movement *diagnostic* and not gameplay.

## Verification

* GCC/Clang clean native builds: PASS.
* GCC/Clang synthetic R43/R44 frontend-source tests: PASS.
* Existing ROM-free raster, GUI/input and SHA-256 ROM-discovery tests: PASS.
* GCC/Clang frontend tests under ASan/UBSan: PASS.
* All 41 imported original R91 C/header files byte-identical: PASS.
* Original retail ROM visual/timing/audio comparison: NOT RUN — no ROM.

Next engine milestone is the **original title/main menu raster/VDP path**,
including original menu input handling and real transition to Options/New
Game. No dummy screen is acceptable as completion.
