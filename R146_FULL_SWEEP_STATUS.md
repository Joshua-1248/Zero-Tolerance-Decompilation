# Zero Tolerance — RE #6 R146 complete startup/input sweep

**Release status: DEVELOPMENT / NOT PLAYABLE.** No power-on title or original New Game / Options menu is displayed. The R145/R146 ROM-derived visual preview is the Marine **character-selection screen**, not a replacement PC main menu.

## Original-cartridge reference

The developer-only ROM was reconstructed privately from the R91 `asm/retail_byte_exact.asm` file and verified against SHA-256:
`02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.
**No cartridge bytes, ROM-derived art/audio, or CPU interpreter libraries are included in this archive.** The source requires the user's own verified 2 MiB retail ROM at runtime. Automatic discovery beside either Linux executable is preserved.

## New R146 implementation

1. Re-imported and kept byte-exact the original R91 controller detector `controller_r3.[ch]`, corresponding to original 68000 `$0008F8..$000975`.
2. Translated the original M68000 `$000804..$0008F7` Genesis joypad sampler into `src/native_original_joypad_r146.c`, including gate `$FF0018`, previous state `$FF0032`, the TH-high/TH-low phase sequence, extended-controller signature check, and current state `$FF002E..$FF002F`.
3. Added a separate **host-side standard three-button Genesis pad port adapter** (`$A10003`, `$A10009`) and a Z80 bus-request **grant stub** (`$A11100`). The stub is a hardware ownership adapter, not a running Z80 sound CPU; audio synthesis is **not** implemented. Host active-high button order: bit 0 Up, 1 Down, 2 Left, 3 Right, 4 B, 5 C, 6 A, 7 Start. It drives the exact original 3-button TH line encoding; no replacement menu selection behavior was invented.
4. Hooked the original controller probe before executing the recovered R43 character-selection setup and wired `$000804` through the existing original menu-callback bridge.
5. Corrected the previously misleading R145 `blocked_pc=$000804` status. With no input, the entire **first original controller frame** completes; the R43 model deliberately returns after **one** bounded frame rather than claiming an interactive loop.
6. Tested a real ROM-backed Up-edge branch; it reaches **`$0C615A`**, the original sound-command dispatcher, before the menu graphics transition handler `$0C683C`. We did **not** bypass this unresolved sound path. The authentic title/menu, event pump, and 3D gameplay are still incomplete.

## Verification performed in R146

- Clean GCC and Clang Linux builds: **PASS**.
- Full ROM-backed `make test`: **PASS**. Includes 48/48 level-loading tests, movement/event/audio regressions, renderer, ROM discovery, previous menu tests, and original input hardware tests.
- New controller truth-table: **65,536 previous/current input pairs per compiler** (131,072 total), including exact previous-current RAM edges, original R91 probe, missing-controller behavior, Z80 grant rejection, and all eight 3-button inputs: **PASS**.
- Additional retail-ROM input tests: all 256 held-input combinations on both compilers, original detection, full R43 first-frame startup, and genuine Up pressed branch to `$C615A`: **PASS**.
- GCC and Clang ASan/UBSan new native input tests: **PASS**.
- GCC/Clang native VDP 320×224 preview: **byte-identical** (developer-private PPM snapshot SHA-256 `8857c165fe673b3d3898370fcc25cea4218e68753e7def73d0e9e8c3ea6c79dc`).
- All **57 original R91 C/header files** included are byte-for-byte unchanged.
- New R146 controller C code was verified by source inspection and exhaustive ROM-independent/ROM-backed input truth tables, **not a new original-68000 differential test**. Earlier original-68000 comparisons are retained in the source; do not claim the new `$804` code was cycle-verified.

## Where the native game really stands

- `./zt_pc` / `./zt_pc_clang` auto-detect the verified ROM, execute original character-selection graphics plus **one** controller sample, and report the missing interactive game loop. They **do not** display the original power-on title or start a game.
- `--preview-menu` still shows a read-only host-rendered image of the partial ROM-derived character-selection screen; no working keyboard navigation in that preview yet.
- `$0C615A` audio dispatch, `$0C683C` / `$0C6896` selection animations, repeated original input polling, and the separate power-on title/menu boot chain are the next frontend dependencies.
- The gameplay scheduler, complete original wall scene renderer, enemy AI, damage, weapons and complete FM/PSG music remain unfinished. The native `--play` screen is still diagnostic only.

## Reproduce

With the user's own retail ROM:

```sh
make clean && make -j8 all
make -j8 test ROM='/path/to/Zero Tolerance.bin'
make -j8 test-r146
make -j8 test-rom-r146 ROM='/path/to/Zero Tolerance.bin'
./build/zt_pc --rom '/path/to/Zero Tolerance.bin' --preview-menu
```

**Next milestone:** finish *persistent authentic title/menu interaction*, not another single isolated opcode; use original R43/R54 state handling, existing native Genesis VDP presentation, an input-event pump, and native PC gameplay adapters, keeping the original ROM/code as behavioral authority. Enhanced **internal 3D resolution** comes after the real first-person camera/world renderer is functioning; it is not the existing 2× snapshot upscale.
