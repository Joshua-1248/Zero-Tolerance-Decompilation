# R433 — native High-Rise active effects

Baseline: R432. Retail ROM SHA-256 verified by the test fixtures. All original C/header and generated 68000/VDP/Z80 sources are unchanged (62 files). Both executable targets built from the final source. No retail ROM is distributed.

## Original code authority and integration

- Original `$E816` computes the current cell and `$E8B4` calls `$E3F8` when it changes; its dispatch table maps properties 39/40 to `$2682`. The pickup retry path is not an effect activation. R433 runs that native effect dispatch after geometry and before the continuous `$ECE2` sprite/weapon sequence. The earlier pickup stage otherwise remains in the inherited multiplayer coordinator. The bridge uses the committed cell and projects the shared RNG, preserves private effect fields `$FF1074..$FF1081`, and suppresses hardware uploads only in scratch execution; art is supplied to the player's viewport. This is a targeted bridge, not a complete migration of `$E816`.
- Remove the forced zero of `$FF1074` and active-effect bypass after `$ED3A`. Native `$2404` now executes through the original gate, including `$26DA`, `$27F8`, `$28F6` and `$D800` when invoked by it. Commit native effect state, injury words, radio queue, inventory, RNG and sound commands. Preserve native weapon actor and map mutations. Do not rerun gameplay while drawing additional views.
- The host's optional cheat controls are scoped to the participant. Restore infinite ammunition before the effect stage, so the optional cheat does not undo a native armor debit. Expanded inventory projects the hidden vest through the existing inventory transaction hook and captures native debit/depletion. No new injury magnitudes, RNG rules or animation constants.
- Render native active-tail tiles `$545..$572` using the original 368 longwords from ROM `$16E058` (VRAM `$A8A0`); upload only when the captured sprite records reference them. Existing ordinary High-Rise art remains intact. View and Spycam present the committed sprite records.

## Test scope

`tests/test_r433_active_effect.c`: controlled synthetic contact/active-effect fixtures compared against direct original routine execution. 64 native contact activations, 2,560 effect frames, 96 health changes, 12,328 sprite descriptors, 768 sound commands, 224 secondary-active frames. Secondary state is initialized by directly invoking `$28B4` in the reference fixture; native actor callback delivery is NOT verified. Includes optional invincibility/infinite-health and four hidden-vest debit/depletion/invincibility checks.

`tests/test_r433_effect_render.c`: actual retail High-Rise floor 0, tile (30,1), zero-based. Controlled starting position with changed-cell pointer, not an end-to-end live approach to the tile; two humans, invincibility enabled. Verify private activation, six active frames, 12 split-screen/Spycam presentations and exact native SAT/art with no gameplay state mutation during rendering. Audio command IDs are compared, not audio playback fidelity.

Existing combined gameplay, ordinary sprite tail, High-Rise tail presentation, sprite prefix, and weapon-world regression suites rerun from the final source. See `verification/r433/` for final logs and exit status. Early build failed a warning-as-error in the new test's indentation; corrected in final test. Earlier exploratory logs are retained and distinguished by name. Main version strings checked as R433.

## Remaining limits

The full native top-level coordinator and session are NOT unified. `$28B4` actor-triggered effect delivery remains outside this migration, although progression of seeded native state is tested. Native actor scheduling, automap, frame gating, full audio routing, complete visual/live multiplayer parity and original Options integration remain incomplete. Existing host-specific sound listener routing is retained; native sound command comparison does not prove multiplayer spatial audio parity. All retail behavior is authoritative; no new game rules were added. Do not describe R433 as a finished port or a proof of every native execution path.
