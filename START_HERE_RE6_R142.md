# Zero Tolerance (Sega Genesis) — RE #6 R142 FULL SWEEP

**This is a native C development build, NOT the playable 1994 game.**
It still does **not** display the original title screen or interactive main menu.
Your original retail cartridge ROM is required at runtime. No ROM or original game assets are shipped in the ZIP.

## What changed since R141

- **Correct main-menu target:** normal startup now uses recovered original R43 graphics `$0029DA`, associated with the original five-entry menu input routine `$0C6362`. R44 `$002CEC` is a separate **level/status-selection** screen and is retained only as a diagnostic model. Startup now first applies the original `$000BF2` VDP register-table loader; this is **not** a complete prior cartridge boot.
- **Original seven-word queued VDP commands:** imported exact, unchanged R91 models `$000744–$000803` (VDP enqueue/flush), link handoff `$000D36`, and Z80 handshake metadata. VDP queue work remains honestly blocked at the original Z80 readiness call `$0C5BB6` when reached from the R44 path. Z80 execution itself is not ported.
- **Original status graphics `$00D98E–$00DAB7`:** native C ROM-indexed status bar/tile writer, with bounded busy-state handling. Original-68000 differential testing identified and corrected a real off-by-one palette threshold: original changes on **strictly greater than** 20/40/60/80, not greater-than-or-equal.
- **Original decimal glyph pair `$01E00E–$01E04B`:** native C interpretation of original unsigned base-10 tile loop and original VDP commands.
- **Actual main-menu graphics startup:** `0x0029DA` now executes ten native source-backed callbacks, then correctly stops at unrecovered original `$001D46` (further menu-state/graphics dispatch). It does not pretend to have completed the title or main-menu input loop.
- **Automated audit:** `scripts/recovery_r142_title_audit.py` now inspects the correct R43 entry and generates `reports/R142_REAL_TITLE_CALLBACKS.md` and JSON. It finds 9 distinct callback targets; 8 have bridge cases and 1 is outstanding. An implemented bridge does not imply full frame/VDP parity.
- **Unchanged original source:** all 49 R91 imported `.c` and `.h` files were compared byte-for-byte with the complete R91 archive.

## What actually passed

- Clean GCC and Clang Linux builds, `make -j8 test ROM='...your original ROM...'` including 48/48 retail levels, ROM SHA-256 validation, movement/collision, event/weapon/audio queue cases, and the existing renderer properties.
- Original-reference 68000 vs native C tests (developer-only Unicorn) for all retained R59–R135 modules, the R141 menu text formatter, R142 VDP queue, R142 HUD, and R142 decimal tiles.
- New R142 status graphics: 104 ROM-free synthetic inputs **per compiler**, plus 75 direct 68000 differential scenarios **per compiler**.
- New R142 decimal glyph writer: synthetic scenarios **on both compilers**, plus 19 direct original-68000 differential inputs **per compiler**.
- R142 VDP queue 3 direct 68000 comparisons per compiler; full R142 startup boundary test passed both GCC and Clang with real retail-reference bytes.
- AddressSanitizer+UBSan for the new menu status, counter, VDP queue and startup unit test harnesses on both compilers.

Private 2 MiB test ROM SHA-256:
`02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

## Current behavior of the binaries

`zt_pc` (GCC) and `zt_pc_clang` (Clang) auto-detect the exact retail ROM next to the executable by size and SHA-256, regardless of filename:

```sh
./zt_pc
# or
./zt_pc_clang
```

They currently **exit with an explicit incomplete-original-menu message** at `$001D46` rather than launching an inauthentic PC menu, which is intentional and prevents false claims of success. `--play` remains the **separate diagnostic movement/map viewer**, not the real Genesis game.

Run diagnostics only if needed:

```sh
./zt_pc --play
make -j8 test ROM='/path/to/your/original/Zero Tolerance.bin'
make recovery-r142-title-audit
```

Original-M68000 tests require a separate reference-only Unicorn development library; it is not linked to or shipped with the native game.

## Next engineering priorities

1. Recover **`$001D46`** correctly, including its original menu selection branches and their successor routines (`$011286`, `$00D494` or other verified paths as applicable).
2. Connect original Genesis tile planes, sprites and VDP timing to an actual host window; verify reference frames against SMD DGX snapshots. Neither a fabricated title graphic nor a PC lookalike is acceptable.
3. Restore authentic `$0C6362` input transitions and startup scheduling, then original New Game / Options transitions.
4. Recover native Z80 sound driver scheduling, YM2612/PSG effects and audio output, plus gameplay scheduler, AI, damage and the full first-person world renderer.

Native C remains the final runtime. Reference emulation, Unicorn, M68K disassembly, and SMD DGX are **development/testing tools only**.
