# R395 — Authoritative native soldier activation

R394 baseline. The existing R393-named menu launcher is unchanged; its sibling preview binaries are rebuilt. Original gameplay source (including reconstructed and generated CPU code) is unchanged. This is an experimental multiplayer release, not a complete implementation.

## Implementation

- `new/multiplayer/zt_mp_spawn.[ch]`: use the original `$B9A6` ray pass in scratch RAM to discover class `$66` soldier markers at the original `$9226` tile dispatcher. Replay that dispatcher in a separate scratch image with captured native operands and participant pose. The original native allocation/descriptor path creates callback `$1A92A`, consumes the marker and emits the spawn sound. Reconcile only validated actor-list/record changes, RNG/list-owned fields and the consumed marker. No invented enemy stats or sprite records. Unsupported marker classes are deliberately not committed. A conservative nearby-marker prefilter avoids extra raster passes when no candidate is close enough.
- Discovery uses each live participant's own map, floor and heading, including bots, not the selected spectator camera. Replays in participant order and ignores markers already consumed. A full actor pool does not allocate more actors. Native actor generation tracks new slot ownership.
- Optional lifecycle spawn stage is connected to the existing live preview after the armed world tick and before respawning. All changes are in the outer multi-world scratch transaction; a failure discards the entire tick, including spawn events and tile mutations. New actors first receive their scheduler update on the next tick. This is a deliberate multiplayer timing policy; not a claim of exact full retail frame ordering.
- Spawn sounds are appended to the existing committed combat audio journal, filtered by participant floor, with once-per-tick listener cursor. Existing weapon, movement and enemy sounds retained.
- The original native renderer can still activate unimplemented actor classes in its private presentation copy. This revision solves authoritative activation only for class `$66` soldiers. Other types and actual pickup collection are not connected. The additional discovery ray pass may cost CPU time near markers; no performance benchmark was performed.

## Fresh verification

Both GCC and Clang rebuilt and ran the same controlled real-ROM High Rise fixture: actual map 16 floor 0 marker at (4,1), pose at (3,1), heading 0. Two participants in slots 0 and 35 viewing it result in a single new soldier (pool 1 -> 2), marker removal, valid new generation and sound 38 routed once to the selected listener. Independent full native `$B9A6` ray-pass hook at `$9236` compared all 72 actor-record bytes after the four-byte list link and confirmed identical consumed marker. The same marker was exercised in an actual initialized lifecycle with a deliberately rejected late spawn stage: verified full session/world/member rollback, successful retry, subsequent native actor tick, no duplicate journal. Controlled pose placement is a test, not a full playthrough.

All 48 map identities ran 120 initial-pose ticks with the authoritative spawn stage enabled, in each compiler: 11,520 total committed ticks. High Rise map 16 activates three soldiers per compiler; other maps did not activate any soldier from initial poses. Not exhaustive exploration. Live X11/XTest 180-tick saved Basement (GCC) and fresh High Rise (Clang, characters 0 and 4) passed movement, firing, Spycam and independent 32x32 automap. Native PCM generation and existing sound routing passed; physical audio/controllers not tested. No fresh host menu test; unchanged host launch binaries.

Initial compilation failed because a new include preceded the POSIX feature macro; fixed and retained build logs. Private retail ROM and save hashes remain as previous revision; neither distributed.

## Reproduce

```
make -j2 build/test_r395_spawn_gcc build/test_r395_spawn_clang build/test_r395_retail_world_gcc build/test_r395_retail_world_clang
for cc in gcc clang; do
  ZT_AUDIO_DEVICE=null ZT_MP_TRACE_DEFER=1 ./build/test_r395_spawn_$cc "$ROM"
  for m in $(seq 0 47); do ZT_AUDIO_DEVICE=null ./build/test_r395_retail_world_$cc "$ROM" "$m" 120; done
done
make -j2 build/zt_mp_r393_gcc build/zt_mp_r393_clang
```

Extract all four executables from the binary package together. Existing launchers `zt_pc_r393_gcc` and `zt_pc_r393_clang` use their same-named sibling preview executable. Filenames intentionally remain R393 for compatibility. Logs and controlled fixtures are under reports/r395.

## Remaining blockers

Other enemy and pickup spawn types, pickup movement/receipt callbacks, remote-player sprites, expanded inventory and remaining weapon types, native elevator/level transitions, exhaustive exploration and production multiplayer validation. The original production single-player executables and full-map zoom remain intact. No claim that multiplayer is finished.

Source integrity: 6,101 of 6,107 inherited archive files byte-identical by SHA-256; 6 modified, 219 added (including test logs and audit), none missing. All implementation edits under new/multiplayer.
