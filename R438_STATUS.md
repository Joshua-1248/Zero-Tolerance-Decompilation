# R438 — ground-contact ordering and frame coordinator audit

Baseline: complete R437 archive, verified with unzip -t. Private retail ROM SHA256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`; excluded from package.

## Changes

- In `new/multiplayer/zt_mp_combat.c:transaction_tick`, all armed gameplay ground contacts are now pending until after the actor scheduler and geometry/discovery stage and before that participant's ordinary weapon call. Previously only properties 39 and 40 were deferred. Ordinary item and health receipts ran too early, before an original actor could inflict damage or change the shared map. The original changed-cell and retry helper is retained without new gameplay constants. The unarmed diagnostic API retains its earlier contract.
- Store armed ground pickup events independently of wall/motion tile events, including pickups that occur without a preceding door event. Play private pickup audio after actor, footstep and discovery sounds and before weapon sounds. Existing floor-based listener routing is unchanged. This is not full cross-player original link-cable audio equivalence.
- The original routine sequence is verified directly from 11 call instructions in the retail ROM: $16B0 -> $131E8, $16C2 -> $EC1C, $16C8 -> $D49A, $16CE -> $B9A6, $16D4 -> $E816, $16DA -> $ECE2, $16E0 -> $ECC0, $16E6 -> $B35C, $16EC -> $13182; $E89A -> $E3C4 (retry), $E8B4 -> $E3F8 (changed cell). Full E816 is not migrated; its original automap and hardware effects still need shared ownership.

## Verification

Both fresh GCC 14.2.0 and Clang 17.0.0 builds succeeded. Host sources freshly compiled and linked; reused generated native CPU/video/audio objects and original library inputs from the preceding verified worktree, whose source trees match. Both executables report R438. `verification/r438/` contains logs and exit codes.

- Final `test_r422_ground`: 1200 direct original $11AB4 comparisons per compiler (14 item types plus health, five characters, 16 floor indices); expanded inventory, capped item/health refusal, shared pickup ownership; staged observation confirms item is still present during discovery, failed discovery rolls back, successful contact follows; an explosion damages a full-health participant, who then takes the health pickup in the same tick, and the native explosion audio precedes the pickup. The last case is a controlled synthetic map fixture, not a retail map encounter. Late unsupported actor callback rollback also passes.
- Final `test_r420_shared_tick`: 720 committed ticks per compiler, 24 split-screen renders across all three environments and both modes, two humans/two bots with invincibility; simultaneous door and health receipt, private pickup audio, legacy five-slot inventory cycling. Separate injury fixture does not use invincibility. No physical hardware or 36-participant stress test performed.
- 59 original C/header and 3 generated CPU/video/Z80 source files remain unchanged from R437. No original source code, gameplay constants, timing rates or damage values changed.

## Coordinator audit / remaining work

`src/native_game_r158.c:zt_r164_loop_head` is the original worker boundary; `r240_pace_head` is an **optional PC frame-stability enhancement** gated by `g->stability.enabled` and real IRQ/raster events. It uses `ZT_R161_TARGET_VBLANKS=4` only while enabled; original execution otherwise reaches $1442 at native CPU/device boundaries. `new/multiplayer/zt_mp_mode.c:zt_mp_mode_vblank` unconditionally schedules its own transaction every fourth host VBlank, with input edge accumulation, while `src/gui_x11.c:r402_match_frame` runs that mode independently of the parked original worker. Equal target interval does not establish native frame gating. R438 deliberately does not invent a new interval or claim to have unified these paths. A shared worker requires explicit native frame-boundary and multi-participant ownership work with one-participant equivalence tests.

The native $16F2..$1722 tail terminates the sprite chain, calls $744 for SAT transfer, and writes a buffer sentinel; $1728..$1734 decrements a native countdown at $FF2724 and sets $FF2722 when it reaches zero. These are original frame-completion operations, not represented merely by the MP render loop. Further native automap/presentation, actor scheduling, audio routing, original Options entry, campaign progression and unified session remain unfinished. Complete visual parity and native link-cable equivalence are not established.
