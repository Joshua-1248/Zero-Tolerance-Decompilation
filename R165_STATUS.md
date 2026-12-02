# Zero Tolerance RE #7 — R165: Claude R164 baseline + Cheats, Knockback, Original Intro Skipping

## Provenance — read this first

**The ONLY parent of this revision is Claude’s R164 `10ec04c7cca81f21f4c8c289f7c2688c1dc8adf2`.** The newly uploaded `ZeroTolerance_RE7_R164_AUDIO_FRONTEND_HANDOFF(1).zip` was verified byte-for-byte against the initial R164 handoff. All changes are committed as R165 `4632568`, direct parent `10ec04c`. The R164 fully reconstructed original 68000 reset-to-game frontend, Z80 driver, YM2612/PSG/DAC/ALSA pipeline, Quick Turn view correction, Modern controls, and Git ancestry are present. The original R91 C files are unchanged.

The previous R165 source-only checkpoint is superseded. This is a complete rebuild and source release, NOT an old original executable with newer files beside it.

## New gameplay options (F12)

F12 → Cheats:
- Infinite Health: preserves pre-hit health at original damage-processing hook `$00D868`. Normal attack reactions persist.
- Infinite Ammo: prevents decrements of owned ammo quantities in the original five-slot inventory, identifying ammunition by the ROM's 99-unit item limit; a 1-unit safety buffer avoids the no-ammo branch. Does not grant weapons or invent pickups. Equipment/non-ammo item uses are preserved. Other ammo-like item types, if any, require gameplay verification.
- Invincibility: takes the original no-damage return at `$00D804`, preventing health damage and damage-path hit reactions. Does not interfere with normal enemy AI.

F12 → Enhancements:
- Disable Player Knockback: clears only hit-generated movement impulses at `$FF0DF0/$FF0DF2`, after original attack impact calculations; damage still applies unless a cheat independently prevents it.
- Skip Individual Intro Parts: when enabled, a new key or gamepad-button press during the original SEGA, legal/copyright, Accolade, or Technopop segment executes the original 68000, Z80, and VDP forward to the next original segment. Only ONE segment per new press. Interactive title START/OPTIONS and gameplay cannot be skipped. Original stage state is identified from original coroutine return PC and interrupt PC, not from invented screens or fixed timestamps.

All options default to Off, save and reload independently (`zt_cheats.cfg`, `zt_enhancements.cfg`), and leave Original Sega Genesis Controls and original behavior untouched when disabled.

## Builds and tests performed

- Full clean native build from Claude R164 + R165 modifications: **GCC PASS, Clang PASS**. Both distributable binaries are rebuilt R165 versions, not copied R164 files.
- Complete inherited `make test ROM=<private verified 2MiB retail ROM>`: **PASS**, both compilers; repeated after the intro engine was isolated from the cheat unit library.
- R165 native cheat, ammo, knockback and config persistence unit tests: **PASS GCC and Clang**, including GCC/Clang ASan + UBSan.
- R165 original-ROM intro stage test: **PASS GCC and Clang**. SEGA → legal 279 VBlanks; legal → Accolade 254; Accolade → Technopop 155; Technopop → original title 405. No native 68000 or Z80 faults; title menu protected.
- R165 **live X11** F12 settings test: **PASS GCC and Clang**: enabled all 3 cheats and both enhancements; confirmed saved files; pressed skip four times; clean exit without fault.
- R164 **live X11** original frontend/audio/gameplay test: **PASS GCC and Clang**: boot, title, OPTIONS, Sound Test, START, gameplay walk/fire/crouch, non-silent native audio. GCC reported 106,602 YM writes/20 PSG writes, ~57 s non-silent; Clang 106,442 YM writes/20 PSG writes, ~57 s non-silent. ALSA null device verifies output path, not external speakers.
- R164 standalone ROM-backed audio boot test: **PASS GCC and Clang**; 3,492 YM and 4 PSG writes/600 VBlanks, 9.5 s non-silent per compiler.
- R91 source files: existing exact-hash manifest entries still match. Retail ROM and derived captures **excluded** from release.

## Honest limitations / open issues

- Crouching while taking projectile/enemy damage has previously crashed the game. R164 broader code discovery may help, but this specific incident is NOT reproducibly fixed. `zt_native_fault.txt` should be preserved if it recurs.
- Gameplay-path cheats have been verified via native CPU/memory-hook unit tests and toggled in the actual X11 running game, **but a controlled on-enemy-hit survival test for each cheat was not completed**. The live X11 test did not prove all three cheats under real projectile damage. The exact ammunition coverage should be validated across weapons/items in extended play.
- Genuine Window-Resolution 3D remains the experimental R163 foundation, not a completed in-game enhancement.
- R164 audio's hardware-fidelity limitations (cycle estimation, YM table approximation, no model-1 ladder distortion) remain as documented by Claude.
- Intro-skip fast-forwards the original game clock while generating sound; it does not instantly jump over ROM routines or replace original screens.

## Rebuild/test

From the included source directory:

```sh
make -j2 all
make test ROM=/path/to/your/retail_zero_tolerance.rom
make test-r165-x11 ROM=/path/to/your/retail_zero_tolerance.rom
make test-r164-x11 ROM=/path/to/your/retail_zero_tolerance.rom
```

The ZIP contains both compiled Linux executables (`zt_pc`, `zt_pc_clang`) and full preserved Git history. The user must provide their own retail ROM; none is distributed.
