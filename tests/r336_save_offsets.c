/* The R324 disk encoder writes these exact field sizes, not struct padding.
 * The returned offset excludes the variable compiler tag and 32-byte ROM ID.
 * Kept in sync with native_quicksave_r320.c for diagnostic read-only parsing. */
#include "native_game_r158.h"
#include <stdio.h>
#define CPU_FIELDS(X) X(d) X(a) X(usp) X(x) X(n) X(z) X(v) X(cf) X(rom_len) X(fault) X(fault_pc) X(fault_info) X(last_pc) X(steps) X(step_limit) X(cycles) X(irq_at) X(imask) X(irq_level) X(in_irq) X(raster_at)
#define Z80_FIELDS(X) X(a) X(f) X(b) X(c) X(d) X(e) X(h) X(l) X(a_) X(f_) X(b_) X(c_) X(d_) X(e_) X(h_) X(l_) X(ix) X(iy) X(sp) X(pc) X(i) X(r) X(iff1) X(iff2) X(im) X(ei_delay) X(halted) X(t) X(until) X(int_until) X(bank) X(bank_shift) X(program) X(fault) X(fault_pc) X(fault_info)
#define GAME_FIELDS(X) \
 X(frame_interval_cycles) X(modern_prev_jump) X(modern_prev_quick_turn) \
 X(modern_quick_turn_pending) X(modern_prev_previous) X(modern_previous_pending) \
 X(modern_prev_kick) X(modern_kick_pending) X(modern_kick_phase) X(pad_th) X(pad_buttons) \
 X(vdp_dma_fill) X(z80_busreq) X(vblanks) X(io_unsupported) X(last_unsupported) \
 X(frame_start_cycles) X(vblank_handoff_pending) X(dma_vblank_deferred) X(ticks) \
 X(head_ram) X(head_vblank) X(head_pose) X(head_valid) X(last_head_cycles) X(head_seen_vblank) X(irq_pc) \
 X(z80_reset) X(audio_frame_mclk) X(z80_faults) X(z80_unknown_program) X(z80_fault_pc) X(z80_fault_info) \
 X(r213_bus_wait_cycles) X(r213_bus_wait_calls) X(r219_pass_cycles) X(r219_pass_wait) X(r219_pass_steps) \
 X(r219_head_wait) X(r219_head_steps) X(r240_armed) X(r240_game_level) X(r240_game_sp) X(r240_game_return) \
 X(r240_next_head) X(r240_paced) X(r240_missed) X(r240_idle_vblanks) X(r300_analog_turn_last) \
 X(render_snapshot) X(render_slot) X(render_serial) X(cadence_armed) X(cadence_level) X(texture_failed) X(ai_due) X(ai_dispatch) \
 X(texture_next) X(ai_next) X(texture_ticks) X(ai_ticks) X(ai_late) X(cadence_generation) \
 X(map_tiles) X(map_slot) X(map_ticks) X(map_valid) X(map_level) X(map_marker) X(marker_count) X(map_marker_mode) \
 X(r311_inventory_display) X(r312_inventory_kind) X(r312_inventory_amount) X(stability) X(modern_motion)
#define AUDIO_FIELDS(X) X(ym) X(psg) X(ym_ctl_addr) X(ym_busy_until) X(rendered_mclk) X(ym_sample_index) X(psg_next) \
 X(rs_pos) X(prev_l) X(prev_r) X(cur_l) X(cur_r) X(lp_l) X(lp_r) X(dc_l) X(dc_r) X(dcx_l) X(dcx_r)
int main(void){
#define C(f) +sizeof(((ZTCpu*)0)->f)
    size_t cpu=0 CPU_FIELDS(C);
#undef C
#define C(f) +sizeof(((ZTZ80*)0)->f)
    size_t z80=0 Z80_FIELDS(C);
#undef C
    size_t ram=cpu+z80+offsetof(ZTNativeMenuVDP,dma_68k_reader)+sizeof(ZTNativeMenuVDP)-offsetof(ZTNativeMenuVDP,dma_fill_active);
    size_t game=ram+65536+8192;
    printf("ram=%zu\n",ram);
#define C(f) printf("%s=%zu\n",#f,game); game+=sizeof(((ZTR158Game*)0)->f);
    GAME_FIELDS(C)
#undef C
#define C(f) game+=sizeof(((ZTAudio*)0)->f);
    AUDIO_FIELDS(C)
#undef C
    printf("options=%zu\n",game); return 0;
}
