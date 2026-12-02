# RE #19 — R547: July BZT weapon controls and ammunition fidelity

Baseline: R546. This is a bounded native gameplay extension, not complete BZT combat or a complete campaign.

## Implemented

- Audited the original cartridge branches for ordinary weapon ammunition and periodic special equipment depletion. The original BLS instructions at $1181C and $11A8A clear the respective item when its balance is **less than or equal to** $0100. R546's equality behavior was incorrect; R547 corrects it. A balance above $0100 is reduced by $0100. The existing original statistic increment on the active item clear path is retained. Regression assertions have been corrected to match the ROM, not to preserve the R546 mistake.
- Side-swing unarmed directions 0 and 1: original $1348C..$13564 five-phase sequence, queued 672-byte weapon graphic uploads on phases 1 and 5, three intermediate sprite poses, empty-target selection. Both directions run in the genuine July starting map. Actual hits remain unsupported. The original branch at $14302 skips the Up-dependent direction adjustment; the input direction calculation now reflects that control flow.
- Type 8 activation: $14620, shared active item debit / digit / message handling, sound $1D, four-phase recoil callback $1395A and the extra muzzle-flash sprite (nine pixels above the main sprite). The admitted path is deliberately limited to a clear-world, empty-actor, no-interaction case. Native tests exercise this with a controlled open-cell RAM fixture using the authenticated July ROM's data. This is not an emulator differential trace or proof of live firing in the unmodified map.
- Explicit preflight for type 8 actor selection, nearby breakable tiles, impact allocation and close-range special-tile action. Unsupported callbacks stop before committing sound, ammunition or attack phase. The ordinary collision geometry is reused from the shared retail collision leaf; projectile-specific solid classifications are kept in the BZT adapter. All three characters carrying type 8 initially still stop at $141EC (impact allocation) in the unmodified July map; their ammunition remains intact. Do not describe type 8 as fully playable.
- Existing shared F12 configuration, native VDP/DMA, input and retail multiplayer admission preserved. No second HUD or multiplayer system introduced.

## Verification

Both GCC and Clang production executables are freshly linked from the updated source objects and retained unchanged common engine objects. Both report R547. Each passed the tests in `verification/r547/build-*.log` and `shared-*.log`: 516 active ammunition boundary cases (types 8/12), two live side swings with graphic restoration, 196 earlier weapon ticks (67 unarmed + 129 type 12), 1,435 control/stance ticks, 320 recurring ticks, 55 ROM-backed first-frame cases, 38 unsupported-state guards, 2,048 HUD animation combinations, five character cold starts, 3,261,232 recurring DMA source-byte comparisons, audio and host Music/Voice settings, shared keyboard bits and three-ROM identification/admission. There is no fresh physical controller/audio, X11 interactive, retail match, or June gameplay test. All 59 original-C files and 343 of 346 inherited production files are byte-identical; the three changed production files are src/main.c and two BZT headers, with one new BZT header. The original ROMs are not distributed. Existing licensing and credits are preserved; no new third-party code or assets added.

## Next blockers

1. $141EC / $1BF90 impact-actor allocation and its original frame, sprite, and lifetime callbacks. This blocks ordinary starting type-8 shots; do not fake effects or remove the guards.
2. Full-screen automap Start-edge path $16B8..$16F6 (mode flag at FF06D6 and original routine $2BCC; verify entry and resume sequence before implementation).
3. Special equipment callbacks and health/armor/damage HUD; remaining actors and renderer branches, including $8B50; map recentering, June gameplay and common live BZT multiplayer.
