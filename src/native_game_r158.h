#ifndef ZT_NATIVE_GAME_R158_H
#define ZT_NATIVE_GAME_R158_H
/* R158 native gameplay: runs the register-level C reconstruction of the
 * original Zero Tolerance "play" routine ($102C level start + $1442 main loop
 * + $0AA2 VBlank handler) on native data, with a host-side model of the
 * Genesis hardware boundary (VDP ports incl. DMA, 3-button pads, Z80 bus).
 *
 * Pacing: no host timer drives game logic.  The reconstruction accumulates
 * an estimate of original 68000 CPU time; whenever that virtual time crosses
 * an NTSC frame (128,005 CPU cycles) the original VBlank handler is invoked
 * at an instruction boundary, and the game then yields so the host can show
 * that VBlank's VDP state and supply the controller state.  The host calls
 * zt_r158_game_vblank() once per real 60 Hz VBlank, so the original loop
 * runs at the same number of VBlanks per tick as on hardware (to the
 * accuracy of the cycle estimate). */
#include "native_m68k_rt_r158.h"
#include "native_direct_controls_r160.h"
#include "native_frame_stability_r161.h"
#include "native_menu_vdp.h"
#include "native_z80_r164.h"
#include "native_audio_r164.h"
#include "native_cheats_r165.h"
#include "native_inventory_fault_r322.h"
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>

#define ZT_R158_NTSC_FRAME_CYCLES 128005
#define ZT_R164_FRAME_MCLK 896040   /* 262 lines x 3420 master clocks */

typedef enum {
    ZT_R158_RUNNING = 0,   /* game thread executing original code */
    ZT_R158_AT_VBLANK = 1, /* parked after the VBlank handler: host may read */
    ZT_R158_RETURNED = 2,  /* original $102C returned (game over / quit) */
    ZT_R158_FAULTED = 3    /* reconstruction hit an unsupported situation */
} ZTR158GameState;

