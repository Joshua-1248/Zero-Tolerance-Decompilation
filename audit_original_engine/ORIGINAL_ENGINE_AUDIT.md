# Zero Tolerance — original-engine fidelity audit

RE #15; verified release R425 and unreleased R426 worktree. Read-only audit, not a new game release. No game source was modified during this audit. R426 is not accepted as a parity release.

## Authority and coverage

The user-supplied 2 MiB retail ROM has SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. The recovered `src/original_c` tree and register-level C reconstructions of the Motorola 68000 game/view programs and Z80 sound driver are the source corpus. These are reconstructions, not a claim of access to Technopop's original human-authored source. The actual production build also adapts generated C through `tools/r208_adapt_game.py` and later build hooks; an untouched generated file does not establish that the PC port executes original behavior without modification.

All 59 files in `src/original_c` plus the three generated CPU/view/audio C files are byte-identical to R425. The source inventory includes 890 C/header/Python/JSON/assembly-related source, configuration and test files in the seven audited trees, totaling 472,511 lines. The generated 68000 code contains 62,681 STEP occurrences at 34,705 distinct ROM addresses, with 3,007 generated function definitions (not 3,007 necessarily distinct original functions). The Z80 reconstruction has 2,627 instruction locations. The call and RAM reference tables contain 5,439 generated direct call/flow edges and 7,276 frame-relative RAM references. These are structural counts, not percentages of original executable code recovered, and speculative/overlapping entries are not automatically validated as reachable.

Independent direct-call opcode decoding against the retail bytes passed 1,886 distinct annotated direct call address/target/annotation tuples, including all 21 focused frame call checks. The 109 other call annotations are listed separately and not claimed verified. No complete independent CPU instruction semantics audit or exhaustive dynamic trace of all reachable paths was done. The indexes are the starting point for such a review, not a declaration that every instruction and all gameplay behavior are understood. The original ROM and assets are excluded from this report.

## Critical finding: moving affects weapon aim in the original

Verified by original ROM call instructions and recovered original routine bodies. A6 is $FF8000.

- $EC1C uses signed movement words at $FF0E82/$FF0E86, increments the phase at $FF0E26 by their absolute-value sum, calls $EBE0, and checks the threshold 40. The offsets come from the original table at $ECA0. The phase-index calculation is `(phase >> 4) & 28` (signed right shift in the original).
- At $EC56/$EC5A the signed pitch/yaw offsets are written to $FF0E2A/$FF0E28. $EC5E–$EC70 saves the actual yaw, two direction-vector words and vertical displacement to $FF0E2C–$FF0E32.
- $EC76 adds pitch to $FF0E1A; $EC7A/$EC82 adds yaw, masks to 511 and writes $FF0E04. $EC8E/$EC92 loads the matching two direction-vector words into $FF0E00/$FF0E02 from the ROM table at $8124. The original zero-offset branch clears both offsets.
- $16C2 calls $EC1C; $16C8–$16DA subsequently calls $D49A, $B9A6, $E816 and $ECE2. $ECE2 calls $108D6 and then $11C2C at $ED36. $ECC0 is called **after** this at $16E0. It restores the saved actual orientation/direction and vertical word if the offset pair is nonzero.
- $11DC2 and $11DD4 read the direction words and use them in projectile initialization. The original aim path at $12066 also checks the live vertical word before the target query at $12078. The target projection at $12092/$120A0/$120A6/$120AA directly multiplies by the same displaced direction words. The camera displacement is therefore part of native combat; it must not be implemented as presentation-only bob.
- R426's 704 isolated camera/restore comparisons demonstrate its captured pose and footstep behavior in the tested fixture, not weapon equivalence. The experimental `src/multiplayer/zt_mp_combat.c:transaction_tick` runs weapons before actors, camera and discovery. `zt_mp_camera_tick` executes both $EC1C and $ECC0 on a private copy and retains offsets, and `zt_mp_camera_pose` only applies them to discovery and display. Thus the actual combat-order discrepancy survives these successful tests. Do not ship it as a fidelity correction or use those tests to declare aim parity.

