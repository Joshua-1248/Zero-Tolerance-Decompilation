# R142 full sweep — scope and residual blockers

**Status: tested source recovery, NOT a playable game.**

Audited original title path `$0029DA`, VDP register loader `$000BF2`, VDP command queue `$000744–$000803`, hardware readiness `$0C5BB6`, link processing `$000D36`, text formatting `$05755E`, status graphics `$00D98E–$00DAB7`, decimal glyph writer `$01E00E–$01E04B`, and first missing original menu graphics/state dispatch `$001D46`. Revalidated original renderer tests, retail-ROM loading and R10–R14 player/map event slices. The complete actor AI, sprite/VDP presentation, main timing loop, Z80 execution, audio generation, and game-mode transitions are not implemented. There is no valid claim of interactive title/main menu or playable campaign.

Original `$001D46` has multiple conditional paths. On one branch it jumps into `$011286`; on another menu-graphics/state path it reaches `$00D494`. These require tracing complete original state setup and the relevant source call graph, not default 'success' stubs. The Z80 readiness handshake `$0C5BB6` remains an explicit unresolved dependency of the queue flush if invoked on the R44 level/status path. Original R43 main-menu bootstrap currently reaches `$001D46` first.

The script `scripts/recovery_r142_title_audit.py` produces `reports/R142_REAL_TITLE_CALLBACKS.md` and `.json` using `original_c/menu_graphics_r43.c`. The older R139/R141 `scripts/recovery_pipeline.py` deliberately audits the different original R44 `$002CEC` path; its statistics should not be reported as the authentic five-slot title/menu's remaining work.

Reference testing is supported by a **private** verified original 2 MiB cartridge byte stream (SHA-256 as documented). Neither cartridge bytes, M68K execution runtime, debugger binaries nor proprietary original game assets are bundled. GCC and Clang binaries are compiled manually translated native C, not a static 68000 recompiler. Unit and original-code tests do not establish complete scene/playability parity.
