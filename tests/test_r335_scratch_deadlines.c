#define _POSIX_C_SOURCE 200809L
#include "native_present_r158.h"
#include <assert.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
/* A synthetic original-renderer substitute. Tests the real production worker,
 * not the game's real raster cost. No CPU or VDP game routines are changed. */
static uint8_t rom[0x10000];
static atomic_uint mode,started;
int zt_r164_in_gameplay(const ZTR158Game *g){return g->head_valid>=2;}
static void sleep_ns(long ns){struct timespec t={0,ns};while(nanosleep(&t,&t)!=0){} }
void zt_r158_game_00B9A6(ZTCpu *c){
    atomic_fetch_add(&started,1);
    unsigned m=atomic_load(&mode);
    if(m==1)for(;;){STEP(c,0xB9A6u,4);}
    /* A short routine that finishes after its wall ceiling without ever
     * reaching the periodic instruction deadline check. */
    if(m==2)sleep_ns(130000000);
    memset(c->ram+0x3926,c->ram[0x1234],10240);
}
static int wait_result(ZTR215Worker*w,ZTR158Game*g,ZTR158Pose*p,ZTR166ViewCache*c,int trace){
    for(unsigned i=0;i<3000;i++){
        int valid=zt_r215_worker_poll(w,g,p,trace,c);
        if(c->scratch_attempts)return valid;
        sleep_ns(1000000);
    }
    assert(!"worker result timeout");return 0;
}
int main(void){
    for(int trace=0;trace<=1;trace++)for(unsigned m=1;m<=2;m++){
        ZTR158Game*g=calloc(1,sizeof *g);ZTR166ViewCache*c=calloc(1,sizeof *c);
        uint32_t *rgb=calloc(320*224,sizeof *rgb);assert(g&&c&&rgb);
        g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;g->head_valid=2;g->capture_render=1;
        g->render_snapshot[0].valid=1;g->render_snapshot[0].serial=1;
        g->render_snapshot[0].ram[0x1234]=0x66;g->render_snapshot[0].ram[3]=2;
        g->vdp.reg[1]=0x40;g->vdp.reg[12]=1;g->vdp.reg[4]=7;g->vdp.reg[16]=1;
        ZTR215Worker*w=zt_r215_worker_create();assert(w);ZTR158Pose p={0};
        atomic_store(&started,0);atomic_store(&mode,m);
        assert(!zt_r215_worker_poll(w,g,&p,trace,c));
        assert(!wait_result(w,g,&p,c,trace));
        assert(c->scratch_attempts==1&&c->scratch_failures==1&&c->scratch_timeouts==1);
        assert(c->scratch_fault_info==0x2130&& !c->valid);
        assert(!zt_r213_present_owned(g,NULL,c,rgb,320,320,224,0,NULL,NULL,1)&&!c->used);
        for(unsigned i=0;i<20;i++)assert(!zt_r215_worker_poll(w,g,&p,trace,c));
        assert(atomic_load(&started)==1);
        printf("PASS trace=%d deadline=%s fault=%04x steps=%llu elapsed_ms=%.3f native fallback, cooldown\n",trace,m==1?"CPU/periodic":"wall/final",c->scratch_fault_info,(unsigned long long)c->scratch_steps,c->scratch_ns/1e6);
        /* At the retry boundary, the same scene recovers; source data was
         * never mutated by the timed-out private renderer. */
        assert(g->render_snapshot[0].ram[3]==2&&g->render_snapshot[0].ram[0x1234]==0x66);
        atomic_store(&mode,0);g->vblanks+=4;
        int ok=0;for(unsigned i=0;i<3000&&!ok;i++){ok=zt_r215_worker_poll(w,g,&p,trace,c);if(!ok)sleep_ns(1000000);}
        assert(ok&&c->valid&&c->raster[0]==0x66&&c->scratch_attempts==2&&c->scratch_timeouts==1);
        assert(atomic_load(&started)==2);
        puts("PASS recovery: valid raster, prior timeout count retained, live snapshot unchanged");
        zt_r215_worker_destroy(w);free(g);free(c);free(rgb);
    }
    return 0;
}
