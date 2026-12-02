/* R201: host handoffs must observe internal DMA as it progresses during a
 * FIFO-full CPU wait, rather than seeing the future final memory image. */
#include "native_game_r158.h"
#include "native_present_r158.h"
#include <string.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static uint8_t rom[0x100000], ram[65536];
static void wr(ZTR158Game*g,unsigned v){zt_r158_io_write(&g->cpu,0xc00004,v,2);}
static void dat(ZTR158Game*g,unsigned v){zt_r158_io_write(&g->cpu,0xc00000,v,2);}
static void *worker(void *p){
    ZTR158Game*g=p;
    dat(g,0x6666);
    pthread_mutex_lock(&g->lock);
    g->state=g->cpu.fault?ZT_R158_FAULTED:ZT_R158_RETURNED;
    pthread_cond_broadcast(&g->cond); pthread_mutex_unlock(&g->lock);
    return NULL;
}
static void test(unsigned copy,unsigned boost,unsigned audio){
    ZTR158Game*g=calloc(1,sizeof *g); ZTNativeMenuVDP*v=calloc(1,sizeof*v); assert(g&&v);
    zt_native_menu_vdp_reset(v);assert(!zt_r158_game_init(g,rom,sizeof rom,ram,v,0xfff000));free(v);
    if(!audio && g->audio_ready){zt_audio_shutdown(&g->audio);g->audio_ready=0;}
    /* Unmasked CPU: it still must not execute original instructions mid-wait. */
    g->cpu.imask=5;
    wr(g,0x8174);wr(g,0x8f02);wr(g,0x9300);wr(g,0x9400);wr(g,copy?0x97c0:0x9780);
    g->cpu.cycles=ZT_R158_NTSC_FRAME_CYCLES-100;
    wr(g,0x4000);wr(g,copy?0x00c0:0x0080);
    if(!copy)dat(g,0x1234);
    wr(g,0x4000);wr(g,0);
    for(int i=0;i<4;i++)dat(g,0x5555);
    assert(g->vdp.fifo_count==4 && g->vblanks==0);
    const uint64_t release=g->vdp.fifo_ready[g->vdp.fifo_head];
    const uint64_t now=(uint64_t)zt_r164_now_mclk(g);
    const unsigned stalls=g->vdp.fifo_stalls;
    const uint64_t stalled=g->vdp.fifo_stall_mclk;
    assert(release>3u*ZT_R164_FRAME_MCLK && release>now);
    if(boost){zt_r161_frame_set(&g->stability,1);g->stability.frame_cycles=2u*ZT_R158_NTSC_FRAME_CYCLES;}
    g->thread_started=1;g->state=ZT_R158_RUNNING;
    assert(!pthread_create(&g->thread,NULL,worker,g));
    pthread_mutex_lock(&g->lock);while(g->state==ZT_R158_RUNNING)pthread_cond_wait(&g->cond,&g->lock);pthread_mutex_unlock(&g->lock);
    uint64_t frames=0;unsigned prev=65536u;
    while(g->state==ZT_R158_AT_VBLANK){
        ++frames;
        unsigned remaining=copy?g->vdp.dma_copy_remaining:g->vdp.dma_fill_remaining;
        assert(g->vblanks==frames && g->cpu.steps==0 && !g->cpu.in_irq);
        assert((copy?g->vdp.dma_copy_active:g->vdp.dma_fill_active) && remaining>0);
        assert(remaining<prev);prev=remaining;
        assert(g->vdp.fifo_count==4 && g->vdp.vram[0]!=0x55);
        (void)zt_r158_game_vblank(g,0,0);
    }
    assert(!pthread_join(g->thread,NULL));g->thread_started=0;
    assert(g->state==ZT_R158_RETURNED && !g->cpu.fault && g->cpu.steps==0);
    assert(frames==release/ZT_R164_FRAME_MCLK && frames==g->vblanks);
    assert(g->dma_vblank_deferred && g->vdp.vint_occurred);
    assert(g->vdp.fifo_stalls==stalls+1 && g->vdp.fifo_stall_mclk==stalled+release-now);
    assert(g->vdp.fifo_count==4 && g->vdp.vram[0]==0x55);
    uint64_t end=(uint64_t)zt_r164_now_mclk(g)+(audio?0:g->vblanks*ZT_R164_FRAME_MCLK);
    assert(end>=release && end<release+8);
    if(boost)assert(g->frame_interval_cycles==2u*ZT_R158_NTSC_FRAME_CYCLES);
    if(g->r218_profile){
        /* Synthetic worker starts directly in DATA write (not game_thread),
         * so its first handoff establishes the CPU-time baseline. */
        assert(g->r218_handoffs==frames-1 && g->r218_cpu_ns>0);
        assert(g->r218_raster_calls>0 && g->r218_raster_ns>0);
        assert(g->r218_wait_calls>0 && g->r218_wait_ns>0);
        assert(g->r218_audio_calls==(audio?frames:0u));
        printf("PASS R218 game-thread profiler %s: frames=%llu CPU=%.3f ms scan=%.3f ms audio=%.3f ms wait inclusive=%.3f ms\n",
               copy?"copy":"fill",(unsigned long long)frames,g->r218_cpu_ns/1e6,
               g->r218_raster_ns/1e6,g->r218_audio_ns/1e6,g->r218_wait_ns/1e6);
    }
    if(g->audio_ready)zt_audio_shutdown(&g->audio);
    pthread_cond_destroy(&g->cond);pthread_mutex_destroy(&g->lock);free(g);
}
static void test_present(void){
    ZTR158Game *g=calloc(1,sizeof(*g)); assert(g);
    ZTR166ViewCache cache={0}; ZTR158Pose pose={0};
    uint32_t expected[8*8], output[8*8];
    zt_native_menu_vdp_reset(&g->vdp);
    g->head_valid=2;
    g->vdp.reg[1]=0x40;g->vdp.reg[2]=0x30;g->vdp.reg[4]=7;
    g->vdp.reg[5]=0x54;g->vdp.reg[13]=0x2f;g->vdp.reg[12]=1;g->vdp.reg[16]=1;
    g->vdp.vram[0xc001]=1;g->vdp.cram[3]=0x0e;g->vdp.cram[5]=0xe0;
    memset(g->vdp.vram+32,0x11,32);
    memcpy(g->head_ram+0x3926,g->vdp.vram+0x20,10240);
    cache.valid=1;memset(cache.raster,0x22,32);
    assert(!zt_native_menu_vdp_frame(&g->vdp,expected,8,8,8));
    assert(!zt_r166_present_cached(g,&pose,&cache,output,8,8,8));
    assert(memcmp(expected,output,sizeof output)!=0);
    g->vdp.dma_fill_active=1;
    assert(!zt_r166_present_cached(g,&pose,&cache,output,8,8,8));
    assert(!memcmp(expected,output,sizeof output));
    g->vdp.dma_fill_active=0;g->vdp.dma_copy_active=1;
    assert(!zt_r166_present_cached(g,&pose,&cache,output,8,8,8));
    assert(!memcmp(expected,output,sizeof output));
    free(g);
}
static void test_pass_accounting(void){
    ZTR158Game *g=calloc(1,sizeof *g);assert(g);
    g->cpu.user=g;g->cpu.ram=g->ram;
    zt_r164_loop_head(&g->cpu);
    g->cpu.cycles=440000;g->cpu.steps=21000;g->r213_bus_wait_cycles=70000;g->vblanks=3;
    zt_r164_loop_head(&g->cpu);
    assert(g->r219_pass_cycles==440000&&g->r219_pass_steps==21000&&g->r219_pass_wait==70000);
    assert(!g->stability.enabled&&!g->stability.observed_cycles);
    g->cpu.cycles+=330000;g->cpu.steps+=15000;g->r213_bus_wait_cycles+=20000;g->vblanks+=2;
    zt_r164_loop_head(&g->cpu);
    assert(g->r219_pass_cycles==330000&&g->r219_pass_steps==15000&&g->r219_pass_wait==20000);
    puts("PASS R219 original pass accounting independent of stabilizer");free(g);
}
int main(void){test_pass_accounting();test_present();test(0,0,1);test(0,1,0);test(1,0,1);test(1,1,0);puts("PASS R201 FIFO-full internal Fill/Copy waits: progressive frames, deferred IRQ, audio-off, changing frame budget and presentation guard");return 0;}
