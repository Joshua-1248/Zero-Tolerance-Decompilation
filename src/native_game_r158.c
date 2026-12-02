#define _GNU_SOURCE
#define _POSIX_C_SOURCE 200809L
#include "native_crash_worker_r355.h"
#include "native_game_r158.h"
#include "native_items_r367.h"
#include "native_present_r158.h"
#include "native_vdp_beam_r172.h"
#include "native_game_r158_gen.h"
#include "native_texture_clock_r209.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

/* R361: Linux downward-growing native gameplay stack. Query the actual
 * pthread mapping rather than the process's default stack limit. This
 * timing-boundary sentinel is not proof that every call path is bounded. */
#define R361_STACK_RESERVE (128u * 1024u)
#define R361_STACK_FAULT 0x36100001u
static void r361_stack_init(ZTR158Game *g) {
#if defined(__linux__) && (defined(__x86_64__) || defined(__i386__) || defined(__aarch64__))
    pthread_attr_t a;
    void *base=NULL;
    size_t size=0;
    if(pthread_getattr_np(pthread_self(),&a)!=0)return;
    int rc=pthread_attr_getstack(&a,&base,&size);
    pthread_attr_destroy(&a);
    if(rc || !base || !size || size>UINTPTR_MAX-(uintptr_t)base)return;
    g->r361_stack_low=(uintptr_t)base;
    g->r361_stack_high=(uintptr_t)base+size;
    g->r361_stack_min_free=size;
#else
    (void)g;
#endif
}
static inline int r361_stack_check(ZTR158Game *g,ZTCpu *c) {
    volatile unsigned char marker=0;
    uintptr_t sp=(uintptr_t)&marker;
    if(c->fault)return 0;
    if(c!=&g->cpu || !g->r361_stack_high || sp<g->r361_stack_low || sp>=g->r361_stack_high)return 1;
    size_t free_bytes=(size_t)(sp-g->r361_stack_low);
    if(free_bytes<g->r361_stack_min_free)g->r361_stack_min_free=free_bytes;
    size_t reserve=(size_t)(g->r361_stack_high-g->r361_stack_low)/4u;
    if(reserve>R361_STACK_RESERVE)reserve=R361_STACK_RESERVE;
    if(free_bytes<=reserve){
        zt_cpu_fault(c,c->last_pc,R361_STACK_FAULT);
        return 0;
    }
    return 1;
}

/* Host-only guard on actual register-indirect transfers. The explicit site
 * is passed by the generated code (last_pc may have changed in an IRQ).
 * Scratch CPUs and non-worker calls do not borrow another thread's bounds. */
static _Thread_local ZTR158Game *r362_worker;
int zt_r362_dispatch_guard(ZTCpu *c,uint32_t target,uint32_t site){
    ZTR158Game *g=r362_worker;
    if(c->fault)return 0;
    if(!g || c!=&g->cpu)return 1;
    unsigned slot=(unsigned)(g->r362_dispatch_count++ & 15u);
    g->r362_dispatch_site[slot]=site;
    g->r362_dispatch_target[slot]=target & 0xFFFFFFu;
#ifdef ZT_R362_TRACE
    extern void zt_r362_observe(uint32_t,uint32_t);
    zt_r362_observe(site,target & 0xFFFFFFu);
#endif
    if(!r361_stack_check(g,c)){
        if(c->fault_info==R361_STACK_FAULT)c->fault_pc=site;
        return 0;
    }
    return 1;
}

/* Thread CPU time excludes scheduler descheduling and condition waits. */
static uint64_t r218_cpu_now(const ZTR158Game *g) {
    struct timespec t;
    if(!g->r218_profile || clock_gettime(CLOCK_THREAD_CPUTIME_ID,&t)!=0)return 0;
    return (uint64_t)t.tv_sec*UINT64_C(1000000000)+(uint64_t)t.tv_nsec;
}
static uint64_t r218_elapsed(const ZTR158Game *g,uint64_t start){
    if(!start)return 0;
    uint64_t end=r218_cpu_now(g);return end>=start?end-start:0;
}
static void r218_scan(ZTR158Game *g,unsigned line){
    if(line<=g->vdp.sprite_next_line)return;
    uint64_t start=r218_cpu_now(g);
    zt_native_menu_vdp_scan_sprites(&g->vdp,line);
    if(start){g->r218_raster_ns+=r218_elapsed(g,start);g->r218_raster_calls++;}
}


/* ---------------------------------------------------------------- VDP DMA */
/* The original game uses the shared Mode-5 DMA command decoder. R194
 * schedules 68000 ROM/RAM-source reads, destination writes and CPU bus
 * ownership in master-clock VDP access slots. The original game routines
 * and host presentation timing are not modified. */
static uint16_t zt_r169_dma_read(void *context, uint32_t address) {
    ZTR158Game *g = (ZTR158Game *)context;
    address &= 0xFFFFFFu;
    /* R196: DMA sees the internal bus, not the normal CPU address map.
     * The granted, running Z80 region returns all ones; otherwise it
     * exposes work RAM. The I/O chip drives both byte lanes. Ordinary
     * CPU and sound-driver accesses retain their existing behavior.
     * Reference: Genesis Plus GX, core/vdp_ctrl.c, DMA I/O region.
     * Unmodeled I/O registers retain the host's existing read fallback. */
    if (address >= 0xA00000u && address < 0xA10000u &&
        g->z80_busreq && !g->z80_reset)
        return 0xFFFFu;
    if (address >= 0xA10000u && address < 0xA10020u) {
        unsigned byte = zt_r158_io_read(&g->cpu, address, 1u) & 0xFFu;
        return (uint16_t)(byte * 0x101u);
    }
    if (address >= 0x800000u) {
        unsigned o = address & 0xFFFFu;
        return (uint16_t)(((uint16_t)g->ram[o] << 8u) |
                          g->ram[(o+1u) & 0xFFFFu]);
    }
    return (uint16_t)zt_mem_rd16(&g->cpu, address);
}
/* FIFO uses an absolute master-clock time, including when the game's
 * optional sound runtime is not initialized. See R190 helper below. */
static uint64_t zt_r190_fifo_now_mclk(const ZTR158Game *g);
static void vblank_irq(ZTCpu *c);
static void audio_vblank(ZTR158Game *g);
static uint64_t zt_r199_boundary_mclk(const ZTR158Game *g) {
    return (g->audio_ready ? (uint64_t)g->audio_frame_mclk :
            g->vblanks * ZT_R164_FRAME_MCLK) + ZT_R164_FRAME_MCLK;
}
static void handoff_and_wait(ZTR158Game *g);

static uint32_t zt_r197_budget(const ZTR158Game *g) {
    return g->frame_interval_cycles ? g->frame_interval_cycles : ZT_R158_NTSC_FRAME_CYCLES;
}

/* Do not overclock title/briefing/level setup. The real $102C invocation
 * has its original return address at the $1442 loop head. Once its stack
 * frame unwinds (or is overwritten), disarm even before another head. */
static uint32_t r240_next_budget(ZTR158Game *g) {
    if(!g->r240_real_thread)return zt_r161_frame_budget(&g->stability);
    if(g->r240_armed){
        uint32_t sp=g->r240_game_sp;
        if(g->cpu.a[7]>sp || g->ram[0x28fcu]!=g->r240_game_level ||
           zt_mem_rd32(&g->cpu,sp)!=g->r240_game_return)
            g->r240_armed=0;
    }
    return g->stability.enabled && g->r240_armed ? ZT_R161_MAX_CYCLES : ZT_R161_BASE_CYCLES;
}

/* A hardware VBlank can occur while the CPU bus is owned by DMA or
 * level 6 is masked (including inside an original ISR). Clock
 * VDP and Z80 at the current boundary, but leave exception delivery to
 * the next eligible original STEP. Multiple events latch one VINT, not
 * a queue of historical level-6 exceptions. Host presentation gets one
 * handoff for each elapsed frame even though no 68000 code ran. */
static void zt_r198_deferred_vblank(ZTR158Game *g) {
    ZTCpu *c = &g->cpu;
    if(!r361_stack_check(g,c))return;
    /* A normal ISR can itself start a DMA longer than a frame. Present
     * its still-outstanding frame before advancing the hardware frame
     * counter; do not present it again when the ISR finally returns. */
    if (g->vblank_handoff_pending) {
        g->vblank_handoff_pending = 0u;
        if (g->thread_started && !c->fault) handoff_and_wait(g);
        if (c->fault) return;
    }
    zt_native_menu_vdp_fifo_advance(&g->vdp, zt_r199_boundary_mclk(g));
    zt_native_menu_vdp_vblank(&g->vdp);
    audio_vblank(g);
    /* Preserve the scheduled phase; carry instruction overshoot into the
     * following frame rather than lengthening the current video period. */
    g->frame_start_cycles += zt_r197_budget(g);
    g->frame_interval_cycles = r240_next_budget(g);
    c->raster_at = c->cycles;
    g->vblanks++;
    if (!g->dma_vblank_deferred) c->irq_at = g->frame_start_cycles;
    g->dma_vblank_deferred = 1u;
    if (g->thread_started && !c->fault) handoff_and_wait(g);
}

