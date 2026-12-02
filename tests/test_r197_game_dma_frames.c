/* R197: external DMA clocks physical VBlank(s) without executing 68K code. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t rom[0x100000], ram[65536];
static void regw(ZTR158Game *g, unsigned reg, unsigned val) {
    zt_r158_io_write(&g->cpu, 0xC00004u, 0x8000u | (reg << 8u) | val, 2u);
}
static void dma(ZTR158Game *g, unsigned n) {
    regw(g,19,n&255u); regw(g,20,n>>8u);
    regw(g,21,0u); regw(g,22,0x80u); regw(g,23,0x7Fu);
    zt_r158_io_write(&g->cpu,0xC00004u,0x4000u,2u);
    zt_r158_io_write(&g->cpu,0xC00004u,0x0080u,2u);
}
static ZTR158Game *setup(unsigned enabled) {
    ZTR158Game *g=calloc(1,sizeof(*g)); assert(g);
    ZTNativeMenuVDP *v=calloc(1,sizeof(*v)); assert(v);
    zt_native_menu_vdp_reset(v);
    assert(!zt_r158_game_init(g,rom,sizeof(rom),ram,v,0xFFF000u));
    free(v);
    g->cpu.imask=7u;
    regw(g,1,0x54u | (enabled ? 0x20u : 0u));
    regw(g,12,2u); /* field toggles let us observe hardware VBlank events */
    regw(g,15,2u);
    return g;
}
static void dispose(ZTR158Game *g) {
    if(g->audio_ready) zt_audio_shutdown(&g->audio);
    if(g->z80_trace) fclose(g->z80_trace);
    pthread_cond_destroy(&g->cond); pthread_mutex_destroy(&g->lock);
    free(g);
}
static void verify_long(ZTR158Game *g, unsigned boosted) {
    uint64_t end=g->vdp.dma_68k_end;
    uint64_t frames=end/ZT_R164_FRAME_MCLK;
    assert(frames>=2u);
    assert(g->vblanks==frames && g->dma_vblank_deferred);
    assert(g->vdp.odd_field==(frames&1u) && g->vdp.vint_occurred);
    assert(g->audio_frame_mclk==(int64_t)(frames*ZT_R164_FRAME_MCLK));
    assert(g->z80.int_until==g->audio_frame_mclk/15+228);
    assert(g->vdp.dma_words_68k==65536u && !g->vdp.dma_68k_active);
    assert(g->cpu.steps==0u && !g->cpu.fault && !g->cpu.in_irq);
    assert(g->cpu.irq_at==ZT_R158_NTSC_FRAME_CYCLES);
    assert(zt_r164_now_mclk(g)>=(int64_t)end);
    assert(zt_r164_now_mclk(g)<(int64_t)end+8);
    if(boosted) assert(g->frame_interval_cycles==2u*ZT_R158_NTSC_FRAME_CYCLES);
}
static void test_masked(unsigned boosted) {
    ZTR158Game *g=setup(0u);
    dma(g,3u);
    assert(g->vblanks==0u && !g->dma_vblank_deferred);
    /* Use a fresh DMA word counter for the long transfer. */
    g->vdp.dma_words_68k=0u;
    g->cpu.cycles=ZT_R158_NTSC_FRAME_CYCLES-32;
    if(boosted) {
        zt_r161_frame_set(&g->stability,1);
        g->stability.frame_cycles=2u*ZT_R158_NTSC_FRAME_CYCLES;
    }
    dma(g,0u); /* register zero = 65536 words */
    verify_long(g,boosted);
    uint64_t count=g->vblanks;
    zt_cpu_poll_irq(&g->cpu); /* masked: no acknowledge or handler */
    assert(g->vblanks==count && g->dma_vblank_deferred);
    /* Another hardware frame while the interrupt is still masked. */
    g->cpu.cycles=g->frame_start_cycles+g->frame_interval_cycles;
    g->cpu.raster_hook(&g->cpu);
    assert(g->vblanks==count+1u && g->dma_vblank_deferred);
    g->cpu.imask=5u;
    zt_cpu_poll_irq(&g->cpu); /* VINT disabled; no duplicate hardware event */
    assert(g->vblanks==count+1u && !g->dma_vblank_deferred);
    assert(g->cpu.irq_at>g->cpu.cycles && g->vdp.vint_occurred);
    dispose(g);
}
static void test_ack(void) {
    ZTR158Game *g=setup(1u);
    g->cpu.cycles=ZT_R158_NTSC_FRAME_CYCLES-32;
    dma(g,0u);
    verify_long(g,0u);
    uint64_t count=g->vblanks;
    uint32_t sp=g->cpu.a[7];
    g->cpu.imask=5u;
    /* Deliberately abort at the first original handler STEP. This tests
     * exception entry/acknowledge without pretending a fake ROM runs. */
    g->cpu.step_limit=0u;
    zt_cpu_poll_irq(&g->cpu);
    assert(g->cpu.fault && !g->cpu.in_irq);
    assert(g->cpu.a[7]==sp-6u && !g->vdp.vint_occurred);
    assert(g->vblanks==count && !g->dma_vblank_deferred);
    assert(g->cpu.irq_at>g->cpu.cycles);
    dispose(g);
}
static void *worker(void *p) {
    ZTR158Game *g=p;
    dma(g,0u);
    pthread_mutex_lock(&g->lock);
    g->state=g->cpu.fault?ZT_R158_FAULTED:ZT_R158_RETURNED;
    pthread_cond_broadcast(&g->cond);
    pthread_mutex_unlock(&g->lock);
    return NULL;
}
static void test_handoff(unsigned inside_isr) {
    ZTR158Game *g=setup(1u);
    if(inside_isr) {
        /* Simulate an already entered original ISR with its frame not
         * yet delivered. The DMA must not reenter the handler or lose
         * the already-counted host frame. */
        g->vblanks=1u;
        g->vblank_handoff_pending=1u;
        g->cpu.in_irq=1u;
        g->cpu.imask=6u;
    }
    g->cpu.cycles=ZT_R158_NTSC_FRAME_CYCLES-32;
    g->state=ZT_R158_RUNNING; g->thread_started=1;
    assert(!pthread_create(&g->thread,NULL,worker,g));
    pthread_mutex_lock(&g->lock);
    while(g->state==ZT_R158_RUNNING) pthread_cond_wait(&g->cond,&g->lock);
    pthread_mutex_unlock(&g->lock);
    unsigned delivered=0;
    uint32_t previous=0;
    while(g->state==ZT_R158_AT_VBLANK) {
        ++delivered;
        assert(g->vblanks==delivered);
        assert(g->vdp.dma_68k_active && g->vdp.dma_words_68k>=previous);
        previous=g->vdp.dma_words_68k;
        assert(g->cpu.steps==0u);
        (void)zt_r158_game_vblank(g,0u,0u);
    }
    assert(g->state==ZT_R158_RETURNED && delivered==g->vblanks);
    assert(delivered>=2u && !g->vblank_handoff_pending);
    assert(g->vdp.dma_words_68k==65536u);
    assert(!pthread_join(g->thread,NULL)); g->thread_started=0;
    dispose(g);
}
int main(void) {
    test_masked(0); test_masked(1); test_ack();
    test_handoff(0); test_handoff(1);
    puts("PASS R197 multi-frame DMA: VDP/Z80 clock, masked/deferred IRQ, host frame handoff, boost");
    return 0;
}
