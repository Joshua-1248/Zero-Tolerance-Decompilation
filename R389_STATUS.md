# R389 — armed coordinator, bot combat, PvP and native viewport prototype

This is a consolidated **experimental source revision**, not a completed or production-playable multiplayer release. The production binaries are the unchanged R388 builds (including full-floor automap). The original ROM, quicksave, original reconstructed ASM/C, and generated CPU source are not changed or distributed anew.

## New behavior

- `zt_mp_weapon_step` executes the original reconstructed `$11C2C` weapon routine on private scratch RAM with the retail ROM. Four selected weapon kinds (8, 10, 12, 14) are supported. Native ammo debits (including the fractional amount for kind 10), fire edge, weapon phase, hit parameters and ordered sound commands are captured. Target list uses the original `$167B0` selection code over a projected, same-floor visible roster, with a 64-record native pool capacity. Participant projection and visibility prefilter are new host policies, not exact native depth-buffer targeting. Wall-impact world effects are not committed. Other weapon kinds, expanded-bank firing, selection/cycling and complete weapon animation/last-round transition are not verified or supported. Unsupported cases defer; no unlimited-ammo or approximate damage substitute.
- `zt_mp_gameplay_armed_tick` links weapon input to the existing R388 movement, shared tile and R387 native combat transaction. Routes hits to participant-specific injury or supported NPC callbacks with lifecycle validation. Co-op suppresses player-to-player hits, Deathmatch permits them. Ammo, injuries, lifecycle, sound journal and movement commit or roll back together per level. Weapon events deliver to same-floor listeners. Cross-level whole-session rollback is not implemented.
- `zt_mp_bot_command` selects nearest hostile on the same floor and implements deterministic native-heading aiming, BFS route decisions and fire-edge commands. Actual bot firing/defeat verified in a controlled Deathmatch fixture. Full navigation across real level geometry, inventory selection, respawning and behavior breadth are not complete.
- `zt_mp_armed_session_tick` connects the armed coordinator and awards committed PvP defeats; score limit verified. Existing coordinator time-limit behavior retained. No respawn or end-of-match production UI.
- `zt_mp_native_view` runs the original first-person raster routine over authoritative world RAM plus independent participant pose and composites it using a verified original initialized VDP playfield. 256x80 scene only, independent viewer buffers; source runtime must be parked and its native template must match the requested world/floor. Original source player's sprite list is excluded. No per-player weapon/HUD, remote participant sprites, independent other-floor/other-level initialization or live presentation backend.
- Corrected a real address error in older *new/multiplayer* adapters: original `$D992` and `$128C2` test A6-32766, which is FF0002 for A6=FF8000, not FF8002 (inside map RAM). Weapon scratch releases its private DMA gate because it has no live DMA reader; other detached guards now use the real gate address. The original game files are untouched. Updated R374/R375 fixtures to use the correct address.

## Verification

Both fully GCC and fully Clang configurations passed identical final R389 outputs: four weapon call fixtures, controlled Co-op friendly-fire suppression, Deathmatch lethal hit and score limit, autonomous bot kill, once-only sound journal, NPC injury, other-floor exclusion, late actor rollback. Real saved retail basement map 32, floor 0: two distinct native rendered headings, split-screen composition, coordinator Spycam render callback, source nonmutation, other-floor rejection, and one successful idle armed tick. The saved fixture had zero active actors; this is not a real retail combat playthrough. The initial idle test deferred on FF8002 map data; after correction it commits. Tests use exact private retail ROM; audio device set to null (no listening or physical audio test). The real save is optional and not bundled.

Fresh R388 movement 2,304 differential comparisons per compiler and R387 combat 8,320 differential comparisons per compiler, plus R370/R371 mock coordinator and Spycam, all passed. R374 pickups and R375 shared items were rebuilt and rerun; see exit files and logs. Earlier development errors included sound journal overflow assumption, wrong rollback fixture (hit replaces callback), duplicate test-main linkage and false DMA guard. Final relevant runs passed. No claim of full native weapon differential coverage or physical controller tests.

## Remaining production blockers

Full player/actor/level lifecycle (including retail actor spawn and map transitions), all weapon types and inventory/animation, pickups and complete world callback wiring, respawn and match lifecycle, participant sprites and HUD, cross-level first-person view initialization, audio-device playback (the current output is a committed journal only), multi-device live input and X11 match launch. GUI Start Multiplayer remains disabled rather than launching a broken session. Do not label this release finished multiplayer. No production executable rebuilt or replaced in this revision.

## Reproduce

```
make -j2 build/test_r389_weapons_gcc build/test_r389_weapons_clang
ZT_AUDIO_DEVICE=null ./build/test_r389_weapons_gcc '/path/to/Zero Tolerance.bin' '/optional/path/to/zt_quicksave.dat'
ZT_AUDIO_DEVICE=null ./build/test_r389_weapons_clang '/path/to/Zero Tolerance.bin' '/optional/path/to/zt_quicksave.dat'
make test-r388-gameplay ROM='/path/to/Zero Tolerance.bin'
make test-r370-multiplayer test-r371-spycam
```
Omit the optional quicksave argument for controlled combat-only tests. The native weapon entry is exported by objcopy for test targets; generated CPU source remains unchanged.
