# Zero Tolerance (Sega Genesis) — RE #6 R139

**This is a native-C DEVELOPMENT build. The authentic main menu does NOT display yet.**

## Faster workflow from this revision

Rather than fixing a startup callback, rerunning the game and waiting to see the *next*
unsupported call, `scripts/recovery_pipeline.py` now inspects the recovered original
R44 title/menu source as a group. It generates a source-backed callback ledger and
reports what is implemented, what remains, and where the corresponding R91 assembly
listing is located (when R91's assembly folder is provided). The same command can
build and run all ROM-independent GCC+Clang tests automatically.

Observed in this revision: 17 distinct top-level menu callback targets in the
recovered C, 5 have native bridge implementations and 12 do not. This is *not*
a full-game dependency count, and an assembly label alone does not mean a
function's behavior or runtime reachability has been verified.

The next original startup callback is **0x001F72**, whose recovered R91
assembly describes a VDP bulk-transfer loop. Do not fake it or assume all
other startup dependencies are solved.

## Native source-backed progress

- Recovered original `0x001A34` VBlank counter wait, with independent host
  clock driving the minimal recovered original `0x000AA2` interrupt path.
- Recovered original `0x001A0C` VDP clearing operation.
- Integrated the `0x0C633A` sound command producer into the original Z80 ring.
- Integrated original `0x000CAA` and `0x000C5A` VDP clearing loops.
- Preserved all original R91 41 C/header files verbatim.
- Retained R133 SHA-256 auto-detection of the user-owned original ROM.

This is not full VDP/DMA/VBlank emulation: the native engine still needs
reconstructed original game scheduling, the menu tile/plane/sprite renderer,
audio synthesis, and the rest of the startup/menu/gameplay callbacks.

## Suggested analysis/test toolchain, not final runtime

- **SMD DGX v1.7** (https://github.com/lab313ru/gpgx_debugger): frame-accurate
  reference emulation with 68000/Z80 breakpoints, VDP/RAM snapshots, and MCP
  agent-driving interface. Its author verifies Windows; Linux was not yet
  manually verified as of the referenced v1.7 release. Do not claim it's
  running on Linux without compiling and testing it.
- **Ghidra 12.2 headless**: scripted 68000 cross-reference/call-graph discovery,
  decompiler output and routine grouping. Batch scripting is supported by
  Ghidra's official `analyzeHeadless` tool.
- **Unicorn M68K**: offline original-ROM-vs-native-C register/RAM comparisons.
  Analysis/test only. No original cartridge ROM included.

**Important:** Neither SMD DGX nor Unicorn is part of the final game executable.
No automated decompiler can guarantee faithful, complete, immediately playable
native C without validation against the cartridge.

## Verification completed here

- GCC and Clang: full `make -j6 all test-native-raster` **PASS**.
- Native VBlank / VDP clear / Z80 event / first remaining callback tests:
  **PASS** on both compilers.
- GCC / Clang ASan+UBSan startup tests: **PASS**.
- R91 imported C/header integrity: 41/41 SHA-exact **PASS**.
- Original cartridge gameplay/menu frame comparison: **NOT RUN** because the
  verified private retail ROM is absent from this workspace.

## How to reproduce the automated recovery audit

```sh
make recovery-audit
python3 scripts/recovery_pipeline.py --run-tests
# Optional, if the separate R91 archive is available:
make recovery-audit ASM_DIR=/path/to/R91/asm REFERENCE=/path/to/R91
```

The generated report lives in `reports/R139_MENU_DEPENDENCY_REPORT.md`.
The full machine-readable dependency ledger is in
`reports/R139_CALLBACK_LEDGER.json`. The report's pre-generated version
contains R91 source locations from the separate R91 reference archive.

## User time and release policy

The user does not need to repeatedly replace and launch binaries to report
that the unfinished menu still does not start. Future development can use
this automatic ledger and offline differential tests, with hands-on user
testing reserved for significant playable milestones. This is not a promise
of background work, and no native-game-runtime substitution is authorized.
