# R373 — shared mutable tile-event stage (experimental multiplayer backend)

Continues R372. New production-independent module `new/multiplayer/zt_mp_tile_events.[ch]` adapts the existing R13/R14 retail semantic tile-event handlers to a detached level owner and per-participant movement context. Original C, generated CPU, single-player, production executable, menu and save serialization remain unchanged. Match launching remains disabled; playable executable version R371.

## Implementation

Capture the current original grid, tile property and collision table, level ID, original map pointer, FF62F3/FF62F4 replacement bytes, FFCCD6 fallback, FF0EB8 dirty flag and bounded FF0EC6 mutation queue. Capture actor boundary gate FF116E alongside R372 actor movement state. Validate the queue pointer and level ownership before any update. Select the event via original R13 lookup and execute the existing R14 semantic handler, not new gameplay rules. Stage actor/world updates on copies and commit only on valid outcomes. The original 16-record queue is retained; full queue semantics and out-of-range fallback are preserved. Explicit drain copies a prefix to a caller-owned buffer and removes that prefix without resetting the map or dirty flag. A change result includes original bus address, previous/replacement byte and requested sound ID; no link packets, live rendering or audio playback are performed. The host must eventually own event dispatch, queue consumption and frame/audio integration. Actors are processed serially by an eventual level owner, not concurrently writing the struct. A different level is rejected. A participant cannot inadvertently apply an event to another level.

## Verification

`tests/test_r373_tile_events.c` exports twelve entry symbols from the existing generated CPU object using objcopy for test linking only. In each compiler, 128 controlled samples for each event ID 0..12 (1664 cases); 1536 execute actual generated native handler bodies. For IDs 9/10 four neighbor conditions tested; IDs 11/12 include 32 full-queue cases and 32 out-of-range fallback cases per handler. Compare actor fields, shared grid, fallback, dirty flag, all queue fields, sound-call ID/count and return stack. Scratch hardware I/O callbacks return zero/discard writes, so hardware/audio output is not verified. Original link mode disabled. Handler calls are direct; they do not verify full original dispatcher execution or a full game tick. ID 0 compares unchanged state without calling a handler. All 36 participant IDs are used; shared contention on one synthetic replacement cell records exactly one mutation for the first participant, with later participants seeing the updated grid. Wrong-level operation rejected, explicit queue drain preserves changed tile.

Native campaign fixtures boot 12 retail map slots (00,01,02,03,10,11,15,16,20,21,22,23) with controlled initial level selection followed by 120 ordinary idle VBlanks. Capture actual completed loop-head map and actor state. One representative interior cell per event ID present per map, test on a scratch copy (controlled pose, no live game relocation). 68 cases per compiler, 56 nonzero handlers, including 24 map mutation handlers. IDs 7/8 absent among selected representative interior cells; covered by controlled synthetic tests. All 12 captured queues empty at capture, populated queues tested synthetically. GCC and Clang logs byte-identical. 3,464 scoped cases total across both compilers, including 3,184 actual handler calls. R370 coordinator and R371 spy bindings regression rerun. No production build or physical controller/display testing in this revision. No live multiplayer, NPC state, pickup state, weapon attacks, door animation, player collision, cross-level traversal or sound rendering integration yet. Native maps were observed individually; simultaneous shared world tests use the detached module, not live participants.

## Reproduce

```
make -j2 build/test_r373_tile_events_gcc build/test_r373_tile_events_clang
for cc in gcc clang; do
  ZT_AUDIO_DEVICE=null ./build/test_r373_tile_events_$cc '/path/to/Zero Tolerance.bin'
done
make test-r370-multiplayer test-r371-spycam
```

Next: native pickup/actor record ownership, independent health and inventory lifecycle, integrate shared level actors and interactions with native simulation. Keep match launch guarded until genuine shared-world gameplay works. No ROM or user save distributed.

Archive integrity: 5,322 of 5,324 inherited regular files remain byte-identical; only Makefile and README changed.