/* R183: the shared VDP now consumes blanked scanlines itself, so the
 * playable CPU path uses the exact same state transition as all other
 * host VDP callers. */
/* R175: host-clocked scanline H-INT counter.  The reconstructed CPU only
 * implements the original level-6 VBlank handler; no speculative level-4
 * vector is injected.  This updates pending/counter at the existing CPU I/O
 * boundary so register 10 changes affect subsequent counter reloads. */
static void zt_r175_game_hint_sync(ZTR158Game *g) {
    /* Drain memory writes before scanline sprite/SAT evaluation and before
     * subsequent CPU register or DMA accesses can observe the VDP. */
    zt_native_menu_vdp_fifo_advance(&g->vdp, zt_r190_fifo_now_mclk(g));
    ZTR172Beam beam = zt_r172_beam(g->cpu.cycles - g->frame_start_cycles,
                                    g->frame_interval_cycles,
                                    g->vdp.reg[1], g->vdp.reg[12]);
    unsigned visible = (g->vdp.reg[1] & 8u) ? 240u : 224u;
    if (beam.raster < visible) {
        zt_native_menu_vdp_hint_scan(&g->vdp, (unsigned)beam.raster + 1u);
        /* R178: complete earlier sprite lines before VDP register/VRAM
         * writes can change their data. Never derive sprite flags from
         * a later host presentation of the current VRAM snapshot. */
        r218_scan(g, (unsigned)beam.raster);
    }
}
/* R177: schedule the next synthetic scanline boundary from the CPU's own
 * estimated 68000 time, not from X11 presentation or occasional VDP I/O.
 * One cheap deadline check per STEP; H/V calculation only once per line.
 * The H-INT pending/enable flags are hardware state only: no unverified
 * level-4 exception or fabricated handler is dispatched. */
static void zt_r177_cpu_raster_event(ZTCpu *c) {
    ZTR158Game *g = (ZTR158Game *)c->user;
    if(!r361_stack_check(g,c))return;
    /* Physical frames also elapse when ordinary instructions mask level 6.
     * The original handler remains deferred; do not apply this to standalone
     * raster fixtures which have no original game IRQ callback. */
    while (!c->fault && c->irq == vblank_irq &&
           c->cycles >= g->frame_start_cycles + zt_r197_budget(g)) {
        if (g->dma_vblank_deferred || c->in_irq || c->imask >= 6u ||
            (c->irq_at <= c->cycles &&
             c->cycles - g->frame_start_cycles >= 2 * (int64_t)zt_r197_budget(g))) {
            zt_r198_deferred_vblank(g);
        } else {
            /* Normal IRQ path must finish the old frame before the raster
             * hook evaluates the new frame's beam and memory events. */
            if (c->irq_at <= c->cycles) return;
            break;
        }
    }
    if (c->fault) return;
    zt_native_menu_vdp_fifo_advance(&g->vdp, zt_r190_fifo_now_mclk(g));
    const uint32_t frame = g->frame_interval_cycles ?
        g->frame_interval_cycles : ZT_R158_NTSC_FRAME_CYCLES;
    const ZTR172Beam beam = zt_r172_beam(c->cycles - g->frame_start_cycles,
                                          frame, g->vdp.reg[1], g->vdp.reg[12]);
    const uint64_t remaining = ZT_R172_LINE_MCLK - beam.h_mclk;
    uint64_t delta = (remaining * frame + ZT_R172_FRAME_MCLK - 1u) /
                      ZT_R172_FRAME_MCLK;
    if (beam.raster < ((g->vdp.reg[1] & 8u) ? 240u : 224u)) {
        zt_native_menu_vdp_hint_scan(&g->vdp, (unsigned)beam.raster + 1u);
        /* R178: account for sprite collision/overflow as scanlines
         * elapse in original 68000 time, even without VDP I/O. The
         * currently active line is not retroactively completed here. */
        r218_scan(g, (unsigned)beam.raster);
    }
    if (!delta) delta = 1u;
    /* Strictly future deadline; the synthetic beam may round a boundary
     * onto the following instruction due to estimated CPU cycle lengths. */
    c->raster_at = c->cycles + (int64_t)delta;
    /* Never let rounding of the scanline deadline skip a frame boundary. */
    if (c->irq == vblank_irq) {
        int64_t boundary = g->frame_start_cycles + frame;
        if (boundary > c->cycles && boundary < c->raster_at)
            c->raster_at = boundary;
    }
}

/* R229: observe the actual renderer without changing the original
 * instruction stream. Preserve the real raster deadline separately while
 * the observer requests an instruction-boundary callback. */
#define R229_OBSERVE INT64_MIN
static void r229_live_raster_event(ZTCpu *c){
    ZTR158Game *g=c->user;
    if(c->raster_at!=R229_OBSERVE)g->r229_raster_deadline=c->raster_at;
    if(c->cycles>=g->r229_raster_deadline){
        c->raster_at=g->r229_raster_deadline;
        zt_r177_cpu_raster_event(c);
        g->r229_raster_deadline=c->raster_at;
    }
    if(!c->fault)zt_r229_trace_step(g,c);
    c->raster_at=R229_OBSERVE;
}
void zt_r177_game_raster_bind(ZTR158Game *g) {
    if (!g) return;
    g->cpu.user = g;
    g->cpu.raster_hook = zt_r177_cpu_raster_event;
    /* First event is calculated by the first CPU STEP, then every line. */
    g->cpu.raster_at = g->cpu.cycles;
}

/* R201: the same bus-wait clock serves external DMA and FIFO backpressure.
 * No original CPU instructions execute while a DATA access is suspended. */
static void zt_r201_wait_mclk(ZTR158Game *g, uint64_t release) {
    uint64_t now;
    g->r213_bus_wait_calls++;
    uint64_t profile_start=r218_cpu_now(g);
    /* Advance to successive raster/frame deadlines, never execute
     * the original CPU handler in the middle of the bus stall.
     * Convert the absolute release clock using the current frame
     * budget on each iteration (R161 can change at a boundary). */
    ZTCpu *c = &g->cpu;
    /* A bus stall is NOT an executed instruction. Restore the real deadline
     * for the entire wait so the observer cannot create one-cycle steps. */
    int observing=c->raster_hook==r229_live_raster_event;
    if(observing){if(c->raster_at!=R229_OBSERVE)g->r229_raster_deadline=c->raster_at;
        c->raster_at=g->r229_raster_deadline;c->raster_hook=zt_r177_cpu_raster_event;}
    while (!c->fault && (now = zt_r190_fifo_now_mclk(g)) < release) {
        uint32_t budget = zt_r197_budget(g);
        uint64_t base = g->audio_ready ? (uint64_t)g->audio_frame_mclk :
            g->vblanks * ZT_R164_FRAME_MCLK;
        int64_t finish = g->frame_start_cycles + (int64_t)
            (((release - base) * budget + ZT_R164_FRAME_MCLK - 1u) /
             ZT_R164_FRAME_MCLK);
        int real_game = c->irq == vblank_irq;
        int64_t boundary = g->frame_start_cycles + budget;
        if (real_game && c->cycles >= boundary) {
            /* Carry an overdue frame forward at its scheduled boundary. */
            zt_r198_deferred_vblank(g);
            continue;
        }
        if (c->raster_hook && c->cycles >= c->raster_at)
            c->raster_hook(c);
        int64_t next = finish;
        if (real_game && boundary < next) next = boundary;
        if (c->raster_hook && c->raster_at < next) next = c->raster_at;
        if (next <= c->cycles) next = c->cycles + 1;
        g->r213_bus_wait_cycles+=(uint64_t)(next-c->cycles);
        c->cycles = next;
        zt_native_menu_vdp_fifo_advance(&g->vdp, zt_r190_fifo_now_mclk(g));
        if (real_game && c->cycles >= boundary)
            zt_r198_deferred_vblank(g);
        if (!c->fault && c->raster_hook && c->cycles >= c->raster_at)
            c->raster_hook(c);
    }
    if (!c->fault) zt_r175_game_hint_sync(g);
    if(observing){g->r229_raster_deadline=c->raster_at;c->raster_hook=r229_live_raster_event;c->raster_at=R229_OBSERVE;}
    if(profile_start){g->r218_wait_ns+=r218_elapsed(g,profile_start);g->r218_wait_calls++;}
}

