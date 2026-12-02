# Zero Tolerance Decompilation

Native C reconstruction of the Sega Genesis / Mega Drive game Zero Tolerance (1994), with experimental support for Beyond Zero Tolerance prototypes and a Linux PC runtime.

**Current development checkpoint: RE #19, R568.** This is a work in progress, not a byte-matching reconstruction of the original cartridge build. The retail campaign and host enhancements are substantially implemented; Beyond Zero Tolerance campaign support, enemy spawning and combat, and prototype multiplayer remain incomplete. See [R568 status](R568_BZT_PLAYER_DAMAGE_STATUS.md) for the exact verification scope and limitations.

## Source layout

| Directory | Contents |
| --- | --- |
| `original_c/` | Preserved recovered C routines and headers |
| `src/` | Native engine, original register-level translations, and host integration |
| `src/bzt/` | Beyond Zero Tolerance ROM-specific reconstruction and adapters |
| `new/` | New campaign-selection and multiplayer code |
| `inventory_re12/` | Extended inventory integration |
| `audit_original_engine/` | Recovered code inventory and original-engine audit |
| `beyond_zero_tolerance/` | Prototype research and documentation |
| `tests/`, `tools/`, `scripts/` | Verification and development tools |

The goal is a unified engine with shared controls, presentation, cheats, preferences and multiplayer wherever behavior permits, with original ROM behavior as the reference. Historical revision notes are retained in [README_HISTORY.md](README_HISTORY.md) and the status files; historical build artifacts and captured test outputs are not included in this source-only import.

## Build on Linux

On Debian, Ubuntu or Linux Mint:

```sh
sudo apt install build-essential clang binutils pkg-config libssl-dev libx11-dev libpng-dev
make -j2 all
```

The Makefile targets are `build/zt_pc` (GCC) and `build/zt_pc_clang` (Clang).

Supply your own matching cartridge ROM. For example:

```sh
./build/zt_pc --rom '/path/to/Zero Tolerance.bin'
```

No ROM files, extracted artwork, texture packs, save states, or prebuilt executables are distributed in this source tree. Optional enhanced textures are separate. For exact ROM identities see [prototype research](beyond_zero_tolerance/README.md) and [R568 ROM hashes](verification/r568/rom-sha256.txt).

## Rights and attribution

Zero Tolerance and Beyond Zero Tolerance are original works of Technopop and their respective rights holders. This is an unofficial reverse-engineering and preservation project; no affiliation or endorsement is implied. Original game code, artwork, music, trademarks and other proprietary material remain subject to their respective rights. Existing source attribution is retained. No new blanket license for original proprietary material is asserted by this repository.
