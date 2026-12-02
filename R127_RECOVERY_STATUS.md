# Zero Tolerance (Sega Genesis) — RE #5 R127 native integration

**Status: Native development branch, NOT PLAYABLE. No ROM included or distributed.**

## Provenance

- Based on surviving R126 native source (descendant of R100) plus original R91 reverse-engineering C/ASM; missing R118–R121 worktrees were not merged or certified.
- Recovered and locally verified the user's retail ROM from R91's byte-exact data-only assembly. Exact 2,097,152-byte SHA-256: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.
- Original recovered source from R91: 26 C and header files are SHA-256 identical; no original files edited. R91's 68000 ASM is kept as independent reference.
- Tool sources recovered: BlastEm libretro and standalone source ZIPs; native GNU binutils M68K 2.44 tools extracted and verified with `moveq`/`rts` assembly-disassembly smoke test.

## New original-code-backed work

1. R13 `0x00A1D2` original event dispatch table + R14 12 original tile event handler models. The new native `zt_port_step_player_event_slice` composes a RAM-backed R10/R11/R12 player movement/collision pass with R13/R14 event application. It preserves R126's previous isolated movement API for exact baseline comparisons.
2. R14 tile mutations 11/12 write the real original 14-byte record at RAM FF0EC6 and advance the original FF0EC2 queue cursor. They replace the live map byte and update the mirrored native map and FF0EB8 flag. An uninitialized cursor (the original R35 world-startup dependencies are still missing), unsupported linked packets, or hardware callback failure abort the entire tick.
3. Original tile mutation SFX ID 0x67 flows through the R16 68000 audio descriptor dispatcher and R17 original command encoding into a persistent 8 KiB Z80 RAM image and 64-byte command ring. Original audio flag and channel state are read from and committed to game RAM. This is a command producer, not YM2612/PSG synthesis, so original audible playback remains incomplete.
4. Final player-cell pointer FF0E12 is calculated after movement/events using the exact 68000 `0x00E870–0x00E886` / `0x00EA4A–0x00EA60` integer tile arithmetic, with checked 32×32 map bounds.
5. Full tick is transactional: movement, tile mutation record, sound command, and cell-pointer changes publish together. Error cases preserve the prior game RAM and audio state.

## Tested

- Both GCC and Clang normal Linux targets pass clean builds, with `-Wall -Wextra -Werror -pedantic`.
- 48/48 retail-ROM map loads, baseline R126 1,536 movement slices, ROM-reload/level lifecycle tests pass unchanged.
- 49,152 original map cell event selections match the exact original ROM event/property tables.
- All IDs 0–12 covered in controlled native scenarios, with valid no-link mutations for 11/12 and original R16/R17 sound packets verified.
- Explicit missing-startup, unsupported-linked-tile, full mutation queue, invalid Z80 cursor, and other rollback checks pass.
- GCC and Clang AddressSanitizer/UndefinedBehaviorSanitizer pass with original recovered C compiled under sanitizers.
- GCC and Clang X11 frontend startup and window-manager close tests pass; this is the **existing diagnostic inspector**, not gameplay.

## Still blocking playable game

- Original R35 startup external callbacks and full 68000 game loop.
- First-person world/wall rendering, live enemies/AI, weapon damage, and actual Z80/YM2612/PSG sequencing/music/SFX output.
- The R127 path is currently callable by the native engine code; the GUI entry remains a diagnostic, not a live game loop.
- Unobserved 22 original indirect call sites require normal gameplay execution traces, not forced synthetic execution.

The original ROM is required from the user at runtime. Do not add the verified temporary ROM, or any proprietary original cartridge payload, to archives or releases. Do not distribute the non-playable development build as though it were the finished port.