static void vdp_control(ZTR158Game *g, uint16_t word) {
    zt_r175_game_hint_sync(g);
    unsigned vint_enabled = g->vdp.reg[1] & 0x20u;
    zt_native_menu_vdp_control(&g->vdp, word);
    /* A disabled VINT still latches D7. A rising enable edge must make
     * that already elapsed event eligible at the next CPU instruction,
     * without advancing the hardware frame a second time. */
    if (g->cpu.irq == vblank_irq && !vint_enabled &&
        (g->vdp.reg[1] & 0x20u) && g->vdp.vint_occurred &&
        !g->dma_vblank_deferred) {
        g->dma_vblank_deferred = 1u;
        g->cpu.irq_at = g->cpu.cycles;
    }
    if (g->vdp.dma_68k_pending && !g->vdp.fifo_timed) {
        /* Preserve untimed original-68000 fixtures and ROM-independent
         * inspection clients. Production game instances enable the FIFO. */
        (void)zt_native_menu_vdp_dma_68k(&g->vdp, zt_r169_dma_read, g);
    } else if (g->vdp.dma_68k_pending) {
        uint64_t now = zt_r190_fifo_now_mclk(g);
        uint64_t release = zt_native_menu_vdp_dma_68k_start(
            &g->vdp, zt_r169_dma_read, g, now);
        if (release > now) zt_r201_wait_mclk(g, release);
    }
    if (g->vdp.dma_copy_pending)
        zt_native_menu_vdp_dma_copy_start(&g->vdp, zt_r190_fifo_now_mclk(g));
}
static void vdp_data(ZTR158Game *g, uint16_t word) {
    zt_r175_game_hint_sync(g);
    /* Do not let the standalone FIFO helper drain future memory before
     * the game's intervening raster and host-frame events have elapsed. */
    uint64_t mclk = zt_r190_fifo_now_mclk(g);
    if (g->vdp.fifo_timed && g->vdp.fifo_count == 4u) {
        uint64_t release = g->vdp.fifo_ready[g->vdp.fifo_head];
        if (release > mclk) {
            g->vdp.fifo_stall_mclk += release - mclk;
            ++g->vdp.fifo_stalls;
            zt_r201_wait_mclk(g, release);
            if (g->cpu.fault) return;
            mclk = zt_r190_fifo_now_mclk(g);
        }
    }
    (void)zt_native_menu_vdp_fifo_write(&g->vdp, word, mclk);
}

/* ------------------------------------------------------------- R164 audio */
/* The original Z80 sound driver runs as register-level C (native_z80_r164_gen.c)
 * on the Z80 clock (68000 x 7/15) and is brought up to the 68000's current
 * time whenever the 68000 touches anything it shares with the Z80, and at
 * every VBlank (when the Z80 INT is also raised for one line, 228 T).  Time is
 * kept on the master clock: a frame is 896,040 master clocks and the 68000
 * position inside it is its share of the active frame budget, so R161's
 * opt-in stabilisation never changes audio pitch or tempo. */
int64_t zt_r164_now_mclk(const ZTR158Game *g) {
    int64_t in = g->cpu.cycles - g->frame_start_cycles;
    int64_t budget = g->frame_interval_cycles ? g->frame_interval_cycles : ZT_R158_NTSC_FRAME_CYCLES;
    if(in < 0) in = 0;
    /* Not clamped: hardware frame events run at instruction boundaries,
     * so a single instruction can overshoot a nominal deadline. */
    return g->audio_frame_mclk + in * ZT_R164_FRAME_MCLK / budget;
}
/* R189 used the audio master clock for the FIFO. That clock starts over
 * each VBlank in ROM-free tests without initialized audio. Preserve the
 * existing audio clock when active, and independently include elapsed
 * VBlanks when running the recovered 68000 without audio. */
static uint64_t zt_r190_fifo_now_mclk(const ZTR158Game *g) {
    int64_t now = zt_r164_now_mclk(g);
    if (!g->audio_ready) now += (int64_t)g->vblanks * ZT_R164_FRAME_MCLK;
    return now > 0 ? (uint64_t)now : 0u;
}
static void z80_cb_ym_write(void *u, int64_t t, unsigned port, uint8_t v) {
    ZTR158Game *g = u; int64_t m = t * 15;
    zt_audio_ym_timer_write(&g->audio, m, port, v);
    zt_audio_ym_event(&g->audio, m, port, v);
    if(g->z80_trace) fprintf(g->z80_trace, "Y %lld %u %02X\n", (long long)t, port & 3u, v);
}
static uint8_t z80_cb_ym_read(void *u, int64_t t, unsigned port) {
    ZTR158Game *g = u; (void)port;
    return zt_audio_ym_status(&g->audio, t * 15);
}
static void z80_cb_psg_write(void *u, int64_t t, uint8_t v) {
    ZTR158Game *g = u;
    zt_audio_psg_event(&g->audio, t * 15, v);
    if(g->z80_trace) fprintf(g->z80_trace, "P %lld %02X\n", (long long)t, v);
}
static uint8_t z80_cb_bus_read(void *u, uint32_t a) {
    ZTR158Game *g = u; a &= 0xFFFFFFu;
    if(a < g->cpu.rom_len) return g->cpu.rom[a];
    if(a >= 0xE00000u) return g->ram[a & 0xFFFFu];
    return 0xFFu;
}
static void z80_cb_bus_write(void *u, uint32_t a, uint8_t v) {
    ZTR158Game *g = u; a &= 0xFFFFFFu;
    if(a >= 0xE00000u) g->ram[a & 0xFFFFu] = v;
}
static void z80_power(ZTR158Game *g) {
    ZTZ80 *z = &g->z80;
    memset(z, 0, sizeof *z);
    z->ram = g->z80_ram;
    z->bus.user = g;
    z->bus.ym_write = z80_cb_ym_write; z->bus.ym_read = z80_cb_ym_read;
    z->bus.psg_write = z80_cb_psg_write;
    z->bus.bus_read = z80_cb_bus_read; z->bus.bus_write = z80_cb_bus_write;
    z->sp = 0xFFFFu; z->a = z->f = 0xFFu;
    g->z80_reset = 1;              /* power-on: Z80 held in reset */
}
static void audio_setup(ZTR158Game *g) {
    const char *wav = getenv("ZT_AUDIO_WAV");
    const char *trace = getenv("ZT_Z80_TRACE");
    zt_audio_init(&g->audio, 0, wav);
    g->audio_ready = 1;
    z80_power(g);
    if(trace && *trace) g->z80_trace = fopen(trace, "w");
}
static void z80_identify(ZTR158Game *g) {
    const uint8_t *rom = g->cpu.rom; uint32_t n = g->cpu.rom_len;
    if(zt_z80_is_driver(g->z80_ram, rom, n)) g->z80.program = ZT_Z80_PROG_DRIVER;
    else if(zt_z80_is_stub(g->z80_ram, rom, n)) g->z80.program = ZT_Z80_PROG_STUB;
    else {
        unsigned nz = 0;
        for(unsigned i = 0; i < 0x2000u; i++) nz |= g->z80_ram[i];
        g->z80.program = ZT_Z80_PROG_NONE;
        if(nz) g->z80_unknown_program++;   /* no reconstruction for this code */
    }
}
/* Run the Z80 reconstruction up to master time m. */
static void z80_sync(ZTR158Game *g, int64_t m) {
    ZTZ80 *z = &g->z80;
    int64_t target = m / 15;
    if(!g->audio_ready) return;
    if(g->z80_reset || g->z80_busreq || z->program == ZT_Z80_PROG_NONE || z->fault) {
        if(z->t < target) z->t = target;   /* frozen: time passes */
        return;
    }
    z->until = target;
    while(z->t < z->until && !z->fault) {
        if(z->program == ZT_Z80_PROG_DRIVER) zt_z80_run_driver(z);
        else zt_z80_run_stub(z);
    }
    if(z->fault) {
        g->z80_faults++; g->z80_fault_pc = z->fault_pc; g->z80_fault_info = z->fault_info;
    }
}
static void z80_sync_now(ZTR158Game *g) { if(g->audio_ready) z80_sync(g, zt_r164_now_mclk(g)); }
/* End of a frame: finish the Z80 and the chips up to the VBlank, then raise
 * the Z80 INT line for one scanline. */
static void audio_vblank(ZTR158Game *g) {
    int64_t end;
    if(!g->audio_ready) return;
    uint64_t profile_start=r218_cpu_now(g);
    end = (int64_t)zt_r199_boundary_mclk(g); /* modeled deadline, not CPU overshoot */
    z80_sync(g, end);
    zt_audio_render_to(&g->audio, end);
    g->audio_frame_mclk = end;
    g->z80.int_until = end / 15 + 228;
    if(profile_start){g->r218_audio_ns+=r218_elapsed(g,profile_start);g->r218_audio_calls++;}
}
static void z80_busreq_write(ZTR158Game *g, unsigned req) {
    if(req && !g->z80_busreq) z80_sync_now(g);
    if(!req && g->z80_busreq) { int64_t t = zt_r164_now_mclk(g) / 15; if(g->z80.t < t) g->z80.t = t; }
    g->z80_busreq = req;
}
static void z80_reset_write(ZTR158Game *g, unsigned run) {
    if(!g->audio_ready) return;
    if(!run && !g->z80_reset) { z80_sync_now(g); g->z80_reset = 1; }
    else if(run && g->z80_reset) {
        ZTZ80 *z = &g->z80;
        int64_t t = zt_r164_now_mclk(g) / 15;
        if(z->t > t) t = z->t;
        z80_power(g);                       /* register reset; RAM is kept */
        g->z80_reset = 0;
        z->t = t;
        z80_identify(g);
    }
}

