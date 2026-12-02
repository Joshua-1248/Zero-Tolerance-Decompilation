# Zero Tolerance (Sega Genesis) — RE #6 R143 full sweep

**Development code only. Original title/main menu is not yet displayed or interactive; gameplay is not playable.**

## What this revision actually added

- Recovered the original video-mode entry and mode selector `$001D46..$001F47` by integrating byte-for-byte unchanged original R91 C models `mode_path_r61` and `mode_entry_r62`. Preserved its conditional `$011286` and `$00D494` branching, signed word gates, unsigned mode selection, mode-state RAM writes and the return/override split.
- Reconstructed the original `$011286..$0112F1` menu palette branch, including the original `$000BAE` CRAM transfer and the original `$00D494` vertical scale call using the unchanged R91 `screen_scale_entry_r62` model.
- Recovered original menu controller VDP setup `$01F610`, `$01F62C`, and `$01F578..$01F5FC`: 64-word CRAM clear, 32,768-word VRAM clear, 15 VDP register writes, and original `$FF06F2` command store with `$FF291C` conditional branch.
- Reconnected native $29DA graphics staging to the first three original `$0C6362` controller startup callbacks, without inventing an alternate menu. The next real blocker is **`$0C6520`** (large original menu graphics builder). Normal launch still exits explicitly with status 7, and does not draw the authentic title screen.
- Added `scripts/recovery_r143_menu_branch_audit.py` and reproducible dependency reports: first original `$0C6520..$0C6684` subroutine block has **16 direct calls to 7 distinct targets**. These numbers do NOT include nested/indirect calls or prove remaining work is limited to seven routines.

## Verified locally in this release

- GCC and Clang complete native Linux builds: **PASS**.
- Full retail-ROM regression `make test ROM=...`: **PASS**, including 48/48 original level loads, original movement/collision, event/audio/inventory, raster tests, and ROM autodetection.
- Retained development-only original-M68000 vs C tests R59–R142: **PASS**, including original renderer scan/column, menu text, HUD, decimal tile writer, and queued VDP commands.
- New original-M68000 differential tests, both compilers: `$001D46` mode entry **28 x 2**, `$000BAE` original CRAM upload **24 x 2**, `$01F578/$01F610/$01F62C` VDP preparation **6 x 2**. **116 direct original-code comparisons passed**.
- R143 native mode/VDP unit tests GCC+Clang: **PASS**; R143 full menu-graphics/controller boundary integration, verified cartridge: **17 recovered calls then blocked at `$0C6520`** on both compilers.
- GCC and Clang AddressSanitizer + UndefinedBehaviorSanitizer: R143 native-mode and retail-title integration: **PASS**.
- **55/55** imported original R91 C/header files byte-for-byte unchanged against original source.
- Verified original 2 MiB retail ROM fingerprint: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. Reference was reconstructed from the byte-exact R91 assembly for **private development testing only**, and **no ROM or cartridge artwork appears in the release archive**.

## Original first-party game code remains authoritative

Final engine: native C, not a 68000 emulator, not a static recompiler. Unicorn was used only in the developer-only side-by-side differential harness. `zt_pc` / `zt_pc_clang` do not link Unicorn. They auto-detect the user's actual retail ROM next to the executable, with manual `--rom` available. `--play` is still a separate diagnostic map/movement development view, not the original gameplay.

## What remains

The large `$0C6520` authentic main-menu assets/graphics builder and its nested helpers; original VDP sprite/window/scrolling and screen presentation; original title timing/navigation/Options/New Game transitions; Z80 readiness, driver execution and YM2612/PSG/DAC output; full original first-person renderer and game frame scheduler; enemy actor population/AI, weapons, damage, and game-state transitions.

The R143 full sweep is **not** the playable game and is **not** a reason to ask the user to retest the missing main menu.

### Developer validation

```sh
make clean
make -j8 all
make -j8 test ROM='/path/to/your/original/Zero Tolerance.bin'
make test-r143-modes
# Developer-only originals with separate Unicorn build:
make test-original-r143-cram test-original-r143-mode test-original-r143-vdp \
  ROM='/path/to/your/original/Zero Tolerance.bin' \
  UNICORN_INCLUDE='/path/to/unicorn/include' \
  UNICORN_LIBDIR='/path/to/unicorn/build'
python3 scripts/recovery_r143_menu_branch_audit.py \
  --asm '/path/to/R91/asm/jit_cluster_18_0c6520_r64_decoded.asm'
```
