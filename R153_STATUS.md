# Zero Tolerance (Sega Genesis) — RE #7 R153

**Classification:** native-C reverse-engineering development milestone. **NOT a finished or fully playable PC port.** Derived exclusively from the original Sega Genesis 68000 instruction listings and the exact retail cartridge for local tests. ROM is **not distributed**.

## Recovered original behavior

- New `src/native_level_status_r153.[ch]`: original `$057E0C..$057EC3` level statistics callback invoked as the **first** callback inside `$00B8FC`. Original A6-relative campaign state, actor linked-list checks (`FF24E8`/`FF24EA`), class/flags test, 1,024-cell grid scan (`FF7CD6`, per-tile property lookups at `FF7BC6`), classification of the original tile ranges `0x29..0x2B` and `0x65..0x6A`, count cap of 99, original `$01E00E` VDP two-digit counter, and `FF272E`/`FF272C` state updates.
- On original zero-remaining branch, the original `$01E0C2` queue insertion is now reconstructed: store ROM message address `$01E7B8` in original 16-slot queue (if room) and mark `FF272C=0x00E1`.
- The unimplemented callback boundary in the **live native campaign handoff** advances from `$001298` to **`$057EC4`** (the second callback called from `$00B8FC`). This is an honest execution boundary, *not* an assertion that the whole `$B8FC` routine is implemented.
- Isolated, independently tested original `$00B910..$00B984` level-number display glyph calculation from retail ROM table `$00B992..$00B9A7`, writing to `$FF6506/$FF650A/$FF650E`. Not called in the live campaign yet, because `$057EC4` and original `$001D46` video-mode dispatch must run first.
- Per-call invalid-pointer and busy-VDP guards reject unsafe states; campaign initialization already stages writes and commits atomically. No substitute enemy AI, combat, new front menu, fake password encoder or replacement original renderer.

## Verification

- Exact original 2,097,152-byte private retail reference SHA-256: `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.
- New `test-r153-status` **25 synthetic scenarios each under GCC and Clang**: nonzero status early return, actor filters/count, map filtering/count, HUD command data, queue insertion/full queue, unsafe-pointer rejection, busy-queue failure and all 16 display-number cases. PASS.
- Original-ROM `test-r149-campaign` **48/48 level handoffs each under GCC and Clang**, with hardcoded independent expected original progress counts (per original level) and zero-count completion status. PASS.
- Entire inherited ROM-backed `make -j8 test` suite: PASS (not the separate optional Unicorn original-CPU differential suite).
- Normal-launch retail X11 F12 overlay open/dismiss/exit, GCC and Clang: PASS.
- New test code and native stats under GCC and Clang AddressSanitizer and UndefinedBehaviorSanitizer: PASS.
- GCC and Clang native Linux binaries compile with `-Wall -Wextra -Werror -pedantic`: PASS.
- `original_c` retains all 59 original archived R91 `.c/.h` files unchanged.
- No direct original-68000-versus-native Unicorn differential for the R153 functions yet. The original disassembly and ROM-backed level fixtures provide evidence but are not instruction-by-instruction equivalence proof.

## Remaining work and exact next dependency

`$057EC4..$057F97` (per-level status/password fields) and `$058720` password serializer (called at `$057F84`) must be reconstructed and tested before `$00B8FC` can complete. Then finish `$00B910..$00B990`, including the original `$001D46` video mode dispatcher / `$011286` branch. Only then is the second `$0133A4`, `$0012A4..$0012B0` queue reset, `$0012B6` spawn-cell scan, and the remaining `$0012F8..$0013D6` actor/game scheduler setup safe to activate as the genuine original execution path.

Original title/New Game/Options startup, original 3D/textured gameplay, actors/enemies, combat, complete game scheduler, sound synthesis, and higher internal resolution are **not complete**. The current ROM-derived intro and character selection and provisional diagnostic gameplay viewport remain as in R152. AVP-style host gamepad bindings and F12 host overlay remain intact; no physical-controller hardware acceptance test was done in R153.

## Reproduce

```bash
make -j2 all
make test-r153-status
make test-r149-campaign ROM='/path/to/your/original/Zero Tolerance.bin'
make -j8 test ROM='/path/to/your/original/Zero Tolerance.bin'
make test-r152-f12-x11 ROM='/path/to/your/original/Zero Tolerance.bin'
./build/zt_pc    # or ./build/zt_pc_clang; user-owned ROM required
```

The downloadable archive includes full source, `.git` revision history, and two native Linux development executables. It **does not** include the original cartridge or extracted graphics/sound data.