/* ------------------------------------------------------------------- I/O */
static ZTR158Game *game_of(ZTCpu *c) { return (ZTR158Game *)c->user; }

static uint8_t pad_read(ZTR158Game *g, unsigned port) {
    /* Standard 3-button pad, active-low.  TH=1: 0 1 C B R L D U,
     * TH=0: 0 0 St A 0 0 D U. */
    uint8_t b = g->pad_buttons[port], th = g->pad_th[port];
    uint8_t up = b & 1u, dn = (b >> 1) & 1u, lf = (b >> 2) & 1u, rt = (b >> 3) & 1u;
    uint8_t bb = (b >> 4) & 1u, cc = (b >> 5) & 1u, aa = (b >> 6) & 1u, st = (b >> 7) & 1u;
    uint8_t v;
    if(th) v = (uint8_t)(0x40u | (!up) | (!dn << 1) | (!lf << 2) | (!rt << 3) | (!bb << 4) | (!cc << 5));
    else v = (uint8_t)((!up) | (!dn << 1) | (!aa << 4) | (!st << 5));
    return v;
}
/* R172 uses the same synthetic NTSC beam for the HV and status ports.
 * A full 68K/VDP bus-slot scheduler is still outside this host adapter. */
static ZTR172Beam zt_r172_game_beam(const ZTR158Game *g) {
    return zt_r172_beam(g->cpu.cycles - g->frame_start_cycles,
                        g->frame_interval_cycles,
                        g->vdp.reg[1], g->vdp.reg[12]);
}
static void unsupported(ZTR158Game *g, uint32_t addr) {
    g->io_unsupported++; g->last_unsupported = addr;
}
uint32_t zt_r158_io_read(ZTCpu *c, uint32_t addr, unsigned size) {
    ZTR158Game *g = game_of(c);
    if(addr >= 0xA04000u && addr < 0xA06000u) {      /* YM2612 status */
        z80_sync_now(g);
        return g->audio_ready ? zt_audio_ym_status(&g->audio, zt_r164_now_mclk(g)) : 0u;
    }
    if(addr >= 0xA00000u && addr < 0xA10000u) {
        uint32_t o = addr & 0x1FFFu;
        if(!g->z80_busreq) z80_sync_now(g);
        return size == 1 ? g->z80_ram[o] : ((uint32_t)g->z80_ram[o] << 8) | g->z80_ram[(o + 1u) & 0x1FFFu];
    }
    /* Clock visible scanlines when a 68000 I/O read samples VDP state.
     * This does not change the CPU's interrupt dispatch or frame pacing. */
    if (addr >= 0xC00000u && addr < 0xC00010u)
        zt_r175_game_hint_sync(g);
    switch(addr & ~1u) {
    case 0xC00000u: case 0xC00002u: {
        /* 68000 BYTE reads select D15-D8 or D7-D0 of one VDP word
         * access. Both CPU byte lanes advance the VDP address once. */
        uint64_t now = zt_r190_fifo_now_mclk(g);
        uint64_t release = zt_native_menu_vdp_read_ready(&g->vdp, now);
        if (release > now) zt_r201_wait_mclk(g, release);
        if (c->fault) return 0u;
        uint16_t data = zt_native_menu_vdp_data_read(&g->vdp);
        return size == 1u ? (addr & 1u ? data & 0xFFu : data >> 8u) : data;
    }
    case 0xC00004u: case 0xC00006u: {
        /* R190: FULL/EMPTY and target-memory commits reflect elapsed CPU
         * time. DMA transfers still use the synchronous legacy path. */
        ZTR172Beam beam = zt_r172_game_beam(g);
        if (beam.raster < ((g->vdp.reg[1]&8u)?240u:224u))
            zt_native_menu_vdp_scan_sprites(&g->vdp, beam.raster);
        zt_native_menu_vdp_fifo_advance(&g->vdp,
                                        zt_r190_fifo_now_mclk(g));
        uint16_t st = (uint16_t)(zt_native_menu_vdp_status_read(&g->vdp) |
                          (beam.vblank ? 0x0008u : 0u) |
                          (beam.hblank ? 0x0004u : 0u));
        return size == 1 ? (addr & 1u ? st & 0xFFu : st >> 8) : st;
    }
    case 0xC00008u: case 0xC0000Au: {
        ZTR172Beam beam = zt_r172_game_beam(g);
        uint16_t hv = (uint16_t)(((uint16_t)beam.v << 8u) | beam.h);
        return size == 1 ? (addr & 1u ? hv & 0xFFu : hv >> 8) : hv;
    }
    case 0xA10000u: return size == 1 ? 0xA0u : 0x00A0u;     /* overseas NTSC */
    case 0xA10002u: return pad_read(g, 0);
    case 0xA10004u: return pad_read(g, 1);
    case 0xA10008u: case 0xA1000Au: case 0xA1000Cu: return 0x40u;
    case 0xA11100u: {                                       /* bit 8: 0 = bus granted */
        uint32_t v = g->z80_busreq || g->z80_reset ? 0u : 0x0100u;
        return size == 1 ? (addr & 1u ? 0u : v >> 8) : v;
    }
    case 0xA11200u: return 0;
    default: break;
    }
    unsupported(g, addr);
    return 0;
}
void zt_r158_io_write(ZTCpu *c, uint32_t addr, uint32_t value, unsigned size) {
    ZTR158Game *g = game_of(c);
    if(addr >= 0xA04000u && addr < 0xA06000u) {      /* YM2612 from the 68000 */
        if(g->audio_ready) {
            int64_t m; z80_sync_now(g); m = zt_r164_now_mclk(g);
            if(size == 1) {
                zt_audio_ym_timer_write(&g->audio, m, addr & 3u, (uint8_t)value);
                zt_audio_ym_event(&g->audio, m, addr & 3u, (uint8_t)value);
            } else {
                zt_audio_ym_timer_write(&g->audio, m, addr & 2u, (uint8_t)(value >> 8));
                zt_audio_ym_event(&g->audio, m, addr & 2u, (uint8_t)(value >> 8));
            }
        }
        return;
    }
    if(addr >= 0xA06000u && addr < 0xA07F00u) return;  /* Z80 bank reg: Z80 side only */
    if(addr == 0xA07F11u) { if(g->audio_ready) zt_audio_psg_event(&g->audio, zt_r164_now_mclk(g), (uint8_t)value); return; }
    if(addr >= 0xA00000u && addr < 0xA10000u) {
        uint32_t o = addr & 0x1FFFu;
        if(!g->z80_busreq) z80_sync_now(g);
        if(size == 1) g->z80_ram[o] = (uint8_t)value;
        else { g->z80_ram[o] = (uint8_t)(value >> 8); g->z80_ram[(o + 1u) & 0x1FFFu] = (uint8_t)value; }
        return;
    }
    switch(addr & ~1u) {
    case 0xC00000u: case 0xC00002u:
        if(size == 1) value = (value & 0xFFu) * 0x101u;
        vdp_data(g, (uint16_t)value); return;
    case 0xC00004u: case 0xC00006u:
        if(size == 1) value = (value & 0xFFu) * 0x101u;
        vdp_control(g, (uint16_t)value); return;
    case 0xC00010u: case 0xC00012u: case 0xC00014u: case 0xC00016u:
        /* SN76489 PSG: byte at odd address; a word write puts it on D7..D0 */
        if(g->audio_ready) zt_audio_psg_event(&g->audio, zt_r164_now_mclk(g), (uint8_t)value);
        return;
    case 0xC0001Cu: return;                     /* VDP debug register */
    case 0xA10002u: g->pad_th[0] = (value & 0x40u) != 0; return;
    case 0xA10004u: g->pad_th[1] = (value & 0x40u) != 0; return;
    case 0xA10008u: case 0xA1000Au: case 0xA1000Cu: return; /* port direction */
    case 0xA11100u:
        if(size == 1 && (addr & 1u)) return;
        z80_busreq_write(g, size == 1 ? (value & 1u) : (value & 0x100u) != 0); return;
    case 0xA11200u:
        if(size == 1 && (addr & 1u)) return;
        z80_reset_write(g, size == 1 ? (value & 1u) : (value & 0x100u) != 0); return;
    case 0xA14000u: case 0xA14002u: return;     /* TMSS */
    default: break;
    }
    unsupported(g, addr);
}

/* R208 independent enhancement clocks: texture-table updates are pure RAM
 * operations. Original actor callbacks run only at their safe main-loop
 * call site, never inside an arbitrary interrupted original routine. */
