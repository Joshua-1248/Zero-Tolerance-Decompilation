# Zero Tolerance (Sega Genesis) — RE #6 R150 native gameplay bootstrap

**Status: verified intermediate native C development build, not yet a playable game.**

## What's newly working

1. Fixed the normal-launch character-selection dead end. The original New Game initializer at cartridge `$000FC0` initializes all five characters as available, alongside the original `FF2732`, `FF28FB`, `FF28FC`, and `FF28F1..FF28FA` RAM fields. The previous frontend never invoked this routine, incorrectly displaying everyone as deceased and preventing a normal fresh-game confirmation.
2. For the **zeroed password-data** case, the original `$00058A74` decoder was independently run under the original M68000 test runtime. The original still retains five available characters. The R150 native implementation deliberately stops short of claiming the password decoding side effects are reproduced: nonempty saved-password data are rejected rather than bypassed.
3. Implemented the connected original campaign postload section `$001198..$001252` in native C: `$0C6156` sound-event latch, `$000BF2` original ROM-backed VDP reset, `$000A3C` 10,000-sample signed-HV-counter seed accumulation, original `$0011B2..$001212` RAM state/pointer resets, and `$001218..$001252` original mode/table selection. Original mode 2 writes into the cartridge address range and is deliberately blocked pending clarification of real bus behavior. The host HV adapter is **approximate**, not cycle-accurate Genesis timing; a deterministic injection interface supports full arithmetic verification.
4. Campaign handoff still uses the original `$102C/$10DC/$1154/$A9CE/$1184/$109E6` loaders, original `$1256` grid and `$12B6` spawn helper, the recovered movement/collision slice, and an isolated provisional native first-person wall projection. It now reports the first missing original actor initializer at **`$00128E`**, rather than the old `$001198` blocker. The independent grid/spawn helpers do **not** prove the skipped actor callbacks ran.

## Tested with the exact retail reference

- Original cartridge SHA-256: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`; 2,097,152 bytes. The cartridge is **not distributed**.
- GCC and Clang native Linux builds: PASS.
- Entire `make test ROM=...` regression suite: PASS, including all 48 original map configurations and previous renderer/menu/audio regressions.
- R150 custom campaign unit tests: PASS on both compilers; 9 scenarios and 60,000 deterministic Genesis-HV sample inputs **per compiler**, including mode-2 rejection and sampler-failure rollback.
- Original-M68000 independent `$FC0` differential: PASS 15 scenarios per compiler: 10 full-RAM checks in modes 1/2, 5 comparisons of the common roster state in mode 0. Saved-password decoding effects in mode 0 remain pending.
- AddressSanitizer and UndefinedBehaviorSanitizer R150 tests: PASS, GCC and Clang.
- Original R91 source/header preservation: **59/59 byte identical**.
- Automated headless X11 normal-launch test: PASS GCC and Clang, verifying no-flags boot → intro → Start → character-selection → valid confirmation → native level viewport → movement → Escape.

## How to run

Copy the user-owned original retail ROM into the same folder as either binary (any name; SHA-256 autodetect), then run `./zt_pc` or `./zt_pc_clang`. The screen uses the cartridge's actual intro and character selection; the in-game view is a temporary diagnostic renderer with ROM-derived level collision geometry, not the original rendered game. `W/A/S/D` or arrows control recovered movement/turning; Escape closes the program.

## Still missing for actual gameplay

- Authentic power-on title, New Game and Options frontend flow.
- Original actor initialization at `$00128E`, enemy spawning and behavior, the complete frame scheduler, combat/hit detection and damage, HUD/weapons, sound synthesis.
- 1:1 textured Genesis first-person world rendering and fully accurate VDP presentation.
- Saved-password handling and full Genesis video-counter timing.

No emulator or Unicorn library is bundled or linked into the game binaries. Unicorn is used only as a separate original-code verification tool. No ROM bytes or extracted cartridge art are included in release files.
