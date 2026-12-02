# Zero Tolerance RE #9 — R226 actor hidden-background composition
Parent: R225 `183f9d7`.

The asynchronous overlay now supplies the R225 hidden-plane color-index metadata to the actor sampler. If a finer sampled actor texel is transparent, the original opaque lane belongs to the software playfield, and the verified pre-actor lane is zero, the sampler reveals the actual underlying VDP layer. The visible palette entry must match the native pixel. Missing/invalid hidden data, foreground ownership, and unverified pre-actor/overlapping actor data retain the previous conservative fallback. The legacy actor APIs retain their previous behavior. No live gameplay RAM or original VDP output is modified.

## Verification
- Both optimized host executables freshly linked with the existing optimized game/audio objects and report R226.
- 13 focused ROM-independent regression targets passed: R205 window, R206 segments and original, R207 actors, R208, R209, R210, R212, R214, R215, R217, R223, R224. 84 PASS log entries (overlapping coverage).
- Actual asynchronous GUI fixture demonstrates that the old actor API leaves an opaque native pixel, while the new actor API recovers the original hidden plane A pixel. Independent oracle uses normal VDP composition with B removed. Guards tested for invalid hidden metadata, invalid pre-actor capture, and foreground ownership. Both compiler builds pass.
- GCC and Clang combined AddressSanitizer/UndefinedBehaviorSanitizer GUI fixture runs passed.
- All 59 original_c files and the three original generated translations remain unchanged from R225.

## Limits
This is a targeted actor silhouette correction, not a full independent depth buffer or renderer. Actor overlap restoration, independently projected background geometry, and live retail-ROM visual verification remain outstanding. No changes were made to Smooth Presentation or the independent clock implementations. No gameplay FPS improvement is claimed. Focused tests only, not a complete regression sweep. Source archive excludes ROM and Git metadata; local revision history remains in the working tree.