static uint16_t r208_word(const uint8_t *r,unsigned a){return (uint16_t)((r[a]<<8)|r[a+1u]);}
int zt_r208_texture_step(uint8_t ram[65536]){
    uint8_t *copy=malloc(65536u);if(!copy)return -1;
    memcpy(copy,ram,65536u);
    int rc=zt_r209_texture_apply(copy);
    if(!rc)memcpy(ram,copy,65536u);
    free(copy);return rc;
}
static void r208_reset_cadence(ZTR158Game *g){
    g->cadence_generation++;g->cadence_armed=0;g->texture_failed=0;g->texture_next=0;g->ai_next=0;g->ai_due=0;g->ai_dispatch=0;
}
int zt_r208_game_options(ZTR158Game *g,int smooth,int window3d){
    if(!g||!g->thread_started)return -1;
    pthread_mutex_lock(&g->lock);
    if(g->state!=ZT_R158_AT_VBLANK){pthread_mutex_unlock(&g->lock);return -1;}
    smooth=!!smooth;window3d=!!window3d;g->r229_window3d=(unsigned)window3d;
    if(g->smooth_enabled!=(unsigned)smooth){g->smooth_enabled=(unsigned)smooth;r208_reset_cadence(g);g->map_valid=0;}
    if(g->capture_render!=(unsigned)(smooth||window3d)){
        g->capture_render=(unsigned)(smooth||window3d);
        if(!g->capture_render){if(!g->r229_live_active)g->render_pending=0;for(unsigned i=0;i<3;i++)g->render_snapshot[i].valid=0;}
    }
    pthread_mutex_unlock(&g->lock);return 0;
}
void zt_r208_render_begin(ZTCpu *c){
    ZTR158Game *g=c?c->user:NULL;
    if(!g||!g->capture_render)return;
    unsigned slot=(g->render_slot+1u)%3u;
    ZTR208RenderSnapshot *s=&g->render_snapshot[slot];
    s->valid=0;s->visible=0;g->render_pending=slot+1u;
    memcpy(s->d,c->d,sizeof s->d);memcpy(s->a,c->a,sizeof s->a);s->sr=SR_GET(c);s->regs_valid=1;
    s->texture_tick=g->texture_ticks;s->cadence_generation=g->cadence_generation;
    memcpy(s->ram,c->ram,65536u);
    s->pose[0]=r208_word(c->ram,0x0decu);s->pose[1]=r208_word(c->ram,0x0deeu);
    s->pose[2]=r208_word(c->ram,0x0e04u)&511u;s->pose[3]=r208_word(c->ram,0x0e1au);
    if(g->r229_window3d&&c==&g->cpu&&c->raster_hook==zt_r177_cpu_raster_event&&!c->footprint&&zt_r229_trace_begin(g,slot)){
        g->r229_live_active=1;g->r229_raster_deadline=c->raster_at;
        c->raster_hook=r229_live_raster_event;c->raster_at=R229_OBSERVE;
    }
}
void zt_r208_render_end(ZTCpu *c){
    ZTR158Game *g=c?c->user:NULL;
    if(!g||!g->render_pending)return;
    unsigned slot=g->render_pending-1u;g->render_pending=0;
    int observed=g->r229_live_active;
    if(observed){g->r229_live_active=0;c->footprint=NULL;
        c->raster_hook=zt_r177_cpu_raster_event;
        if(c->raster_at==R229_OBSERVE)c->raster_at=g->r229_raster_deadline;}
    if(c->fault||!g->capture_render)return;
    ZTR208RenderSnapshot *s=&g->render_snapshot[slot];
    memcpy(s->raster,c->ram+0x3926u,10240u);
    s->serial=++g->render_serial;s->vblank=g->vblanks;s->valid=1;g->render_slot=slot;
    if(observed)zt_r229_trace_end(g,slot,s->serial);
    zt_r208_cadence_service(g);
}
void zt_r208_cadence_service(ZTR158Game *g){
    if(!g||!g->smooth_enabled||!g->cadence_armed)return;
    if(!zt_r164_in_gameplay(g)||g->ram[0x28fcu]!=g->cadence_level){r208_reset_cadence(g);return;}
    if(g->render_pending||g->texture_busy||g->texture_failed)return;
    /* Keep the deadline on the 60 Hz gameplay clock even when a render
     * spans it. Service on the first safe boundary, without losing phase. */
    while(g->vblanks>=g->texture_next){
        if(zt_r208_texture_step(g->ram)){g->texture_failed=1;break;}
        g->texture_ticks++;g->texture_next+=4u;
    }
}
void zt_r208_texture_call(ZTCpu *c,void (*original)(ZTCpu *),uint32_t ret){
    ZTR158Game *g=c->user;
    if(!g||!g->smooth_enabled){PUSH32(c,ret);original(c);return;}
    if(!g->cadence_armed||g->cadence_level!=g->ram[0x28fcu]){
        r208_reset_cadence(g);g->cadence_armed=1;g->cadence_level=g->ram[0x28fcu];
        g->texture_next=g->vblanks+4u;g->ai_next=g->vblanks*3u;
        /* First update uses unchanged original code, also initializing D/A regs. */
        g->texture_busy=1;PUSH32(c,ret);original(c);g->texture_busy=0;g->texture_ticks++;zt_r208_cadence_service(g);return;
    }
    if(g->texture_failed){PUSH32(c,ret);original(c);return;}
    /* $23C2 increments the general gameplay pass counter. Never slow that
     * counter when only the following animated metatexture list is detached. */
    uint32_t at=c->a[6]+(uint32_t)(-29002);
    uint16_t count=(uint16_t)ADD_FLAGS(c,RD16(c,at),1u,2);
    WR16(c,at,count);c->d[0]=(c->d[0]&0xffff0000u)|count;
    c->a[0]=c->a[6]+15574u;c->a[1]=c->a[6]+(uint32_t)(-7226);
    c->d[3]=(c->d[3]&0xffff0000u)|RD16(c,c->a[0]);
    c->cycles+=68;zt_r208_cadence_service(g);
}
/* $138F6..$1395C load ten 38-byte mobile-actor descriptors and
 * initialize movement state at $139CA. Do not throttle the shared list,
 * player proxy, or callbacks outside this descriptor family. */
int zt_r208_skip_actor(ZTCpu *c){
    ZTR158Game *g=c?c->user:NULL;
    if(!g||!g->smooth_enabled||!g->cadence_armed||!g->ai_dispatch||g->ai_due||g->cadence_level!=g->ram[0x28fcu])return 0;
    if(!c->rom||c->rom_len<0xac88u)return 0;
    uint32_t a=c->a[0]&0xffffffu;
    if(a<0xff0000u||a>0xffffc5u)return 0;
    uint32_t cb=RD32(c,a+18u);
    if(!cb||(int16_t)RD16(c,a+54u)<=0)return 0;
    for(unsigned i=0;i<10u;i++){
        unsigned p=0xab0cu+38u*i;
        uint32_t entry=((uint32_t)c->rom[p]<<24)|((uint32_t)c->rom[p+1]<<16)|((uint32_t)c->rom[p+2]<<8)|c->rom[p+3];
        if(cb==entry)return 1;
    }
    return 0;
}
void zt_r208_actor_call(ZTCpu *c,void (*original)(ZTCpu *),uint32_t ret){
    ZTR158Game *g=c->user;
    if(!g||!g->smooth_enabled||!g->cadence_armed||g->cadence_level!=g->ram[0x28fcu]){PUSH32(c,ret);original(c);return;}
    /* 9 Hz on a 60 Hz clock: 20 third-VBlanks per deadline. */
    const uint64_t ai_now=g->vblanks*3u;
    g->ai_due=ai_now>=g->ai_next;
    if(g->ai_due){
        /* Retain overdue periods. Service one per safe traversal, never
         * repeat the shared object dispatcher or discard an AI deadline. */
        if(ai_now-g->ai_next>=20u)g->ai_late++;
        g->ai_next+=20u;g->ai_ticks++;
    }
    g->ai_dispatch=1;PUSH32(c,ret);original(c);g->ai_dispatch=0;
}

/* Original $E816 clamps the camera cell to 5..27; $E8E8/$EAAA
 * traverse 10x10 cells at stride 32 and map the cell via $FF7BC6 then
 * ROM $E23E. Extract just the tile generation, not the adjacent trigger,
 * discovery, and SAT writes. Those still execute on the original path. */
static int r209_map_tiles_at(const uint8_t ram[65536],const uint8_t *rom,size_t rom_len,unsigned x,unsigned y,uint16_t tiles[100]){
    if(!ram||!rom||!tiles||rom_len<0xe33eu)return -1;
    unsigned ptr=((unsigned)r208_word(ram,0x1024u)<<16)|r208_word(ram,0x1026u);
    if(ptr<0xff0000u||ptr>0xfffc00u)return -1;
    if(x>31u||y>31u)return -1;
    x=x<5u?5u:x>27u?27u:x;y=y<5u?5u:y>27u?27u:y;
    unsigned base=(ptr&65535u)+(y-5u)*32u+x-5u;
    for(unsigned j=0;j<10;j++)for(unsigned i=0;i<10;i++){
        unsigned cell=ram[base+j*32u+i];
        tiles[j*10u+i]=(uint16_t)(0xe347u+rom[0xe23eu+ram[0x7bc6u+cell]]);
    }
    return 0;
}
int zt_r209_map_tiles(const uint8_t ram[65536],const uint8_t *rom,size_t rom_len,uint16_t tiles[100]){
    return ram?r209_map_tiles_at(ram,rom,rom_len,ram[0x0decu],ram[0x0deeu],tiles):-1;
}
/* E966/E99E: player marker and optional three heading dots. Coordinates
 * are raw SAT coordinates (including the original 128-pixel bias). */
