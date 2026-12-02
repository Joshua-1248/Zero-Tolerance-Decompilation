# R386 — Native attack call journal (experimental)

Continues R385. All implementation changes are confined to `new/multiplayer/zt_mp_actor_pool.[ch]`. Original code, generated native CPU, production executables and live host remain unchanged.

## Implemented

- Opt-in `zt_mp_actor_behavior_pass_attacks`: preserves native state-8 melee ($1A9FC), state-9 clear visibility action ($1AA76), and countdown 5/4 sound calls. Legacy interfaces still defer these ticks. NPC-owned action ticks remain unsupported and defer.
- Melee journals native D800 callback arguments (magnitude 900, signed word direction) and D740 command 27. Clear ranged branch uses the original $E1A/$EB2-dependent RNG thresholds (1024/no draw, 768, 512, 379), and distance*2 magnitude with strict <1024 callback boundary. A failed random test requests sound 30; a successful test outside range produces neither hit nor sound. Countdown 5/4 journals sound 30 and resumes native range tail.
- Explicit selected-participant attack modifiers replace camera-player RAM reads. Events record actor slot/generation, participant, floor, source pose, direction, magnitude, and original sound ID. Journal traversal order follows native actor order. Entire RAM/lifecycle/clock/journal transaction rolls back on later unsupported callbacks. No actual injury, audio playback, network transport, death handling, or live scheduler wiring is performed. The consumer must coordinate damage and sound with the world transaction before committing a live tick; same-tick damage changes to participant state are not yet modeled.

## Verification

Clang: 6,400 native scheduler/call comparisons (4,096 ranged: 1,162 hit calls, 1,417 sound-only, 1,517 silent; 1,152 melee; 1,152 windup sounds). All 16 floors, 48 map IDs and 36 participant slots represented in controlled fixtures. Direction includes positive and negative X and diagonal cases. 6,400 duplicate tick rejections and 256 later-callback rollback checks. Reference uses recovered native C and a test-only raster observer at D800/D740 entry, native phase guard to suppress injury, and temporary floor swap during D740 to suppress device side effects. Reference scratch stack, player proxy and explicitly different camera modifiers are excluded from equality and adapter preservation is checked. This does not verify actual injury or audio playback. Initial trace used CPU user pointer that the production hook treats as a game object, causing a segmentation fault; corrected the fixture to use a separate observer pointer. Initial rollback fixture assumed incorrect pool order; corrected using captured order. GCC strict compile passed; full GCC differential execution not done. R385 and R382 rebuilt and rerun (16,000 differential comparisons; 2,688 legacy deferrals). Existing GCC/Clang coordinator and Spycam tests passed. No production rebuild, sanitizer, or hardware run. Retail ROM SHA-256 verified; ROM and save excluded.

## Reproduce

```
make -j2 build/test_r386_attacks_clang
ZT_AUDIO_DEVICE=null ./build/test_r386_attacks_clang '/path/to/Zero Tolerance.bin'
make -j2 build/test_r385_sight_clang build/test_r382_windup_clang
make test-r370-multiplayer test-r371-spycam
```

Next: transactional recipient-specific injury delivery, per-view audio routing, NPC attacks/death, live shared scheduler integration.

Source integrity: 5,510 of 5,513 inherited regular files byte-identical. Modified: Makefile and experimental actor pool C/header.
