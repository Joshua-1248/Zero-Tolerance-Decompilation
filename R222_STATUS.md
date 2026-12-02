# Zero Tolerance RE #9 R222 — transparent wall and actor coverage

Parent R221 `5d7c0f9`. This revision focuses on the remaining native-resolution visibility restrictions while retaining the asynchronous performance recovery. It does not claim full independent rendering or verified retail-game smoothness.

## Implemented

- The original depth-approved wall trace now permits a new opaque texture sample inside a native transparent lane when the actual VDP priority metadata proves plane B could cover the visible background. Original wall geometry, sample bounds, actor protection and foreground priority are still checked.
- Actor sampling can similarly fill a transparent lane inside a depth-approved packed actor store. It cannot recover an unobserved actor byte or independently depth-test all silhouettes.
- For tagged transparent ownership, VDP palette metadata now preserves both the visible background index (bits 0–5) and the actual transparent B tile palette bank (bits 6–7). This avoids borrowing a bank from a neighboring wall, actor lane or sky. Opaque-only APIs and ordinary RGB output are unchanged.
- Wall coverage eligibility is calculated once per native texel, followed by independent host-resolution projection and sampling of eligible rows. The worker no longer walks every host pixel merely to reject the same opaque native texel repeatedly. The two asynchronous rendering workers and existing optimized original gameplay and Z80 objects remain in place. No new timing or Smooth Presentation changes in R222.

## Verification

- R221 source fails the new wall interior, actor transparent lane and exact transparent B palette assertions. The final implementation passes them under GCC and Clang, including a noninteger 639×447 fit and the actual asynchronous GUI compositor fixture.
- The real VDP fixture includes a transparent wall lane in bank 2. Its sampled output has the exact expected CRAM color. Higher-priority A/sprites, stale/unproven bytes and protected actors remain guarded.
- 85 ROM-independent regression targets passed, 235 PASS entries. Four final focused ASan/UBSan runs passed (edge and GUI overlay under GCC/Clang). Both newly linked Linux executables identify as R222. Original 59 C files and all three original generated translations unchanged.
- Ordinary VDP output and historical opaque metadata digest across 96 synthetic scenes per compiler remain unchanged. Additional differential performance fixture verifies 32 randomized scenes and identical 1639×512 overlay pixels where no new transparency is applicable. Three runs each; median GCC overlay 5.877 → 5.472 ms, Clang 4.769 → 4.691 ms. Timing varies, including a slower individual run. This is not a live FPS measurement; no overall gameplay speedup claimed. See raw logs.

## Remaining limitations

The renderer remains a hybrid. Continuous geometry across native column boundaries, entirely independent depth/silhouettes, wall contraction, floor/ceiling, sky and weapon rendering still require implementation. The additional coverage is limited to supported original wall columns and captured actor stores. The user's actual visual fidelity, smooth motion and frame pacing are not established by synthetic tests. No retail ROM included or tested. R222 does not certify recovery of Smooth Presentation; the prior asynchronous worker logic and optional 15 Hz automap, 10 Hz AI scheduler and 15 Hz visual texture clock are unchanged with their existing limitations.
