#define _POSIX_C_SOURCE 200809L
#include "native_present_r158.h"
#include <assert.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static uint8_t rom[0x10000];
static atomic_uint started,mode,finished,release;
int zt_r164_in_gameplay(const ZTR158Game *g){return g->head_valid>=2;}
/* Deliberately expensive renderer, still observes original STEP deadline. */
void zt_r158_game_00B9A6(ZTCpu *c){
    atomic_fetch_add(&started,1);
    unsigned m=atomic_load(&mode);
    if(m==1){struct timespec t={0,30000000};nanosleep(&t,NULL);for(;;){STEP(c,0xB9A6u,4);}}
    if(m==2){struct timespec t={0,1000000};while(!atomic_load(&release))nanosleep(&t,NULL); }
    /* Real $CD00/$CD04 waits for the original VBlank raster-buffer
     * semaphore. A private scratch copy must not inherit this lock. */
    while(RD16(c,0xff0002u)){STEP(c,0xCD00u,12);STEP(c,0xCD04u,10);}
    memset(c->ram+0x3926,c->ram[0x1234],10240);
    atomic_fetch_add(&finished,1);
}
static void sleep_ms(void){struct timespec t={0,1000000};nanosleep(&t,NULL);}
static void wait_started(unsigned n){for(unsigned i=0;i<1000&&atomic_load(&started)<n;i++)sleep_ms();assert(atomic_load(&started)>=n);}
static int poll_until(ZTR215Worker *w,ZTR158Game *g,ZTR158Pose *p,ZTR166ViewCache *c,int want){
    for(unsigned i=0;i<1000;i++){
        int ok=zt_r215_worker_poll(w,g,p,0,c);
        if((want&&ok)||(!want&&c->scratch_timeouts))return ok;
        sleep_ms();
    }fprintf(stderr,"want=%d started=%u finished=%u attempts=%llu failures=%llu timeouts=%llu info=%x\n",want,atomic_load(&started),atomic_load(&finished),(unsigned long long)c->scratch_attempts,(unsigned long long)c->scratch_failures,(unsigned long long)c->scratch_timeouts,c->scratch_fault_info);assert(0);return 0;
}
int main(void){
    ZTR158Game *g=calloc(1,sizeof *g);ZTR166ViewCache *c=calloc(1,sizeof *c);
    uint32_t *rgb=calloc(320*224,sizeof *rgb);assert(g&&c&&rgb);
    g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;g->head_valid=2;g->capture_render=1;
    g->render_snapshot[0].valid=1;g->render_snapshot[0].serial=1;g->render_snapshot[0].ram[0x1234]=0x66;g->render_snapshot[0].ram[3]=2;
    g->vdp.reg[1]=0x40;g->vdp.reg[12]=1;g->vdp.reg[4]=7;g->vdp.reg[16]=1;
    ZTR158Pose p={0};ZTR215Worker *w=zt_r215_worker_create();assert(w);
    atomic_store(&mode,2);
    assert(!zt_r215_worker_poll(w,g,&p,0,c));wait_started(1);
    /* Worker must not see live RAM mutation after submission. */
    g->render_snapshot[0].ram[0x1234]=0x77;
    uint64_t start=zt_r213_monotonic_ns();
    assert(!zt_r215_worker_poll(w,g,&p,0,c));
    uint64_t poll_ns=zt_r213_monotonic_ns()-start;
    atomic_store(&release,1);
    assert(poll_until(w,g,&p,c,1)&&c->raster[0]==0x66);
    assert(!zt_r213_present_owned(g,&c->pose,c,rgb,320,320,224,0,NULL,NULL,1)&&c->used);
    assert(atomic_load(&started)==1&&g->render_snapshot[0].ram[0x1234]==0x77);
    assert(g->render_snapshot[0].ram[3]==2);
    puts("PASS R232 private DMA raster semaphore released; captured live RAM unchanged");
    /* Changing the scene must never reuse the previous result. */
    g->render_snapshot[0].serial=2;atomic_store(&mode,1);
    assert(!zt_r215_worker_poll(w,g,&p,0,c));wait_started(2);
    /* While trace runs, exact presentation is available without waiting. */
    assert(!zt_r213_present_owned(g,NULL,c,rgb,320,320,224,0,NULL,NULL,1)&&!c->used);
    assert(!poll_until(w,g,&p,c,0));assert(c->scratch_timeouts==1);
    for(unsigned i=0;i<20;i++)assert(!zt_r215_worker_poll(w,g,&p,0,c));
    assert(atomic_load(&started)==2);
    g->vblanks+=4;atomic_store(&mode,0);
    assert(poll_until(w,g,&p,c,1)&&c->raster[0]==0x77&&c->head_tick==2);
    /* DMA-active scene rejected even when the cached raster matches. */
    g->vdp.dma_copy_active=1;assert(!zt_r215_worker_poll(w,g,&p,0,c));g->vdp.dma_copy_active=0;
    /* Reject a completed job whose scene changed while it was running. */
    unsigned jobs=atomic_load(&started);
    atomic_store(&release,0);atomic_store(&mode,2);
    g->cadence_generation++;assert(!zt_r215_worker_poll(w,g,&p,0,c));wait_started(jobs+1);
    g->render_snapshot[0].serial=3;g->render_snapshot[0].ram[0x1234]=0x88;
    assert(!zt_r215_worker_poll(w,g,&p,0,c));
    atomic_store(&release,1);atomic_store(&mode,0);
    assert(poll_until(w,g,&p,c,1)&&c->head_tick==3&&c->raster[0]==0x88);
    /* Trace requirement changes must never accept a non-traced result. */
    assert(!zt_r215_worker_poll(w,g,&p,1,c));
    zt_r215_worker_destroy(w);
    /* R220 GUI policy accepts a complete recent raster across a scene
     * change, while the legacy strict test above remains unchanged. */
    memset(c,0,sizeof *c);w=zt_r215_worker_create();assert(w);
    jobs=atomic_load(&started);atomic_store(&release,0);atomic_store(&mode,2);
    p.x=10;g->render_snapshot[0].cadence_generation=g->cadence_generation;g->render_snapshot[0].serial=10;g->render_snapshot[0].ram[0x1234]=0x44;
    assert(!zt_r220_worker_poll(w,g,&p,0,c));wait_started(jobs+1);
    g->vblanks++;g->render_snapshot[0].serial=11;g->render_snapshot[0].ram[0x1234]=0x55;p.x=20;
    assert(!zt_r220_worker_poll(w,g,&p,0,c));atomic_store(&mode,0);atomic_store(&release,1);
    int late=0;for(unsigned i=0;i<1000;i++){
        if(zt_r220_worker_poll(w,g,&p,0,c)){late=c->r220_late;break;}
        sleep_ms();
    }
    assert(late&&c->head_tick==10&&c->raster[0]==0x44);
    assert(!zt_r213_present_owned(g,&c->pose,c,rgb,320,320,224,0,NULL,NULL,1)&&c->used);
    /* Second completed pose replaces the first without a native frame. */
    for(unsigned i=0;i<1000&&c->head_tick!=11;i++){
        assert(zt_r220_worker_poll(w,g,&p,0,c));sleep_ms();
    }
    assert(c->head_tick==11&&c->raster[0]==0x55&&!c->r220_late);
    /* Same native scene can have a different interpolated camera. A
     * discontinuity must not keep the old pose, and old changed poses expire. */
    atomic_store(&mode,2);atomic_store(&release,0);
    ZTR158Pose jump=p;jump.x+=1024;
    assert(!zt_r220_worker_poll(w,g,&jump,0,c));
    atomic_store(&release,1);atomic_store(&mode,0);
    zt_r215_worker_destroy(w);
    memset(c,0,sizeof *c);w=zt_r215_worker_create();assert(w);
    for(unsigned i=0;i<1000&&!zt_r220_worker_poll(w,g,&p,0,c);i++)sleep_ms();
    assert(c->valid&&c->pose.x==p.x);
    g->vblanks+=7;
    assert(zt_r220_worker_poll(w,g,&p,0,c)); /* stationary exact cache */
    assert(c->r220_origin==g->vblanks);
    atomic_store(&mode,2);atomic_store(&release,0);
    jobs=atomic_load(&started);
    jump=p;jump.x++;
    assert(zt_r220_worker_poll(w,g,&jump,0,c)&&c->pose.x==p.x); /* bounded handoff */
    wait_started(jobs+1);
    g->vblanks+=7;
    assert(!zt_r220_worker_poll(w,g,&jump,0,c)); /* truly aged changed pose */
    atomic_store(&release,1);atomic_store(&mode,0);
    puts("PASS R228 exact stationary pose revalidated, movement handoff retained, genuinely expired/discontinuous pose rejected");
    g->render_snapshot[0].serial=12;g->vblanks+=7;p.x=22;
    assert(!zt_r220_worker_poll(w,g,&p,0,c));
    zt_r215_worker_destroy(w);
    /* With a positively identified playfield, completed renderer inputs are
     * usable even if live VRAM is not byte-identical to that snapshot. */
    g->vdp.reg[1]=0x40;g->vdp.reg[4]=7;g->vdp.reg[12]=1;g->vdp.reg[16]=1;g->vdp.reg[13]=0x3e;
    for(unsigned j=0;j<10;j++)for(unsigned i=0;i<32;i++){
        unsigned a=57344+2*((5+j)*64+4+i),t=1+i*10+j;
        g->vdp.vram[a]=t>>8;g->vdp.vram[a+1]=t;
    }
    g->render_snapshot[0].vblank=g->vblanks;g->render_snapshot[0].cadence_generation=g->cadence_generation;
    g->cadence_generation++;assert(!zt_r220_source_snapshot(g));
    g->render_snapshot[0].cadence_generation=g->cadence_generation;
    assert(zt_r220_source_snapshot(g));
    g->vdp.vram[0x20]=1;assert(!zt_r208_view_matches(g));assert(zt_r220_source_snapshot(g));
    memset(c,0,sizeof *c);w=zt_r215_worker_create();assert(w);
    for(unsigned i=0;i<1000&&!zt_r220_worker_poll(w,g,&p,0,c);i++)sleep_ms();
    assert(c->valid&&c->r220_independent&&c->head_tick==12);
    assert(!zt_r213_present_owned(g,&c->pose,c,rgb,320,320,224,0,NULL,NULL,1)&&c->used);
    /* R228: a complete private raster remains usable during ordinary
     * playfield DMA; the live VRAM must not be changed by composition. */
    g->vdp.dma_copy_active=1;
    g->vblanks+=12; /* original passes may take substantially >6 VBlanks */
    assert(zt_r220_source_snapshot(g)==&g->render_snapshot[0]);
    assert(zt_r220_worker_poll(w,g,&p,0,c));
    assert(!zt_r213_present_owned(g,&c->pose,c,rgb,320,320,224,0,NULL,NULL,1)&&c->used);
    assert(g->vdp.vram[0x20]==1&&g->vdp.dma_copy_active);
    assert(!zt_r215_worker_poll(w,g,&p,0,c)); /* strict legacy path unchanged */
    g->vdp.dma_copy_active=0;
    puts("PASS R228 private raster survives ordinary DMA and a 12-VBlank original pass; live VRAM unchanged");
    g->vdp.vram[57344+2*(5*64+4)]=0xff;assert(!zt_r220_source_snapshot(g));
    assert(!zt_r220_worker_poll(w,g,&p,0,c));zt_r215_worker_destroy(w);
    puts("PASS R220 independent snapshot during raster mismatch; original display layout and legacy DMA guards");
    puts("PASS R220 moving scene accepts a bounded complete scratch raster, composes it, advances pose and rejects expired frame");
    printf("PASS R215 async snapshot isolation, cache-only compose, timeout/cooldown, DMA/generation/stale result rejection, shutdown; busy poll %.3f ms\n",poll_ns/1e6);
    free(g);free(c);free(rgb);
}