## Original frame pipeline, with ownership and unresolved gaps

The direct call sites below were checked against the raw ROM. The order applies to the normal frame path; conditional branches, interrupt timing and mode transitions must still be respected. The host must not turn every original conditional stage into an unconditional call.

| Call site / routine | Native responsibility | Current multiplayer difference |
|---|---|---|
| $1442 head, $1452/$57E0C, $145E/$22BE | Main-loop gates, periodic work | Separate lifecycle and fixed four-VBlank tick; complete original gating not shared. |
| $1464/$1E0FA | Radio | Private participant queue; actual VDP output assembled by host. |
| $146A–$1618 | Original scroll and display handling | No complete original display sequence for each participant. |
| $162C/$79A, $1630/$D36 | Native pre-movement work | No proof of complete equivalent processing in MP. |
| $1642/$23C2 | Metatexture animation | Shared native phase implementation; verify full frame timing, not just isolated phase values. |
| $1648–$1680 | Original input and pause/link gating | Host command construction and multiplayer rules remain separate. |
| $1680/$DAB8 | Motion, collision and associated native events | Native bridge and host commit adapter; inventory selection timing still partly in separate MP weapon function. |
| $16B0/$131E8 | Actor scheduler | Multiplayer proxy scheduler and targeting are not the original full coordinator. |
| $16BC/$1C410 | Conditional original serial-link stage | Original two-console link semantics are not the same as requested local co-op/deathmatch extensions. Preserve original SP behavior; specify extension ownership separately. |
| $16C2/$EC1C | Native walking displacement/footsteps | R426 experimental camera snapshot bridge restores too early for weapon processing. |
| $16C8/$D49A | Vertical/raster displacement work | Scratch view is not a complete equivalent native frame. |
| $16CE/$B9A6 | Original world geometry and discovery | Native discovery bridge present; separate repeated render scratch path. |
| $16D4/$E816 | Automap | MP HUD builds map separately, rather than committing this full native stage. |
| $16DA/$ECE2 | Sprite, HUD and weapon phase | MP weapon stage runs earlier and uses proxy hit list; separate HUD composition. |
| $ED36/$11C2C | Weapon execution | Must receive actual native camera-displaced direction and vertical words and native geometry dependencies. |
| $ED44/$2404 | Conditional additional display processing | No proof of complete MP parity. |
| $16E0/$ECC0 | Restore orientation/height | Must occur after weapon/sprite stage, not before weapon processing. |
| $16E6/$B35C | Door timers and wall restoration | Native timer bridge tested; complete call order matters. |
| $16EC/$13182 | Periodic equipment use | Native hook bridge added in R424; timing follows shared frame in final architecture. |
| $16F2 onward, $171A/$744 | Sprite/display queue completion and frame gates | Original completion and VBlank/DMA timing are not fully integrated. |

## Presentation and session audit

Single-player's `src/native_game_r158.c:game_thread` drives the original program from $200 or campaign $102C, and uses the original $1442 loop. `zt_r164_loop_head` performs host services and captures pose/RAM snapshots; `zt_r158_game_vblank` advances the worker's hardware/timing handoff. `src/native_present_r158.h` distinguishes original 320×224 VDP composition (plane A background, plane B HUD and original 10,240-byte packed 3D raster at VRAM $20, sprites and CRAM) from optional Smooth Presentation scratch rendering. Exact gameplay should not be dependent on presentation refresh rate. Any explicit enhancement must stay opt-in and retain the original path when off.