/* R208: completed renderer input and output, paired by the actual displayed raster. */
typedef struct {
    uint8_t ram[65536], raster[10240];
    uint64_t serial, vblank, visible_vblank, texture_tick, cadence_generation;
    uint32_t d[8], a[8], sr;
    uint16_t pose[4];
    unsigned valid, visible, regs_valid;
} ZTR208RenderSnapshot;
typedef struct ZTR158Game {
    ZTCpu cpu;
    uint8_t ram[65536];
    ZTNativeMenuVDP vdp;
    uint8_t z80_ram[0x2000];
    ZTR165Cheats cheats;
    int disable_player_knockback;
    int skip_intro_parts;
    ZTR161FrameStability stability; /* opt-in effective CPU throughput */
    uint32_t frame_interval_cycles; /* HV/status denominator for active VBlank */
    ZTR160Motion modern_motion; /* host motion sampled at a parked VBlank */
    uint8_t modern_prev_jump;  /* edge tracked at original $DAB8 cadence */
    uint8_t modern_prev_quick_turn; /* edge tracked at each host VBlank */
    uint8_t modern_quick_turn_pending; /* consumed at original player-motion update */
    uint8_t modern_prev_previous, modern_previous_pending;
    uint8_t modern_prev_kick, modern_kick_pending, modern_kick_phase;
    uint8_t pad_th[2];      /* TH output level last written, ports 1/2 */
    uint8_t pad_buttons[2]; /* host buttons: bit0 U,1 D,2 L,3 R,4 B,5 C,6 A,7 Start */
    uint8_t vdp_dma_fill;   /* reserved legacy field; R169 uses vdp.dma_fill_pending */
    unsigned z80_busreq;
    uint64_t vblanks;
    uint64_t io_unsupported;
    uint32_t last_unsupported;
    /* thread hand-off */
    pthread_t thread;
    pthread_mutex_t lock;
    pthread_cond_t cond;
    int thread_started;
    volatile int state;
    volatile int quit;
    int64_t frame_start_cycles;
    unsigned vblank_handoff_pending; /* R197: normal handler has not presented its frame */
    unsigned dma_vblank_deferred; /* R198: hardware frame elapsed, IRQ not yet polled (DMA or SR mask) */
    uint64_t ticks;                         /* completed original main-loop passes */
    /* Consistent state at the last $1442 loop head (previous pass fully
     * finished, including its view raster), for presentation only. */
    uint8_t head_ram[65536];
    uint64_t head_vblank[2];                /* VBlank count at the last two heads */
    uint16_t head_pose[2][4];               /* x, y, angle, vertical at those heads */
    int head_valid;
    int boot_mode;                          /* R164: run from reset vector */
    int64_t last_head_cycles;
    uint64_t head_seen_vblank;              /* VBlank of the last $1442 head */
    uint32_t irq_pc;                        /* where the last VBlank interrupted */
    void (*tick_hook)(struct ZTR158Game *g); /* observer at each $1442 loop head */
    /* R164 audio: original Z80 driver reconstruction + native sound chips */
    ZTZ80 z80;
    ZTAudio audio;
    int audio_ready;
    unsigned z80_reset;                     /* 1 while the 68000 holds Z80 reset */
    int64_t audio_frame_mclk;               /* master clock at the last VBlank */
    uint64_t z80_faults, z80_unknown_program;
    uint16_t z80_fault_pc; uint32_t z80_fault_info;
    /* optional write trace (tests): Z80-side YM/PSG writes */
    FILE *z80_trace;
    void *hook_user;
    /* Host-only enhancement state, appended to preserve the CPU ABI. */
    ZTR208RenderSnapshot render_snapshot[3];
    unsigned render_slot, render_pending, capture_render, smooth_enabled;
    uint64_t render_serial;
    unsigned cadence_armed, cadence_level, texture_failed, ai_due, ai_dispatch;
    /* ai_next is in third-VBlanks (9 Hz = 20 third-VBlanks). */
    uint64_t texture_next, ai_next, texture_ticks, ai_ticks, ai_late, cadence_generation;
    unsigned texture_busy;
    /* R209: independent HUD map tile renderer, never live VDP writes. */
    uint16_t map_tiles[100];
    uint64_t map_slot, map_ticks;
    unsigned map_valid, map_level;
    uint16_t map_marker[4][3];
    unsigned marker_count, map_marker_mode;
    uint64_t r213_bus_wait_cycles,r213_bus_wait_calls;
    /* R218 opt-in game-thread CPU timing; cumulative while parked. */
    unsigned r218_profile;
    uint64_t r218_cpu_start, r218_cpu_ns, r218_handoffs;
    uint64_t r218_raster_ns, r218_raster_calls, r218_audio_ns, r218_audio_calls;
    uint64_t r218_wait_ns, r218_wait_calls;
    uint64_t r219_pass_cycles,r219_pass_wait,r219_pass_steps;
    uint64_t r219_head_wait,r219_head_steps;
    /* R229 optional live render observer; original CPU ABI untouched. */
    void *r229_trace;
    unsigned r229_window3d,r229_live_active;
    int64_t r229_raster_deadline;
    unsigned r231_skip_boot, r231_skipped_calls; /* latched once at reset */
    /* R240: reserve CPU throughput for a paced gameplay loop only. */
    unsigned r240_real_thread, r240_armed, r240_game_level;
    uint32_t r240_game_sp, r240_game_return;
    uint64_t r240_next_head, r240_paced, r240_missed, r240_idle_vblanks;
    /* R245: one-shot host command, consumed on the original loop head. */
    unsigned r245_kill_pending, r245_kill_level, r245_kill_character;
    uint32_t r245_kill_grid;
    unsigned r245_kill_active, r245_kill_dormant, r245_kill_status;
    uint8_t r300_analog_turn_last; /* last player-controlled motion tick */
    unsigned r311_inventory_requested, r311_inventory_display; /* launch-latched; 0=inactive, 1..5=selected */
    uint16_t r312_inventory_kind[5],r312_inventory_amount[5]; /* committed HUD snapshot */
    unsigned r315_responsive_movement; /* parked host setting */
    unsigned r315_real_campaign; /* original $E14 return at loop head, not demo $E68 */
    unsigned r319_mute_player_pain, r319_pain_scope; /* host preference, scoped sound dispatch */
    ZTInventoryFaultR322 r322_inventory_fault;
    unsigned r324_quick_request; /* host requests only at parked VBlank */
    int r324_quick_result; /* game thread completion, read while parked */
    void *r325_resume; /* validated snapshot, owned until new thread entry */
    unsigned r325_skip_head;
    /* R361: host-only stack bounds and low-water mark; not serialized. */
    uintptr_t r361_stack_low, r361_stack_high;
    size_t r361_stack_min_free;
    /* R362: host-only recent indirect transfers, written only by game worker. */
    uint64_t r362_dispatch_count;
    uint32_t r362_dispatch_site[16], r362_dispatch_target[16];
    unsigned r367_request,r367_kind,r367_result,r367_owned,r367_active;
} ZTR158Game;
int zt_r319_preferences_set(ZTR158Game *g,int pain_on);
void zt_r319_sound_site(ZTCpu *c,void (*original)(ZTCpu *),unsigned site);
int zt_r319_pain_muted(ZTCpu *c);

