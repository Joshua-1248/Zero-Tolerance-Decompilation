# R440 — RE #16 native frame-tail SAT completion

Baseline: the complete R439 archive created from R438 in RE #16. The original R439 archive remains untouched.

## Changes

- `new/multiplayer/zt_mp_hud.c` / `.h`: the private multiplayer render path now finishes the assembled sprite chain as at $16F2..$1706: clear the final link byte; if empty, write one all-zero record. `zt_mp_sat_finish` validates the source end pointer at $FF003E and queue pointer at $FF0036, calls the existing original C `zt_vdp_command_enqueue_r40` ($744), with the exact word count, source $FF0044 and VRAM destination $B800, and writes the $FFFFFFFF sentinel at the advanced queue pointer ($1722). It does not alter the shared gameplay RAM or participant RAM. The queue is private to the host render adapter.
- For native H40/$B800 views the adapter consumes these seven queued words using the shared original VDP control and untimed 68K DMA functions, temporarily enabling DMA and restoring the saved register 1. The VDP's normal SAT cache update is used; only records in the transferred chain are overwritten. Legacy non-native synthetic/diagnostic layouts retain a direct bounded upload. Actual original IRQ/VBlank queue scheduling and complete hardware state are not migrated by this change.
- Native HUD inventory/map/boundary descriptors and subsequent weapon/effect append both go through this path. The intermediate HUD-only and final weapon-composited views remain distinct host rendering operations for the existing enhancements. No original single-player source or gameplay rate, damage or motion constants changed.
- Original transition countdown at $1728 and its $173A/$1A40 consumer still need common mode-transition ownership. No isolated countdown is introduced.

## Verified on this host

- Fresh GCC and Clang host compile/link PASS, both report R440. Reused previously freshly built R439 native generated CPU/view/Z80 objects and recovered static library inputs, whose sources remain unchanged. Recompiled all production host inputs including the original queue C source. Build logs and per-test exit files in `verification/r440/`.
- New `test_r440_sat`: 648 direct comparisons per compiler against the recovered native code from $16EE (includes the $16F2 tail), stopped before $1728. All counts 0..80 and eight deterministic descriptor/queue-offset patterns. Original queue pointer, DMA command words, sentinel, and entire SAT RAM region compared; 103,712 DMA words per compiler on synthetic VDP state; byte checks for transferred data, untouched trailing VRAM, and sprite cache. Additional checks run the actual weapon append adapter on native layout, shrink the chain, verify retained but unlinked old records, test invalid count/pointers and active DMA guard, and retain the alternative diagnostic layout. No private ROM required.
- R439 ground-contact stage regression rebuilt and passed: 4,096 comparisons per compiler.
- 59/59 original C/header and 3/3 generated native source files unchanged versus the R439 archive. No change to the previous R439 combat adapter. Exact changed-file report in `verification/r440/source-integrity.log`.
- The new SAT comparison uses recovered C and a synthetic fixture. No fresh retail ROM playthrough, complete HUD/frame pixel parity, physical DMA cycle timing, or split-screen live gameplay test. The private retail ROM was not provided with the baseline. Prior retail results are historical only.

## Next development priorities

Migrate the actual mode-transition owner and frame gating, complete shared actor/automap/presentation/audio stages, and replace the independent multiplayer frame coordinator with common gameplay execution. R440 is a bounded native-render-path integration, not full engine unification or native link-cable parity.