static int r210_asr(int x,unsigned n){return x>=0?x/(1<<n):-((-x+(1<<n)-1)/(1<<n));}
int zt_r210_map_marker(const uint8_t *ram,const uint8_t *rom,size_t len,unsigned phase,uint16_t out[4][3]){
    if(!ram||!rom||!out||len<0xeb5au)return 0;
    unsigned x=r208_word(ram,0x0decu),y=r208_word(ram,0x0deeu);
    if(x>=8192u||y>=8192u)return 0;
    int cx=(int)(x>>8),cy=(int)(y>>8);
    cx=cx<5?5:cx>27?27:cx;cy=cy<5?5:cy>27?27:cy;
    int px=270+r210_asr((int)x-cx*256,5),py=302+r210_asr((int)y-cy*256,5);
    unsigned table=(ram[0x1062u]&128u)?0xe956u:0xeb4au;
    out[0][0]=(uint16_t)py;out[0][1]=r208_word(rom,table+2u*(phase&7u));out[0][2]=(uint16_t)px;
    if(!(ram[0x0eb7u]&1u))return 1;
    int dx=(int16_t)r208_word(ram,0xe00u),dy=(int16_t)r208_word(ram,0xe02u);
    for(unsigned i=1;i<4;i++){
        int sx=r210_asr(dx,i==1?6:5),sy=r210_asr(dy,i==1?6:5);
        if(i==3){sx+=r210_asr(sx,1);sy+=r210_asr(sy,1);}
        out[i][0]=(uint16_t)(py+sy);out[i][1]=0xe34fu;out[i][2]=(uint16_t)(px+sx);
    }
    return 4;
}
void zt_r209_map_service(ZTR158Game *g){
    if(!g)return;
    if(!g->smooth_enabled||!zt_r164_in_gameplay(g)||!zt_r209_map_layout(&g->vdp)){g->map_valid=0;return;}
    uint64_t slot=zt_r345_map_slot(g->vblanks);
    unsigned level=g->ram[0x28fcu];
    if(g->map_valid&&g->map_slot==slot&&g->map_level==level)return;
    const uint8_t *pose_ram=g->ram;
    unsigned x=g->ram[0x0decu],y=g->ram[0x0deeu];
    /* B9A6 temporarily subtracts the direction-vector offset from the
     * player coordinates. Use the unmodified entry pose while it runs. */
    if(g->render_pending){const ZTR208RenderSnapshot *s=&g->render_snapshot[g->render_pending-1u];x=s->pose[0]>>8;y=s->pose[1]>>8;pose_ram=s->ram;}
    if(r209_map_tiles_at(g->ram,g->cpu.rom,g->cpu.rom_len,x,y,g->map_tiles)){g->map_valid=0;return;}
    g->marker_count=(unsigned)zt_r210_map_marker(pose_ram,g->cpu.rom,g->cpu.rom_len,(unsigned)(g->vblanks/4u),g->map_marker);
    g->map_marker_mode=!!(pose_ram[0x1062u]&128u);
    g->map_slot=slot;g->map_level=level;g->map_valid=1;g->map_ticks++;
}
void zt_r209_observe_display(ZTR158Game *g){
    if(!g||!g->capture_render||g->vdp.dma_68k_active||g->vdp.dma_fill_active||g->vdp.dma_copy_active)return;
    for(unsigned i=0;i<3;i++){
        ZTR208RenderSnapshot *s=&g->render_snapshot[(g->render_slot+3u-i)%3u];
        if(s->valid&&!memcmp(g->vdp.vram+0x20u,s->raster,10240u)){
            if(!s->visible){s->visible=1;s->visible_vblank=g->vblanks;}
            break;
        }
    }
}

/* --------------------------------------------------------------- threads */
static void handoff_and_wait(ZTR158Game *g) {
    zt_r208_cadence_service(g);
    zt_r209_observe_display(g);
    zt_r209_map_service(g);
    if(g->r218_cpu_start){g->r218_cpu_ns+=r218_elapsed(g,g->r218_cpu_start);g->r218_handoffs++;}
    pthread_mutex_lock(&g->lock);
    g->state = ZT_R158_AT_VBLANK;
    pthread_cond_broadcast(&g->cond);
    while(g->state == ZT_R158_AT_VBLANK && !g->quit) pthread_cond_wait(&g->cond, &g->lock);
    pthread_mutex_unlock(&g->lock);
    g->r218_cpu_start=r218_cpu_now(g);
    if(g->quit) zt_cpu_fault(&g->cpu, g->cpu.last_pc, 0x0517u); /* unwind */
}

/* Level-6 interrupt at an instruction boundary: push PC and SR exactly as
 * the 68000 exception sequence would, run the original handler, which ends
 * in RTE and restores the interrupted code's SR. */
static void vblank_irq(ZTCpu *c) {
    ZTR158Game *g = game_of(c);
    if(!r361_stack_check(g,c))return;
    uint32_t sr = SR_GET(c);
    unsigned deferred = g->dma_vblank_deferred;
    if (deferred) {
        /* DMA already clocked and presented these frames. A single
         * eligible level-6 acknowledgement consumes the pending event. */
        g->dma_vblank_deferred = 0u;
        c->irq_at = g->frame_start_cycles + zt_r197_budget(g);
    } else {
        /* Preserve the existing non-DMA VBlank path. */
        zt_native_menu_vdp_fifo_advance(&g->vdp, zt_r199_boundary_mclk(g));
        zt_native_menu_vdp_vblank(&g->vdp);
        audio_vblank(g);
        g->frame_start_cycles += zt_r197_budget(g);
        g->frame_interval_cycles=r240_next_budget(g);
        c->irq_at = g->frame_start_cycles + g->frame_interval_cycles;
        c->raster_at = c->cycles;
        g->vblanks++;
        g->vblank_handoff_pending = 1u;
    }
    g->irq_pc = c->last_pc;
    if(!(g->vdp.reg[1] & 0x20u)) {
        if (g->vblank_handoff_pending) {
            g->vblank_handoff_pending = 0u;
            if (g->thread_started && !c->fault) handoff_and_wait(g);
        }
        return;
    }
    uint8_t *observed_footprint=c->footprint;
    if(g->r229_live_active)c->footprint=NULL;
    c->in_irq = 1;
    /* 68000 level-6 interrupt acknowledge clears VINT occurrence D7. */
    zt_native_menu_vdp_vint_ack(&g->vdp);
    c->a[7] -= 4u; zt_mem_wr32(c, c->a[7], c->last_pc);
    c->a[7] -= 2u; zt_mem_wr16(c, c->a[7], sr);
    c->imask = 6u;
    zt_r158_game_000AA2(c);
    c->in_irq = 0;
    if(g->r229_live_active)c->footprint=observed_footprint;
    if (g->vblank_handoff_pending) {
        g->vblank_handoff_pending = 0u;
        if(g->thread_started && !c->fault) handoff_and_wait(g);
    }
}

/* Idle only at the verified original loop head. No gameplay callback is
 * skipped, and no extra pass is run to catch up. Deliver normal VBlank IRQs
 * (including audio/VDP/controller handoffs) for the remaining deadline.
 * The previous frame interval is never modified partway through a frame. */
static void r240_pace_head(ZTR158Game *g,ZTCpu *c){
    if(!g->r240_real_thread || c!=&g->cpu || c->irq!=vblank_irq)return;
    if(!g->stability.enabled){g->r240_armed=0;return;}
    uint32_t sp=c->a[7];
    if(sp<0xff0000u || sp>0xfffffcu || (sp&1u)){g->r240_armed=0;return;}
    uint32_t ret=zt_mem_rd32(c,sp);
    if(c->fault)return;
    if(!g->r240_armed || g->r240_game_sp!=sp || g->r240_game_return!=ret ||
       g->r240_game_level!=g->ram[0x28fcu]){
        g->r240_armed=1;g->r240_game_sp=sp;g->r240_game_return=ret;
        g->r240_game_level=g->ram[0x28fcu];
    }else{
        /* The host can turn the option off while parked in this wait. */
        while(!c->fault && g->stability.enabled && g->r240_armed && g->vblanks<g->r240_next_head){
            if(c->in_irq || c->imask>=6u)break;
            uint64_t before=g->vblanks;
            c->last_pc=0x1442u;
            /* Advance to the next real beam/IRQ event, not straight past
             * pending FIFO writes or scanline status transitions. */
            int64_t next=c->irq_at;
            if(c->raster_hook && c->raster_at<next)next=c->raster_at;
            if(c->cycles<next)c->cycles=next;
            if(c->raster_hook && c->cycles>=c->raster_at)c->raster_hook(c);
            if(!c->fault)zt_cpu_poll_irq(c);
            if(g->vblanks>before)g->r240_idle_vblanks+=g->vblanks-before;
            else if(!c->fault && c->irq_at<=c->cycles && c->raster_at<=c->cycles)break;
        }
        if(!g->stability.enabled || !g->r240_armed){g->r240_armed=0;return;}
        if(g->vblanks==g->r240_next_head)g->r240_paced++;
        else g->r240_missed++;
    }
    g->r240_next_head=g->vblanks+ZT_R161_TARGET_VBLANKS;
}