int zt_r208_game_options(ZTR158Game *g,int smooth,int window3d);
void zt_r208_render_begin(ZTCpu *c);
void zt_r208_render_end(ZTCpu *c);
const ZTR208RenderSnapshot *zt_r208_displayed_snapshot(const ZTR158Game *g);
int zt_r208_view_matches(const ZTR158Game *g);
uint64_t zt_r208_view_key(const ZTR158Game *g);
int zt_r208_skip_actor(ZTCpu *c);
void zt_r208_actor_call(ZTCpu *c,void (*original)(ZTCpu *),uint32_t ret);
void zt_r208_texture_call(ZTCpu *c,void (*original)(ZTCpu *),uint32_t ret);
/* Exact original RAM table transformation, transactional on malformed input. */
int zt_r208_texture_step(uint8_t ram[65536]);
void zt_r208_cadence_service(ZTR158Game *g);
int zt_r209_map_tiles(const uint8_t ram[65536],const uint8_t *rom,size_t rom_len,uint16_t tiles[100]);
void zt_r209_map_service(ZTR158Game *g);
int zt_r210_map_marker(const uint8_t *ram,const uint8_t *rom,size_t len,unsigned phase,uint16_t out[4][3]);
int zt_r210_map_marker_apply(const ZTR158Game *g,ZTNativeMenuVDP *v);
/* 30 Hz on the nominal 60 Hz virtual VBlank clock, independent of host refresh. */
static inline uint64_t zt_r345_map_slot(uint64_t vblank){return vblank/2u;}
static inline int zt_r209_map_layout(const ZTNativeMenuVDP *v){
    if(!v||((v->reg[2]&0x38u)!=0x30u&&(v->reg[4]&7u)!=6u)||(v->reg[16]&3u)!=1u||!(v->reg[12]&1u)||!(v->reg[1]&0x40u))return 0;
    for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++){
        unsigned a=0xc89au+y*128u+x*2u,word=256u*v->vram[a]+v->vram[a+1u];
        if(word<0xe347u||word>0xe446u)return 0;
    }
    return 1;
}
static inline int zt_r209_map_apply(const ZTR158Game *g,ZTNativeMenuVDP *v){
    if(!g||!v||!g->smooth_enabled||!g->map_valid||g->map_level!=g->ram[0x28fcu]||!zt_r209_map_layout(v))return 0;
    for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++){
        unsigned a=0xc89au+y*128u+x*2u,word=g->map_tiles[y*10u+x];
        v->vram[a]=(uint8_t)(word>>8);v->vram[a+1u]=(uint8_t)word;
    }
    return 1;
}
void zt_r209_observe_display(ZTR158Game *g);


/* Prepare from the state at the original $0E10 "BSR $102C" (after the
 * original $0C6362 character selection): RAM, VDP and the stack pointer
 * the original had at that instruction. Does not start execution. */
int zt_r158_game_init(ZTR158Game *g, const uint8_t *rom, uint32_t rom_len,
                      const uint8_t ram[65536], const ZTNativeMenuVDP *vdp,
                      uint32_t sp);
/* R164: prepare to run the complete original program from its reset
 * vector ($000200) with power-on RAM/VDP state. */
int zt_r164_game_init_boot(ZTR158Game *g, const uint8_t *rom, uint32_t rom_len);
void zt_r164_loop_head(ZTCpu *c);
/* R165 host gameplay enhancements: called at original 68000 labels. */
void zt_r165_skip_damage_when_invincible(ZTCpu *c);
void zt_r165_restore_health_after_hit(ZTCpu *c);
void zt_r165_clear_hit_knockback(ZTCpu *c);
int zt_r165_game_set_options(ZTR158Game *g, int health, int ammo, int invincible,
                             int no_knockback, int intro_skip);
int zt_r245_set_noclip(ZTR158Game *g,int enabled);
int zt_r245_request_kill(ZTR158Game *g);
void zt_r245_service_kill(ZTR158Game *g);
int zt_r245_noclip_move(ZTCpu *c);
/* R231: boot-only call-site bypass; original title and New Game untouched. */
void zt_r231_boot_intro_call(ZTCpu *c,void (*original)(ZTCpu *),uint32_t ret);
int zt_r165_game_intro_stage(const ZTR158Game *g); /* diagnostics only */
int zt_r164_in_gameplay(const ZTR158Game *g);
/* Start the original play routine on its thread; returns at the first
 * VBlank hand-off (state AT_VBLANK) or RETURNED/FAULTED. */
int zt_r158_game_start(ZTR158Game *g);
/* Host VBlank: supply pad state, let the game run until its next VBlank. */
int zt_r158_game_vblank(ZTR158Game *g, uint8_t pad1, uint8_t pad2);
/* Only accepted while the engine is parked. No asynchronous RAM writes. */
int zt_r158_game_modern_set(ZTR158Game *g,const ZTR160Motion *motion);
/* Call only at a parked VBlank. No change in disabled mode. */
int zt_r161_game_stabilize_set(ZTR158Game *g,int enabled);
void zt_r158_game_stop(ZTR158Game *g);
/* Write reproduction diagnostics for original actor/damage callback faults.
 * Includes no ROM contents and does not mute or recover from the fault. */
int zt_r321_game_fault_details(const ZTR158Game *g,FILE *f);
int zt_r160_game_write_fault_report(const ZTR158Game *g,const char *path);

/* R177: install CPU-time raster servicing for the reconstructed runtime.
 * Original level-4 CPU handler is still unverified; no IRQ4 dispatch. */
void zt_r177_game_raster_bind(ZTR158Game *g);
/* Hardware boundary used by both the threaded game and the tests. */
uint32_t zt_r158_io_read(ZTCpu *c, uint32_t addr, unsigned size);
void zt_r158_io_write(ZTCpu *c, uint32_t addr, uint32_t value, unsigned size);
/* R164: current position on the master clock (for audio/Z80 timing). */
int64_t zt_r164_now_mclk(const ZTR158Game *g);
#endif
