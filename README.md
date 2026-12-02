# Zero Tolerance Decompilation

Native C reconstruction of the Sega Genesis / Mega Drive game Zero Tolerance (1994), with experimental support for Beyond Zero Tolerance prototypes and a Linux PC runtime.

**Current development checkpoint: RE #19, R568.** This is a work in progress, not a byte-matching reconstruction of the original cartridge build. The retail campaign and host enhancements are substantially implemented; Beyond Zero Tolerance campaign support, enemy spawning and combat, and prototype multiplayer remain incomplete.

## Source layout

| Directory | Contents |
| --- | --- |
| `src/original_c/` | Preserved recovered C routines and headers |
| `src/` | Native engine, original register-level translations, and host integration |
| `src/bzt/` | Beyond Zero Tolerance ROM-specific reconstruction and adapters |
| `src/campaign/` | Campaign selection |
| `src/multiplayer/` | Multiplayer and bots |
| `src/inventory/` | Extended inventory integration |
| `src/native_game_pc.c` | Canonical integrated game translation, including the former build-time C adaptations |
| `src/native_game_r158_gen.c` | Preserved original register-level reconstruction (reference, not the compiled game translation) |

The goal is a unified engine with shared controls, presentation, cheats, preferences and multiplayer wherever behavior permits, with original ROM behavior as the reference. Historical research, regression tests and verification scripts are retained in Git history, not in the current production source tree.

## Build on Linux

On Debian, Ubuntu or Linux Mint:

```sh
sudo apt install build-essential clang binutils pkg-config libssl-dev libx11-dev libpng-dev
make -j2 all
```

The complete game translation is maintained directly in C. The former 13 Python adaptation stages are preserved in Git history and are no longer required for compilation.

The Makefile targets are `build/zt_pc` (GCC) and `build/zt_pc_clang` (Clang).

Supply your own matching cartridge ROM. For example:

```sh
./build/zt_pc --rom '/path/to/Zero Tolerance.bin'
```

No ROM files, extracted artwork, texture packs, save states, or prebuilt executables are distributed in this source tree. Optional enhanced textures are separate. The reference ROM SHA-256 hashes used in R568 verification are:

- Retail Zero Tolerance: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`
- July Beyond Zero Tolerance prototype: `8f0af150b642e1e190566a96d19732695164d926244764407560949cee02d8b0`

## Rights and attribution

Zero Tolerance and Beyond Zero Tolerance are original works of Technopop and their respective rights holders. This is an unofficial reverse-engineering and preservation project; no affiliation or endorsement is implied. Original game code, artwork, music, trademarks and other proprietary material remain subject to their respective rights. Existing source attribution is retained. No new blanket license for original proprietary material is asserted by this repository.
