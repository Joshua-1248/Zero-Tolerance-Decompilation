# Zero Tolerance — RE #6 R149: native gameplay bridge checkpoint

**Status: development only; NOT playable.** No retail cartridge bytes bundled.

## Scope and authenticity
- Retains R148's original-ROM intro / character-selection X11 frontend.
- An original menu-confirmation event can now atomically stage the cartridge's original $102C/$10DC level loader, $1154 pre-stage, ROM-backed $A9CE tile remapping, $1184 CPU state, $109E6 graphics/inventory initialization, $1256 level grid and $12B6 spawn.
- All stage data are written into a detached copy of the native game state and committed only if successful. The original inventory, rendering and audio rules remain authoritative; no character is silently revived to force entry.
- The next unimplemented original gameplay setup is **$001198**. This is a boundary, not a claim that the full $102C path is finished.
- The original recovered R10/R11/R12 movement and collision slices are connected to a persistent 60 Hz host loop, after a *valid* character confirmation.
- Temporary developer-only scene adapter projects the **original ROM collision grid** into a configurable-size RGB framebuffer (tested at 320×224 and 640×360). It is NOT the Genesis 3D wall renderer: no cartridge textures, sprite/actor renderer, original perspective, real combat or HUD. It cannot stand in for 1:1 graphics.

## Original frontend integration limit
The current intro progresses into the Marine character-selection interface. The complete original title → New Game / Options path, in particular the original roster/character availability initialization, is not yet ported. Character-selection entries initially read as unavailable/deceased. The new world view is therefore tested by a direct ROM-backed fixture, not by proven end-to-end normal-launch gameplay. `tests/test_r149_frontend_world_x11.py` is an **unresolved integration probe**, not a passing acceptance test. Do not run it as a release gate or bypass real character availability.

## Test coverage (private verified retail ROM; not distributed)
- GCC and Clang clean builds and full `make test ROM=...`: PASS.
- Original 48 world/level combinations: PASS both compilers, including prior-level $A9CE tile conversion, original VDP clear, $1184/$109E6 inventory graphics setup, data integrity and atomic rollback on unavailable graphics bus.
- Original player movement/collision: 60 update slices after a loaded level.
- Temporary collision-proxy scene: 48 ROM world/level layouts, 576 movement slices, guarded arbitrary-sized output; visibility in 29/48 layouts, NOT 48 correct full rendered maps.
- GCC and Clang AddressSanitizer/UndefinedBehaviorSanitizer: PASS for new campaign handoff.
- Original normal-launch X11 intro → Start → character selection → Esc smoke test: PASS on GCC and Clang. Does NOT confirm a menu→game entry.
- All 59 imported R91 C/header files are unchanged; existing Git lineage retained.

## Next blockers, in priority order
1. **Restore the original title/New Game/Options and character roster initialization.** Don't fabricate available character flags.
2. Continue original campaign post-setup from $001198, including required audio, VDP, and actor initialization, with transactional fallbacks.
3. Connect original actors, weapons, damage, HUD, and a complete, faithful game scheduler.
4. Recover original 3D wall projection / textures and substitute the accurate renderer for the provisional collision proxy; optional higher internal rendering resolution can then be developed without changing gameplay.

No static recompilation or CPU emulator is used as the final engine. The private cartridge reference is for local verification only and must not be packed into release archives.
