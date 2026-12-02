# Zero Tolerance RE #9 — R231: true startup intro bypass
Parent: R230 `8f37bce`.

## Implementation
- The saved F12 Enhancements option `skip_intro_parts` is retained for configuration compatibility, but the menu now calls it **Skip Startup Intro (next launch)**. It is loaded before the reset thread starts and latched for that launch. No input press is required. Toggling takes effect on the next launch.
- The generated host-only adapter bypasses the two original splash call sites `$A2C -> $5711E` (SEGA) and `$A32 -> $1CDEE` (copyright, Accolade, Technopop). The original reset, sound initialization, mode-3 setup, title setup and menu remain in the execution path. No loop advancing hundreds of VBlanks, synthetic PC jump, or fabricated title screen is used. On the original game-over/reset path, those same splash calls are bypassed again when the setting is latched on.
- Both keyboard and gamepad intro-skip interception paths are removed. Start and other input go through the existing ordinary controller path; original briefing `$CAA4E`, character selection `$C6362`, and level entry `$102C` are not skipped. The original title animation/initialization still runs normally.
- No changes to the R230 shading, Smooth Presentation, Window-Resolution 3D, or independent cadence logic.

## Verification
- Both GCC and Clang rebuilt the host-adapted original game module with the existing optimized flags (`-O1`), then linked fresh R231 native Linux executables (`--version` checked).
- `make -j3 test-r231 test-r165-cheats test-r160-enhancements test-r160-direct test-r159-host test-r156-timing`: six focused targets passed, 22 PASS lines including the four modern-controls and resizing results.
- The R231 test executes the actual adapted generated `$A22` entry with synthetic ROM data and intentionally stops at the first original splash or title setup entry. With skip off, reaches `$5711E`; with skip on, reaches `$1CF36`, skips two calls, executes zero intro VBlanks, and preserves the expected stack and mode state. Both compilers also execute actual original post-title call sites to the briefing, character selection and level initialization entry boundaries in both modes. Copied/scratch CPU and non-boot game calls are not skipped. This is entry-boundary testing, not full retail startup or gameplay.
- Baseline R230's adapted object fails the new enabled-skip startup test. Its disabled-skip case passes.
- The updated retail-ROM test `make test-r165-intro ROM=/private/path/to/retail_ROM` compiles with both compilers and is intended to check both boot modes and Start-to-gameplay. It was not executed: no retail ROM is available. No guarantee of retail boot-to-gameplay parity is claimed.
- All 59 original C files and all three original generated translation modules are unchanged. No new rendering fixes, performance claim, or full regression sweep in this revision.
