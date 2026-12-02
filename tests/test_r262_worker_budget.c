#define _POSIX_C_SOURCE 200809L
#include "native_present_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdatomic.h>
static uint8_t rom[0x10000];
static atomic_uint delay_ms,spin;
int zt_r164_in_gameplay(const ZTR158Game *g){return g->head_valid>=2;}
static void delay(unsigned ms){struct timespec t={ms/1000u,(long)(ms%1000u)*1000000L};nanosleep(&t,NULL);}
void zt_r158_game_00B9A6(ZTCpu *c){
    delay(atomic_load(&delay_ms));
    /* Force a budget checkpoint after the scheduler-like pause. */
    if(atomic_load(&spin)!=2)for(unsigned i=0;i<8192;i++){STEP(c,0xB9A6u,4);}
    if(atomic_load(&spin)==1)for(;;){STEP(c,0xB9A6u,4);}
    memset(c->ram+0x3926,0x66,10240);
}
static void run(unsigned ms,int trace,int busy,int success){
    ZTR158Game *g=calloc(1,sizeof *g);ZTR166ViewCache *c=calloc(1,sizeof *c);
    assert(g&&c);g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;g->head_valid=2;
    g->capture_render=1;g->render_snapshot[0].valid=1;g->render_snapshot[0].serial=1;
    ZTR158Pose p={0};ZTR215Worker *w=zt_r215_worker_create();assert(w);
    atomic_store(&delay_ms,ms);atomic_store(&spin,(unsigned)busy);
    int ok=0;assert(!zt_r215_worker_poll(w,g,&p,trace,c));
    for(unsigned i=0;i<1500;i++){
        ok=zt_r215_worker_poll(w,g,&p,trace,c);
        if(ok||c->scratch_failures)break;
        delay(1);
    }
    printf("pause=%u ms trace=%d busy=%d success=%d timeouts=%llu elapsed=%.2f ms\n",ms,trace,busy,ok,(unsigned long long)c->scratch_timeouts,c->scratch_ns/1e6);fflush(stdout);
    assert(ok==success&&c->scratch_attempts==1);
    if(success){assert(c->valid&&c->raster[0]==0x66&&c->scratch_timeouts==0&&c->actor_valid==trace);}
    else{assert(!c->valid&&c->scratch_timeouts==1&&c->scratch_fault_info==0x2130u);}
    assert(g->cpu.steps==0&&g->cpu.fault==0&&g->render_snapshot[0].ram[0x3926]==0);
    zt_r215_worker_destroy(w);free(c);free(g);
}
int main(void){
    run(45,0,0,1); /* old untraced wall budget 25 ms */
    run(70,1,0,1); /* old traced wall budget 50 ms */
    run(120,0,0,0); /* hard wall ceiling */
    run(0,0,1,0); /* actual CPU work remains bounded */
    run(0,1,1,0); /* traced CPU work remains bounded */
    run(120,0,2,0); /* short job finishing between checkpoints */
    puts("PASS R262 scheduler-delay tolerance, hard wall cap, CPU budget and private RAM isolation");
}
