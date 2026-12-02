# Zero Tolerance (Sega Genesis) — RE #5 R128 Native Full Sweep

**Status: verified development code, NOT playable. ROM excluded from all release files.**

This is a continuation of the surviving R127 recovery branch based on R100/R91, not a recovered or reconciled R118–R121 native engine. The prior diagnostic X11 map inspector is still not a game viewport. The original retail ROM is mandatory at runtime and must not be redistributed.

## New source-backed integrations

1. **Original R24 five-slot weapon selection:** The original rising-edge input `0x20` now calls recovered `zt_item_cycle_r24` at the R10 edge, preserves original `FF104A..FF104E` selection order and ROM-indexed `FF1051` attribute, and routes SFX `0x6B` through R16/R17. This is part of R127's transactional player + tile tick, not a fabricated weapon-action routine. A held button does not retrigger, and failure leaves state unchanged. Public isolated R10-R12 movement tests deliberately retain their previous behavior when not using the full event slice.
2. **Original Z80 driver bootstrap:** A validated ROM replacement now copies the original `0x058F78..0x05A803` Z80 driver image and performs the original recovered reset/bus-request sequence before publishing the new ROM state. Bad replacements preserve the old game/driver; successful replacements reset both. YM2612/PSG synthesis and complete Z80 instruction execution are still absent.
3. **Safe original sound-command stream:** Producer actions are checked against the original 64-byte ring's unread occupancy, preventing the native incomplete Z80 backend from overwriting pending original commands. A new native consumer API, `zt_port_pump_z80_sounds`, processes only fully recovered *local* R19 channel commands in original FIFO order. Incomplete packets, unresolved/deferred hardware callbacks, the known R19 command `0x02` two-argument metadata discrepancy, and unknown commands remain pending. Untagged bytes are skipped like the original dispatcher. This is NOT real music/SFX playback.
4. **No bogus fire success:** The incomplete native event-tick bridge explicitly rejects button `0x10` (including held fire), because the original firing/damage callback is not reconstructed here. No world or inventory state changes on rejection.
5. **Build hygiene:** Both original C collections and native host source remain separate. `make clean` now removes all new test binaries and the test dependencies include the new host module.

## Tested

- Exact 2 MiB ROM SHA-256: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.
- Clean GCC and Clang Linux builds; 48/48 ROM level maps and lifecycle checks; 1,536 R10-R12 movement slices; 49,152 R13 tile selections and all 13 tile event IDs (0–12).
- New R24 held/released weapon selection, original audio queue changes, stale/invalid inventory and cursor rollback, unread audio-ring overflow, and `0x10` fire rejection.
- New R19 sound-consumer tests across 64 ring starting positions, incomplete packets, wraparound, untagged bytes, unresolved command `0x02`, and deferred callback `0x16`.
- GCC and Clang ASan/UBSan tests for the R128 audio consumer, weapon selection, R127 events, and R126 movement modules; strict syntax checks for all 129 R91 C modules on both compilers.
- All 32 imported original C/header files byte-for-byte unchanged against R91.
- X11 program opens and closes cleanly on a virtual display with both compilers (diagnostic window only).

## Remaining major blockers to a playable PC game

The complete first-person world/wall renderer, original world startup external callbacks, actor population and AI, weapon firing/damage, the gameplay frame scheduler, Z80 music/sound sequencing and actual FM/PSG/DAC audio output. Unobserved indirect-call sites have not gained any verified original execution witnesses from these native tests. This is genuine incremental integration, not a playable release.

To validate locally using the user's own ROM:

```
make clean
make -j8 test ROM='/path/to/your/original/Zero Tolerance.bin'
```

No proprietary cartridge bytes belong in source archives, downloadable artifacts or test fixtures.
