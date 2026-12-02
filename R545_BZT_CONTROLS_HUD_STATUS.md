# RE #19 R545 — July BZT controls, inventory and stance rendering

## Implemented
- Original C-button rising edge rotates the five-slot inventory through the existing recovered retail `zt_item_cycle_r24` routine with the July attribute-table relocation; uses the original selection sound through the existing BZT sound dispatcher. Held C does not rotate every tick.
- Original weapon selection, lowering (+8 to 32), load/DMA, raise (-1), same-kind request handling and supported idle callbacks. No fabricated active firing or combat.
- Jumping and crouching now pass the ordinary scaled wall-rendering route instead of stopping at `$1744`. The retail `$D202` and July `$DA28` 540-byte scaled column routines differ in four operand words. The existing retail body is shared with a July relocation argument. Normal unmasked wall spans use the shared native renderer, existing clip/tail logic and VDP/DMA. Empty-cell and exact no-op origin leaves admitted; unsupported shape/actor/masked/special paths remain guarded.
- Periodic roster equipment slot 6 type 1 callback `$1498A -> $11A5E`: original phase (+48 modulo 128), debit 0x100, VDP command setup and depletion state. Other active override paths remain guarded.
- Shared keyboard mappings, F12 lifecycle, HUD sprite/animation and inventory cycle, VDP, DMA, audio and multiplayer configuration are retained. No separate BZT host engine or multiplayer system.

## Verification (each compiler)
- 1,435 completed native ticks across all five characters: 223 inventory ticks and 64 stance ticks per character. 25 original selection edges; held inputs do not repeat; 230 nonzero-height frames; jump/crouch return to zero. The 55 first-frame motion cases now all return to `$13E0`, including all ten vertical inputs (30 displacements, 20 turns).
- Inherited recurring gameplay tests: 320 ticks, 145 scroll changes, 3,261,232 DMA bytes compared with RAM/ROM sources, zero mismatches.
- 2,048 HUD animation combinations; periodic equipment debit/depletion/VDP command/disabled-slot fixtures; sprite queue, five cold-start equipment/graphics paths, 38 isolated unsupported-state guards; startup audio PCM and Music/Voice options; shared keyboard bits and exact multiplayer ROM guard all pass.
- All 59 protected original-C files unchanged, 332/339 existing production C/H files unchanged. Source layout check passes. Both compiler native engine objects were rebuilt from source; fresh full executables report R545. Original opcode evidence and native regression logs are in `verification/r545/`. Native tests are not full emulator differential gameplay traces.

## Remaining
Live fire/combat and special weapon actions, Start/map switching, extended pad latches, active actors, special tile/renderer paths and map-window recentering are unfinished. Only the July prototype gameplay paths were exercised. Retail gameplay and June gameplay were not replayed. Shared retail scaled-column body was factored without changing the retail operands; a full retail visual differential is still needed. Prototype live multiplayer remains disabled, physical controller/audio hardware not tested. No ROMs are shipped.

## Rebuild
Use the existing Makefile prerequisites and generated engine sources. With the private ROMs set as `BZT_3M`, `BZT_JUNE_ROM`, `ZT_RETAIL_ROM`, build engine objects from source using `make -j4 build/r399_native_cpu_gcc.o build/r399_native_cpu_clang.o build/gcc_native_view_r158_gen.o build/clang_native_view_r158_gen.o build/gcc_native_z80_r164_gen.o build/clang_native_z80_r164_gen.o build/libzt_recovered_gcc.a build/libzt_recovered_clang.a`.
Then run `python3 verification/r545/build_all.py gcc test_r545_controls test_r544_recurring test_r543_hud_leaf test_r542_shared_host test_r543_bzt_motion test_r543_beyond_cold test_r543_bzt_audio test_r543_bzt_host_options` and repeat with clang. Run `python3 verification/r525/check_source_layout.py`. See source and test logs for scope.

X11 production regression: shared F12 options, character selection, live overlay and resume pass both builds. The sustained movement sequence still reaches `$8B50` (34 GCC / 35 Clang ticks); this is not a fully playable campaign. The test exits zero; a synthetic Escape key release produces a BadWindow warning after exit, and ALSA reports no physical device.
