/* R199: preserve the scheduled frame phase across 68000 instruction overshoot. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static uint8_t rom[0x100000],ram[65536];
static ZTR158Game *setup(unsigned mask, unsigned sound){
    ZTR158Game *g=calloc(1,sizeof *g);assert(g);
    ZTNativeMenuVDP *v=calloc(1,sizeof *v);assert(v);
    zt_native_menu_vdp_reset(v);
    assert(!zt_r158_game_init(g,rom,sizeof rom,ram,v,0xfff000u));free(v);
    g->cpu.imask=mask;
    zt_r158_io_write(&g->cpu,0xc00004u,0x8144u,2u);
    if(!sound){zt_audio_shutdown(&g->audio);g->audio_ready=0;}
    return g;
}
static void dispose(ZTR158Game *g){
    if(g->audio_ready)zt_audio_shutdown(&g->audio);
    if(g->z80_trace)fclose(g->z80_trace);
    pthread_cond_destroy(&g->cond);pthread_mutex_destroy(&g->lock);free(g);
}
static void step(ZTR158Game *g,int64_t n){ZTCpu *c=&g->cpu;STEP(c,0x1234u,n);}
static void phase(unsigned mask,unsigned sound){
    ZTR158Game *g=setup(mask,sound);
    const int64_t frame=ZT_R158_NTSC_FRAME_CYCLES;
    for(int i=1;i<=12;i++){
        int64_t target=i*frame+17;
        while(g->cpu.cycles<target){
            int64_t n=target-g->cpu.cycles;
            if(n>113)n=113;
            if(g->cpu.cycles< i*frame && g->cpu.cycles+n>=i*frame)n=target-g->cpu.cycles;
            step(g,n);
        }
        assert(g->vblanks==(unsigned)i);
        assert(g->frame_start_cycles==i*frame);
        if(sound){
            assert(g->audio_frame_mclk==i*ZT_R164_FRAME_MCLK);
            assert(g->z80.int_until==g->audio_frame_mclk/15+228);
            assert(zt_r164_now_mclk(g)==i*ZT_R164_FRAME_MCLK+17*ZT_R164_FRAME_MCLK/frame);
        } else {
            assert(zt_r164_now_mclk(g)==17*ZT_R164_FRAME_MCLK/frame);
        }
        assert(!g->cpu.fault);
    }
    dispose(g);
}
static void jump(unsigned mask){
    ZTR158Game *g=setup(mask,1);
    step(g,3*ZT_R158_NTSC_FRAME_CYCLES+23);
    assert(g->vblanks==3 && g->frame_start_cycles==3*ZT_R158_NTSC_FRAME_CYCLES);
    assert(g->audio_frame_mclk==3*ZT_R164_FRAME_MCLK);
    assert(g->dma_vblank_deferred==(mask>=6));
    dispose(g);
}
static void boost(void){
    ZTR158Game *g=setup(7,1);
    const int64_t frame=ZT_R158_NTSC_FRAME_CYCLES;
    zt_r161_frame_set(&g->stability,1);
    g->stability.frame_cycles=2u*frame;
    step(g,frame+17);
    assert(g->frame_start_cycles==frame && g->frame_interval_cycles==2u*frame);
    assert(g->audio_frame_mclk==ZT_R164_FRAME_MCLK);
    assert(zt_r164_now_mclk(g)==ZT_R164_FRAME_MCLK+17*ZT_R164_FRAME_MCLK/(2*frame));
    step(g,2*frame);
    assert(g->vblanks==2 && g->frame_start_cycles==3*frame);
    assert(g->audio_frame_mclk==2*ZT_R164_FRAME_MCLK);
    dispose(g);
}
static void fifo_no_audio(void){
    ZTR158Game *g=setup(5,0);
    const int64_t frame=ZT_R158_NTSC_FRAME_CYCLES;
    step(g,frame+17);
    /* A CPU write at the actual post-boundary clock must reserve slots
     * no earlier than that time, even without an initialized sound chip. */
    zt_r158_io_write(&g->cpu,0xc00004u,0x6000u,2u);
    zt_r158_io_write(&g->cpu,0xc00004u,0u,2u);
    zt_r158_io_write(&g->cpu,0xc00000u,0x1234u,2u);
    uint64_t now=ZT_R164_FRAME_MCLK+17*ZT_R164_FRAME_MCLK/frame;
    assert(g->vdp.fifo_count==1 && g->vdp.fifo_ready[g->vdp.fifo_head]>now);
    step(g,500);
    assert(!g->vdp.fifo_count && g->vdp.vram[0x2000u]==0x12u && g->vdp.vram[0x2001u]==0x34u);
    dispose(g);
}
int main(void){phase(5,1);phase(7,1);phase(5,0);phase(7,0);jump(5);jump(7);boost();fifo_no_audio();puts("PASS R199 frame phase: masked/unmasked, audio on/off, multi-frame overshoot");return 0;}
