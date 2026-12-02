# Zero Tolerance (Sega Genesis) — RE #7 R152

**Status: verified native-C intermediate development release; NOT yet the complete playable Genesis game.** Continues R151 (`53553e6`) without changing existing working gamepad/F12 controls or original recovered R91 C modules. Does not distribute the cartridge ROM, graphics, or original ROM-data assembly.

## Corrected original postload interpretation and new native execution

Re-examined the user's archived **RE #4 R91** instruction listing instead of guessing what the next callback does. The former R150/R151 boundary `$00128E` is **not the enemy initializer**. At that address, retail code executes `JSR $0133A4`. R91 `asm/priority_reset_133a4_r40_decoded.asm` shows that `$0133A4..$0133BE` clears 2,432 consecutive 16-bit words at `$FF11E8..$FF24E7`, then clears `$FF24E8`, the longword at `$FF24EA`, and `$FF0FF6`. No actors are spawned in this routine.

- Added `src/native_campaign_postload_r152.[ch]`: covers the previously omitted cartridge `$00126C..$001278` RAM clears, preserves the direction-table lookup and level grid address calculation from original `$001256..$00128A`, and executes the verified priority/actor-list reset at `$0133A4`.
- Connected the new original postload in the existing transaction used after the original menu-confirmation handoff. Its **next missing callsite is `$001298 -> $00B8FC`** (level-status routines, including the original `$057E0C`, `$057EC4`, and `$001D46` callback dependencies). No such callback is silently skipped or faked.
- Added an isolated native reconstruction of the original `$01E0DE..$01E0F8` animation-queue reset: six RAM word writes (`$FF090E`, `$FF0910`, `$FF088C`, `$FF08CC`, `$FF2716`, `$FF2718`). It is **deliberately not called early**: its proper campaign callsite `$0012B0` comes only after the still-incomplete `$B8FC` path, a second `$133A4` reset, and other original operations.
- The existing isolated original `$0012B6` spawn-cell scan is retained for the development viewport, but DOES NOT prove intervening callbacks were executed. There is no new enemy AI/weapon simulation, complete game loop, original 3D compositor or finished title/Options menu in this release.

## Verified tests

- Source of reference: existing R91 original-ROM-data *assembly* archived from the user's previous work. The data baseline was reconstructed into a **temporary private 2,097,152-byte reference** strictly for local validation. Its SHA-256 matches the expected retail hash `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. No copy of it, and none of the byte-exact data ASM, is packaged.
- GCC and Clang independent native Linux game executable builds: **PASS** (`-Wall -Wextra -Werror -pedantic`).
- New `make test-r152-postload`: **768 synthetic level/selector combinations under each compiler**, checking all 2,442 original-ordered memory writes, clear boundary bytes, table/pointer arithmetic, pre-write failure guards, and the independent original queue reset: **PASS**.
- Entire `make test ROM=<private reference>` original-ROM regression suite: **PASS** across GCC and Clang. Includes all 48 authentic world/level handoffs, original level loading, map/event/movement tests, native raster and menu regressions, controller, original intro and character selection tests.
- New `make test-r152-f12-x11 ROM=<private reference>`: **PASS GCC and Clang**. On actual normal executable startup, the synthetic X11 test waits for the cartridge's initial fade, opens F12, confirms the actual overlay background pixels were rendered, tests Esc dismisses the overlay without exiting the game, and tests second Esc exits normally.
- Existing `make test-r148-normal-x11 ROM=<private reference>`: **PASS GCC and Clang** on repeated clean run.
- New code compiled/run under GCC and Clang AddressSanitizer + UndefinedBehaviorSanitizer: **PASS**.
- R91 `original_c/`: all **59 C/header files byte-for-byte identical** to the user's archived R91 reference. No R91 reconstructed-original module was edited.

**Not done:** a new direct 68000-vs-C Unicorn differential for the R152 postload. The exact instruction listing is archived and tested through native unit tests and original-ROM integration, but these tests are not an instruction-level execution trace. No hardware gamepad was physically connected.

## Build/run

```
make -j2 all
make test-r152-postload
make test ROM='/path/to/your/original/Zero Tolerance.bin'
make test-r152-f12-x11 ROM='/path/to/your/original/Zero Tolerance.bin'
./build/zt_pc       # or ./build/zt_pc_clang; verified ROM alongside executable
```

No flags: actual cartridge-derived introduction and character-selection continuation, followed by the provisional native ROM-level viewport. The **authentic title/New Game/Options sequence and actual playable game remain incomplete**. F12 is a PC host-controls overlay, not a replacement for Genesis graphics.

## Next exact dependency

Reconstruct `$00B8FC..$00B991` and its direct calls `$057E0C`/`$057EC4`/`$001D46` with original R91 source evidence and RAM/VDP verification. Then repeat `$0133A4`, clear `$FF9072`, `$FF916E`, `$FF9170`, call the native `$01E0DE` queue reset, and proceed through `$0012B6` and the rest of the original `$0012F8..$0013D6` postload before activating actors or frame scheduling. Keep original ROM behavior definitive; do not add substitute gameplay.
