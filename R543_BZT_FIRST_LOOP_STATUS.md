# RE #19 R543 — first bounded BZT gameplay-loop return

Baseline R542. All three ROMs retain the same F12 menu, controls/configuration and multiplayer setup editor. No new prototype multiplayer backend has been created. July native first ordinary gameplay iteration now reaches the real loop entry `$13E0` following live wall/automap rendering, inventory HUD, camera-bob restore, empty events, idle inventory overrides and sprite/DMA list finalization. This is not yet a continuously playable campaign.

## Implementation

- `$1750 -> $F838`: reuse the existing retail native `$108D6` inventory HUD animation leaf. Its 272-byte corresponding July routine differs only in two RAM offsets and five tile-base constants; adapt these on scratch RAM and publish only the audited animation counters and sprite records. The four fixed edge sprites use the identical original queue format; the optional extra sprite uses July's original flag and tile ID.
- `$12904`: cold initial weapon-load branch. The exact ROM asset address is selected using the original BZT table, with retail `zt_vdp_command_enqueue_r40` reused for the identical DMA encoder. The original default/no-weapon branch immediately flushes one transfer using the same R40 consumer and native VDP model, then enqueues three further original transfers. Later active weapon selection/render callbacks are explicitly not implemented.
- `$1756 -> $F816`: existing R540 adapter invokes the common native camera-bob restore leaf `$ECC0` with the correct layout. `$175C -> $AEFA`: only the empty original event queue returns. `$1762 -> $1498A`: only idle inventory overrides and the non-callback periodic branch return.
- `$1768..$179C`: original sprite chain termination and DMA-list sentinel; same retail DMA enqueue routine. Timer/death branches and window recenter are guarded. Ordinary healthy first iteration branches back to `$13E0` at `$1800`.
- The next frame is intentionally not run automatically. Queued weapon/sprite DMAs (other than the no-weapon immediate transfer) remain pending exactly at the loop entry; they need the next original queue consumer path, not a synthetic upload. No claim of recurring gameplay or live BZT multiplayer.

## Verified per compiler (GCC and Clang)

55 real July ROM first-frame cases, 45 complete bounded first loop, 10 jump/crouch cases still stop at `$1744`, 30 displacements, 20 turns, 38 inherited guards. All five character cold starts, 10,240 bytes of previous raster transferred exactly to VRAM, original HUD sprite words and chain termination, weapon-source table and queued DMA descriptors; unarmed character's immediate 672-byte weapon transfer matches ROM bytes. 2,048 inventory animation combinations on two slot orders, optional and empty sprite queue/command-word checks, and invalid input/override guards. Audio regression, music/voice host options, shared keyboard and all three ROM identity checks pass. Xvfb F12 menu, Options, character select and frozen gameplay viewport passes on both executables. The shared retail multiplayer match itself and June gameplay were not replayed in this revision. No physical audio device, controller or GPU was tested. This is opcode audit plus ROM-backed native integration, not a full instruction-by-instruction emulator comparison.

## Next

Implement populated DMA queue consumption on the next gameplay iteration and its original scrolling/rotation path, then active weapon callbacks and repeated native ticks. Live actor processing, collision/event branches, vertical spans, map recenter, June gameplay and the shared live multiplayer backend remain blocked. The goal remains one engine and one multiplayer coordinator, with only verified revision-specific address/data/behavior adapters. Original C and existing common runtime sources remain unchanged (except revision string in `src/main.c` and the build dependency list). Original ROMs not distributed.

## Reproduction

From source root, build generated engine objects using the normal Makefile prerequisites, then use the focused builder. Set `BZT_3M`, `BZT_JUNE_ROM`, and `ZT_RETAIL_ROM` to the exact privately supplied ROM paths.

```sh
make -j3 build/r399_native_cpu_gcc.o build/r399_native_cpu_clang.o build/gcc_native_view_r158_gen.o build/clang_native_view_r158_gen.o build/gcc_native_z80_r164_gen.o build/clang_native_z80_r164_gen.o build/libzt_recovered_gcc.a build/libzt_recovered_clang.a
python3 verification/r543/build_all.py gcc test_r543_bzt_motion test_r543_beyond_cold test_r543_bzt_audio test_r543_bzt_host_options test_r542_shared_host test_r543_hud_leaf
python3 verification/r543/build_all.py clang test_r543_bzt_motion test_r543_beyond_cold test_r543_bzt_audio test_r543_bzt_host_options test_r542_shared_host test_r543_hud_leaf
python3 verification/r543/audit_rom.py "$ZT_RETAIL_ROM" "$BZT_3M"
```

Test logs and hashes in `verification/r543/`. The older revision tests still describe historical stopping PCs; the R543 copies describe the current behavior. The supplied native engine objects in the workspace were inherited from R542, while all changed translation units were freshly compiled and both full production executables relinked; packaged source includes the Makefile for full rebuilds.