In contrast, `src/gui_x11.c:r401_multiplayer_mode` closes the single-player audio device and creates `ZtMpMode` with `zt_mp_mode_start`, using separately booted native templates. The `if(v.match)` branch calls `r402_match_frame` and bypasses the normal worker. `src/multiplayer/zt_mp_mode.c:zt_mp_mode_vblank` advances one match tick per four host VBlanks. `zt_mp_lifecycle_tick` copies participant/world state, runs radio/phase, dispatches the armed session, then equipment and respawn. `zt_mp_combat.c` imposes its own order, and `zt_mp_weapon.c` builds temporary actor lists, filters targets by host sight, captures weapon SAT separately and suppresses some device/world writes. `zt_mp_hud.c:zt_mp_hud_frame_roster_view` builds a scratch VDP, reselects environment, rasterizes scratch geometry, overlays weapons and handles automap separately. These are useful bridges, but they prove the engine remains architecturally divided. Sharing individual functions or a window does not establish parity.

Original display review must include original title/options/selection, palette fades, floor-specific environment/background/lighting, sky and scroll, all raster/wall/ceiling/floor modes, actor depth and sprite ownership, original HUD messages/equipment/damage/status, weapon timing/placement, automap, Z80 effects/ambient commands, transition presentation and campaign completion. The original game is the reference for all those elements. This report identifies core boundaries, not a completed semantic review of all branches in those systems.

## Migration gates (not implemented here)

1. Derive a native stage/call order from original execution traces, including gates and side effects; compare baseline single-player against the retail reference with all enhancements disabled. Record complete frame traces, state spans, display commands and sound commands. No invented movement, weapon, actor or rendering behavior.
2. Put participant projection/ownership at the native frame boundaries. Native world stages execute in their original order; multiple players only require explicit ownership, targeting, collision and mode-rule extensions. Do not replace single-player with the currently divergent match loop.
3. Correct the demonstrated weapon/camera order: actor stage, native camera displacement, view/automap, weapon/sprite processing with displaced state, then native restore. Do not preserve just the yaw visual effect. Test native projectile direction, hitscan target choice and injury/knockback/height/weapon timing together. Directly compare against original execution with identical movement and weapon input.
4. Consolidate original display and sound command generation and then share presentation. Verify exact unenhanced visual parity across all environments, stairs, lifts and doors; enhancement code must be distinct and optional.
5. Establish one game worker/session with a one-participant compatibility mode, then multiplayer participant contexts and mode rules. Integrate setup into the original in-game Options menu. Verify campaign progression and repeatable entry/return behavior. Test multi-player behavior separately where retail had no equivalent.
6. Only release after a regression sweep and fresh GCC and Clang builds. Do not claim isolated routine comparisons or synthetic map tests are equivalent to complete retail runtime parity.

## Contents and limitations

- `source_inventory.tsv`: SHA-256/line counts of all audited files. `protected_source_integrity.tsv`: original/reconstructed protected code matches verified R425.
- `m68k_instruction_index.tsv`, `m68k_function_index.tsv`, `m68k_edges.tsv`, `m68k_ram_references.tsv`: complete structural indexes for the recovered generated 68000 modules, not a semantic decompilation completion proof. Generated functions may be alternate entries in the same original routine. Edge PCs are associated with preceding translated STEP and source line; use source lines to confirm exact edge attribution.
- `generated_host_hooks.tsv`, `adapted_build_hooks.tsv`: explicitly named `zt_r...` hooks found by the scanner (28 occurrences in adapted build); other forms of host modifications require further review.
- `z80_instruction_index.tsv`: recovered Z80 instruction locations.
- `retail_frame_call_checks.tsv`, `all_annotated_direct_calls_rom_check.tsv`, `other_call_annotations.tsv`: raw machine-word target checks and excluded annotations.
- `audit_recovered_code.py`: reproducible read-only structural scanner. Run against the project and exact private ROM; it does not regenerate protected-source comparison, which was performed separately against the R425 archive.

This is an audit checkpoint only. No changed gameplay binary is released. R425 remains the last distributed baseline; its two executables were verified by archive-entry hashes. R426's existing build and test logs are not evidence of full native coordinator equivalence. The original source was not changed in this audit. Complete manual semantic review, independent emulator/hardware differential verification of the full frame and remaining session unification are outstanding.