/* R164: called by the reconstruction every time the ORIGINAL main loop reaches
 * its head $1442 (config hook_at), replacing R158's return-at-loop-head
 * structure so the original can also run from its reset vector. */
void zt_r164_loop_head(ZTCpu *c) {
    ZTR158Game *g = game_of(c);
    if(g->r325_skip_head){g->r325_skip_head=0;return;}
    r240_pace_head(g,c);
    if(c->fault)return;
    /* The original $102C invocation retains its return at the main-loop
     * stack head. $E14 is a genuine campaign; $E68 is an attract demo. */
    uint32_t sp=c->a[7];
    g->r315_real_campaign=sp>=0xff0000u&&sp<=0xfffffcu&&!(sp&1u)&&
        !memcmp(g->ram+(sp&65535u),"\x00\x00\x0e\x14",4);
    if(g->head_valid > 0 && c->cycles >= g->last_head_cycles){
        g->r219_pass_cycles=(uint64_t)(c->cycles-g->last_head_cycles);
        g->r219_pass_wait=g->r213_bus_wait_cycles-g->r219_head_wait;
        g->r219_pass_steps=c->steps-g->r219_head_steps;
        if(g->last_head_cycles)zt_r161_frame_observe(&g->stability, c->cycles - g->last_head_cycles);
    }
    g->last_head_cycles = c->cycles;
    g->r219_head_wait=g->r213_bus_wait_cycles;
    g->r219_head_steps=c->steps;
    if(g->head_valid > 0) g->ticks++;
    zt_r245_service_kill(g);
#ifdef ZT_R367_ITEMS
    zt_r367_service(g); if(c->fault)return;
#endif
    zt_r165_ammo_prevent_last_round(g);
    memcpy(g->head_ram, g->ram, sizeof g->head_ram);
    g->head_vblank[0] = g->head_vblank[1];
    memcpy(g->head_pose[0], g->head_pose[1], sizeof g->head_pose[0]);
    g->head_vblank[1] = g->vblanks;
    g->head_pose[1][0] = (uint16_t)((g->ram[0x0DEC] << 8) | g->ram[0x0DED]);
    g->head_pose[1][1] = (uint16_t)((g->ram[0x0DEE] << 8) | g->ram[0x0DEF]);
    g->head_pose[1][2] = (uint16_t)(((g->ram[0x0E04] << 8) | g->ram[0x0E05]) & 0x1FFu);
    g->head_pose[1][3] = (uint16_t)((g->ram[0x0E1A] << 8) | g->ram[0x0E1B]);
    if(g->head_valid < 2) g->head_valid++;
    g->head_seen_vblank = g->vblanks;
#if defined(ZT_R320_CHECKPOINT_TEST) || defined(ZT_R324_QUICKSAVE)
    extern void zt_r320_at_head(ZTR158Game *);
    zt_r320_at_head(g);
#else
    if(g->tick_hook) g->tick_hook(g);    /* test/diagnostic observer only */
#endif
}

#ifdef ZT_R325_GLOBAL_LOAD
static void r325_title_return(ZTCpu*c){
    extern void f_000976(ZTCpu *);
    /* Original $E14: BRA.W $976 (10 cycles). */
    STEP(c,0xE14U,10);
    f_000976(c);
}
#endif
static void *game_thread(void *opaque) {
    ZTR158Game *g = (ZTR158Game *)opaque;
    ZTCpu *c = &g->cpu;
    r361_stack_init(g);
    r362_worker=g;
    g->r218_cpu_start=r218_cpu_now(g);
    g->r240_real_thread=1;
#ifdef ZT_R325_GLOBAL_LOAD
    if(g->r325_resume){
        extern int zt_r325_enter(ZTR158Game *);
        if(zt_r325_enter(g))FAULT(c,0x1442,0x32500001u);
        else {
            zt_r158_game_001442(c);
            /* Original return $E14 is BRA $976, which resets the menu stack. */
            if(!c->fault&&!g->quit)r325_title_return(c);
        }
    } else
#endif
    if(g->boot_mode) {
        /* R164: the complete original program from its reset vector ($000200):
         * boot, intro, title, menus, options, character select, game, game
         * over and back.  It never returns unless faulted or stopped. */
        zt_r158_game_000200(c);
    } else {
        /* original $0E10: BSR $102C, returning to $0E14 (game over) */
        PUSH32(c, 0x0E14u);
        zt_r158_game_00102C(c);
    }
    r362_worker=NULL;
    pthread_mutex_lock(&g->lock);
    g->state = c->fault ? ZT_R158_FAULTED : ZT_R158_RETURNED;
    pthread_cond_broadcast(&g->cond);
    pthread_mutex_unlock(&g->lock);
    return NULL;
}

int zt_r158_game_init(ZTR158Game *g, const uint8_t *rom, uint32_t rom_len,
                      const uint8_t ram[65536], const ZTNativeMenuVDP *vdp,
                      uint32_t sp) {
    if(!g || !rom || rom_len < 0x100000u || !ram || !vdp) return -1;
    memset(g, 0, sizeof *g);
    g->r218_profile=getenv("ZT_RENDER_PROFILE")!=NULL;
    memcpy(g->ram, ram, sizeof g->ram);
    g->vdp = *vdp;
    zt_native_menu_vdp_fifo_enable(&g->vdp);
    g->vdp.fifo_vblank_origin = 1u; /* R200: same origin as the H/V beam. */
    g->pad_th[0] = g->pad_th[1] = 1;
    g->cpu.ram = g->ram; g->cpu.rom = rom; g->cpu.rom_len = rom_len;
    g->cpu.io_read = zt_r158_io_read; g->cpu.io_write = zt_r158_io_write;
    g->cpu.user = g;
    g->cpu.ram_write16_filter = zt_r165_ammo_write_filter;
    g->cpu.a[6] = 0xFF8000u; g->cpu.a[7] = sp;
    g->cpu.step_limit = UINT64_MAX;
    /* SR at the original $0E10 is $2504 (interrupt mask 5): VBlank enabled */
    g->cpu.imask = 5; g->cpu.irq_level = 6; g->cpu.irq = vblank_irq;
    g->cpu.irq_at = ZT_R158_NTSC_FRAME_CYCLES;
    zt_r177_game_raster_bind(g);
    g->frame_interval_cycles=ZT_R158_NTSC_FRAME_CYCLES;
    zt_r161_frame_defaults(&g->stability);
    pthread_mutex_init(&g->lock, NULL);
    pthread_cond_init(&g->cond, NULL);
    audio_setup(g);
    return 0;
}
static int wait_parked(ZTR158Game *g) {
    int st;
    pthread_mutex_lock(&g->lock);
    while(g->state == ZT_R158_RUNNING) pthread_cond_wait(&g->cond, &g->lock);
    st = g->state;
    pthread_mutex_unlock(&g->lock);
    return st;
}
int zt_r164_game_init_boot(ZTR158Game *g, const uint8_t *rom, uint32_t rom_len) {
    static uint8_t zero_ram[65536];
    ZTNativeMenuVDP vdp;
    uint32_t ssp;
    if(!rom || rom_len < 0x100000u) return -1;
    zt_native_menu_vdp_reset(&vdp);
    memset(vdp.reg, 0, sizeof vdp.reg);
    ssp = ((uint32_t)rom[0] << 24) | ((uint32_t)rom[1] << 16) | ((uint32_t)rom[2] << 8) | rom[3];
    if(zt_r158_game_init(g, rom, rom_len, zero_ram, &vdp, ssp) != 0) return -1;
    g->boot_mode = 1;
    g->cpu.imask = 7;              /* 68000 reset: SR = $2700 */
    return 0;
}
int zt_r158_game_start(ZTR158Game *g) {
    if(!g || g->thread_started) return -1;
    g->r231_skip_boot = g->boot_mode && g->skip_intro_parts;
    g->r231_skipped_calls = 0;
    g->state = ZT_R158_RUNNING;
    g->thread_started = 1;
    if(ZT_WORKER_CREATE(&g->thread, NULL, game_thread, g, ZT_CRASH_GAME) != 0) {
        g->thread_started = 0;
        return -1;
    }
    return wait_parked(g);
}
int zt_r158_game_modern_set(ZTR158Game *g,const ZTR160Motion *motion){
    int result=-1;
    if(!g||!motion||!g->thread_started)return -1;
    pthread_mutex_lock(&g->lock);
    if(g->state==ZT_R158_AT_VBLANK){
        zt_r160_sample_quick_turn(g,motion);
        g->modern_motion=*motion;
        result=0;
    }
    pthread_mutex_unlock(&g->lock);
    return result;
}
int zt_r161_game_stabilize_set(ZTR158Game *g,int enabled){
    int result=-1;
    if(!g||!g->thread_started)return -1;
    pthread_mutex_lock(&g->lock);
    if(g->state==ZT_R158_AT_VBLANK){
        if(g->stability.enabled!=!!enabled)g->r240_armed=0;
        zt_r161_frame_set(&g->stability,enabled);
        result=0;
    }
    pthread_mutex_unlock(&g->lock);
    return result;
}
int zt_r158_game_vblank(ZTR158Game *g, uint8_t pad1, uint8_t pad2) {
    if(!g || !g->thread_started) return -1;
    pthread_mutex_lock(&g->lock);
    if(g->state != ZT_R158_AT_VBLANK) { int st = g->state; pthread_mutex_unlock(&g->lock); return st; }
    g->pad_buttons[0] = pad1; g->pad_buttons[1] = pad2;
    g->state = ZT_R158_RUNNING;
    pthread_cond_broadcast(&g->cond);
    pthread_mutex_unlock(&g->lock);
    return wait_parked(g);
}
void zt_r158_game_stop(ZTR158Game *g) {
    if(!g || !g->thread_started) return;
    pthread_mutex_lock(&g->lock);
    g->quit = 1;
    pthread_cond_broadcast(&g->cond);
    pthread_mutex_unlock(&g->lock);
    pthread_join(g->thread, NULL);
    if(g->r229_live_active){g->cpu.footprint=NULL;g->r229_live_active=0;}
    zt_r229_trace_destroy(g);
    g->thread_started = 0;
    if(g->audio_ready) { zt_audio_shutdown(&g->audio); g->audio_ready = 0; }
    if(g->z80_trace) { fclose(g->z80_trace); g->z80_trace = NULL; }
    pthread_cond_destroy(&g->cond);
    pthread_mutex_destroy(&g->lock);
}

