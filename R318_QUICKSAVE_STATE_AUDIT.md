# Quicksave / Quickload implementation boundary (R318)

## Source-backed constraints

The port runs translated C routines, not a fetch/decode interpreter. `src/native_game_r158.c::game_thread` calls the original reset or campaign function; the native C call stack can be parked inside IRQ, DMA or other translated functions at a VBlank. Replacing 64 KiB of RAM or setting `ZTCpu.last_pc` while that stack is parked would not transfer execution to the saved PC. A raw dump of `ZTR158Game` also contains locks, pointers, host resources and callback addresses and is not a portable save format.

Use a request consumed by the game thread at the existing original $1442 main-loop hook `zt_r164_loop_head`, after `r240_pace_head` returns and before the next gameplay pass. At this boundary the original stack return $E14 distinguishes a real campaign from the $E68 demo (`r315_real_campaign`). The expanded bank is initialized by `zt_r308_loop` immediately before that hook in the generated R317 wrapper. Validate no fault, no IRQ, genuine campaign and stable inventory (no active transaction, retired or suspended bank). Reject unsafe points; do not silently capture titles, password screens or the middle of an elevator/death transition. A request can wait until a safe boundary or fail cleanly. The load path must restore at the identical execution boundary, with the original call stack shape checked; support loading from a fresh process only after establishing a tested native entry/resume path. Do not jump to arbitrary ROM PCs.

## State groups to capture

| Group | Source and state |
|---|---|
| 68000 | `native_m68k_rt_r158.h::ZTCpu`: registers, USP, flags, interrupt mask/level, cycles, IRQ and raster deadlines, step accounting; separate 64 KiB work RAM (map, actor state, items, doors, timers, roster, RNG). Exclude live callback/ROM/RAM pointers. |
| VDP | `native_menu_vdp.h::ZTNativeMenuVDP`: VRAM, CRAM, VSRAM, registers, SAT cache, command/read latches, pending FIFO and DMA phase/timing, beam and IRQ status. Rebind callback/user pointers only after validation; do not serialize their addresses. |
| Z80 | `native_z80_r164.h::ZTZ80`: primary/alternate regs, PC/SP, interrupt state, bank, T-state and resume state, 8 KiB RAM; reconstruct bus callbacks. |
| Audio | `native_audio_r164.h::ZTAudio`: YM/PSG synthesis and timer state, timestamped pending event queue, clock and resampling accumulator. Never restore ALSA handles, WAV handles, mutexes, worker identity or stale PCM ring. Drain/reset output queue on successful load. |
| Inventory | `inventory_re12/zt_inventory_hooks_r312.c` holds thread-local `live` bank, separate from native RAM; synchronize the full logical bank, active mask, selected slot, scroll origin and launch-latched mode. Refuse incompatible mode unless a tested conversion exists. Do not replay pickups to restore an exact quicksave; native equipment effects are already in saved RAM/VDP. |
| Host timing | `native_game_r158.h::ZTR158Game`: frame/IRQ/audio clock origins, VBlank/tick counters, cadence deadlines and gates, pacing and responsiveness state, input edge/pending action semantics. Exclude pthread/cond/lock, pointers, observers and transient render worker jobs. Explicitly decide which enhancement configuration is save-scoped vs retained from current user configuration. |
| Presentation | Rebuild render snapshots, cached HD HUD/3D data, map tiles and presentation cache after load; do not preserve stale worker results. Clear held input and pending one-shot actions on load to avoid firing/scrolling from a stale key. |

## Acceptance tests and staged implementation

1. Pointer-free field schema with version, exact retail ROM digest, validated length and payload digest. Write temp file in same directory, flush and atomic rename; preserve previous good slot on write failure. No native struct/padding dumps, no raw pointers, no ROM embedded. Reject truncated, corrupt, unsupported or mode-incompatible state before touching live state.
2. In-memory capture/apply at $1442 with test-only requests. Run deterministic input sequence, save, advance N passes, restore and replay; compare native RAM, VDP, registers, Z80, audio events and full extended bank at corresponding heads on GCC and Clang. Check with original and expanded inventory, responsive movement, and smooth presentation combinations. Include ammo consumption, actor movement, door opening and map changes.
3. Add file persistence and cross-process resume only after proving the boundary and rebind path. Protect old save when any validation or write fails. Do not claim cross-process load until separately exercised.
4. Add individually configurable keyboard/gamepad Quicksave and Quickload actions (proposed defaults F5 and F9, subject to checking existing bindings). Trigger once per edge, not while typing passwords or editing bindings. Add feedback on success or failure. Test the real window, menu persistence, conflicting bindings and original controls. Keep executable names `zt_pc` and `zt_pc_clang`.

This is a source audit and design checkpoint, not an implemented quicksave feature.
