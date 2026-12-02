# Zero Tolerance RE #9 — R227 wall/actor depth composition
Parent: R226 `2d9337d`.

The asynchronous overlay now invokes `zt_r227_actor_overlay_at`. When a finer actor sample is transparent and the captured pre-actor lane is verified and opaque, the sampler uses the original depth-approved wall column, if present, to reconstruct the wall at the host-pixel coordinate. The projected column uses the existing R223 interpolation, source ROM metatexture, and original shade map. Outside the wall it can use the R224 validated background column; a zero lane reveals the hidden VDP layer when the R226 ownership/palette checks permit it. Unverified, overlapping actor, unsupported projection, and foreground cases retain the conservative behavior. Existing R226 and older entry points remain unchanged in behavior.

## Verification
- Both optimized Linux executables freshly linked against existing optimized game/audio objects; both report R227.
- 13 focused ROM-independent targets passed (86 PASS log entries, overlapping coverage): R205 window, R206 segments and original, R207 actors, R208, R209, R210, R212, R214, R215, R217, R223, R224.
- R217 actual GUI/worker fixture compares R226 native wall restoration against R227 independent wall sampling through an actor hole; checks unknown/overlapping pre-actor guards and exact complete viewport against the direct compositor. Both compilers pass.
- GCC and Clang ASan/UBSan combined compositor fixtures passed.
- All 59 tracked original_c files and all three original generated translations are unchanged.

## Limitations
This is a targeted improvement to composition inside original depth-approved actor stores, not an independent depth buffer or a full high-resolution renderer. Overlapping actor reconstruction and unsupported wall/background cases remain conservative. No retail ROM was available for live visual or performance verification. No gameplay FPS improvement is claimed. Smooth Presentation and independent update clocks are unchanged. The complete regression suite was not run. ZIP excludes ROM and Git metadata; local Git history is preserved in the working tree.