int zt_r321_game_fault_details(const ZTR158Game *g,FILE *f){
    if(!g||!f||g->state!=ZT_R158_FAULTED)return -1;
    fprintf(f,"Zero Tolerance native game fault diagnostic (R323 format)\n");
    fprintf(f,"state=%d ticks=%llu vblanks=%llu phase=%llu\n",
        g->state,(unsigned long long)g->ticks,(unsigned long long)g->vblanks,
        (unsigned long long)(g->vblanks%60u));
    fprintf(f,"fault_pc=%06X fault_info=%08X last_pc=%06X irq_pc=%06X\n",
        g->cpu.fault_pc,g->cpu.fault_info,g->cpu.last_pc,g->irq_pc);
    fprintf(f,"host_stack_bounds_available=%u host_stack_capacity=%zu host_stack_min_free=%zu\n",
        !!g->r361_stack_high,(size_t)(g->r361_stack_high-g->r361_stack_low),g->r361_stack_min_free);
    if(g->cpu.fault_info==R361_STACK_FAULT)fprintf(f,"host_stack_reserve_reached=1 (controlled unwind, not a guest CPU fault)\n");
    fprintf(f,"indirect_transfers=%llu (recent attempted transfers, oldest first)\n",(unsigned long long)g->r362_dispatch_count);
    uint64_t first=g->r362_dispatch_count>16u?g->r362_dispatch_count-16u:0u;
    for(uint64_t i=first;i<g->r362_dispatch_count;i++){
        unsigned slot=(unsigned)(i&15u);
        fprintf(f,"indirect_site=%06X indirect_target=%06X\n",g->r362_dispatch_site[slot],g->r362_dispatch_target[slot]);
    }
    fprintf(f,"cpu_cycles=%lld steps=%llu sr=%04X\n",
        (long long)g->cpu.cycles,(unsigned long long)g->cpu.steps,SR_GET((ZTCpu *)&g->cpu));
    fprintf(f,"level_selector=%u input1=%02X input2=%02X unsupported_io=%llu last_io=%06X\n",
        g->ram[0x28FCu],g->pad_buttons[0],g->pad_buttons[1],
        (unsigned long long)g->io_unsupported,g->last_unsupported);
    fprintf(f,"player_x=%02X%02X player_y=%02X%02X facing=%02X%02X vertical=%02X%02X\n",
        g->ram[0x0DECu],g->ram[0x0DEDu],g->ram[0x0DEEu],g->ram[0x0DEFu],
        g->ram[0x0E04u],g->ram[0x0E05u],g->ram[0x0E1Au],g->ram[0x0E1Bu]);
    for(unsigned i=0;i<8;i++)fprintf(f,"D%u=%08X A%u=%08X\n",i,g->cpu.d[i],i,g->cpu.a[i]);
    fprintf(f,"stabilize=%d frame_cycles=%u observed_pass_cycles=%u\n",
        g->stability.enabled,g->stability.frame_cycles,g->stability.observed_cycles);
    fprintf(f,"modern_enabled=%d move=%d lateral=%d turn=%d jump=%d crouch=%d\n",
        g->modern_motion.enabled,(int)g->modern_motion.forward,
        (int)g->modern_motion.lateral,(int)g->modern_motion.turn,
        (int)g->modern_motion.jump,(int)g->modern_motion.crouch);
    fprintf(f,"boot_mode=%d in_gameplay=%d z80_program=%d z80_reset=%u z80_busreq=%u z80_pc=%04X "
        "z80_faults=%llu z80_fault_pc=%04X z80_fault_info=%X ym_writes=%llu psg_writes=%llu\n",
        g->boot_mode,zt_r164_in_gameplay(g),g->z80.program,g->z80_reset,g->z80_busreq,g->z80.pc,
        (unsigned long long)g->z80_faults,g->z80_fault_pc,g->z80_fault_info,
        (unsigned long long)g->audio.ym_writes,(unsigned long long)g->audio.psg_writes);
    const ZTInventoryFaultR322 *t=&g->r322_inventory_fault;
    if(t->stage){
        fprintf(f,"last_inventory_cycle stage=%u result=%d sync_result=%d direction=%d sp_before=%08X sp_after=%08X pc_before=%06X pc_after=%06X\n",t->stage,t->result,t->sync_result,t->direction,t->sp_before,t->sp_after,t->pc_before,t->pc_after);
        fprintf(f,"inventory_bank_before first=%u selected=%u reserved=%u active_mask=%02X\n",t->cursor_first,t->cursor_selected,t->reserved,t->active_mask);
        for(unsigned i=0;i<15;i++)fprintf(f,"slot[%u] kind=%u amount=%u status=%u\n",i,t->kind[i],t->amount[i],t->status[i]);
        fprintf(f,"inventory_mapping_before=");for(unsigned i=0;i<5;i++)fprintf(f," %u",t->mapping[i]);fputc('\n',f);
        fprintf(f,"inventory_native_before=");for(unsigned i=0;i<50;i++)fprintf(f,"%02X",t->before[i]);fputc('\n',f);
        fprintf(f,"inventory_native_original_return=");for(unsigned i=0;i<50;i++)fprintf(f,"%02X",t->original_return[i]);fputc('\n',f);
        fprintf(f,"inventory_native_after=");for(unsigned i=0;i<50;i++)fprintf(f,"%02X",t->after[i]);fputc('\n',f);
    }
    fprintf(f,"inventory_native_at_fault=");for(unsigned i=0;i<50;i++)fprintf(f,"%02X",g->ram[0x1036+i]);fputc('\n',f);
    return ferror(f)?-1:0;
}
int zt_r160_game_write_fault_report(const ZTR158Game *g,const char *path){
    if(!g||!path||g->state!=ZT_R158_FAULTED)return -1;
    FILE *f=fopen(path,"w");if(!f)return -1;
    int rc=zt_r321_game_fault_details(g,f);
    return fclose(f)==0&&rc==0?0:-1;
}

/* R164: true while the original main loop ($1442) is running: a loop head
 * was observed within the last 90 VBlanks (passes take 2..~30 VBlanks). */
int zt_r164_in_gameplay(const ZTR158Game *g) {
    return g && g->head_valid > 0 && g->vblanks - g->head_seen_vblank < 90u;
}

/* R319: filter only original player pain dispatches, not shared sound IDs.
 * Keep original D740/D760 register, SR and stack behavior. The scoped
 * flag gates just the local D79E audio call, never damage or link packets. */
#include "native_preferences_r319.h"
int zt_r319_preferences_set(ZTR158Game *g,int pain_on){
    if(!g||!g->thread_started)return -1;
    pthread_mutex_lock(&g->lock);
    if(g->state!=ZT_R158_AT_VBLANK){pthread_mutex_unlock(&g->lock);return -1;}
    g->r319_mute_player_pain=!pain_on;
    pthread_mutex_unlock(&g->lock);return 0;
}
void zt_r319_sound_site(ZTCpu *c,void (*original)(ZTCpu *),unsigned site){
    ZTR158Game *g=c->user;
    if(!g||c!=&g->cpu||!g->r319_mute_player_pain||c->in_irq||
       !g->r315_real_campaign||!zt_r319_is_player_pain(site,c->d[0]&255u,c->a[3])){
        original(c);return;
    }
    unsigned previous=g->r319_pain_scope;
    g->r319_pain_scope=1;original(c);g->r319_pain_scope=previous;
}
int zt_r319_pain_muted(ZTCpu *c){
    ZTR158Game *g=c->user;
    return g&&c==&g->cpu&&!c->in_irq&&g->r319_pain_scope&&(c->d[0]&255u)==27u;
}
