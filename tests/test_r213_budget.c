/* Host-only regression uses a deliberately nonterminating scratch renderer.
 * No ROM, original game instructions, or live gameplay are simulated here. */
#include "native_present_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[0x10000];
static unsigned calls, infinite;
int zt_r164_in_gameplay(const ZTR158Game *g){return g->head_valid>=2;}
void zt_r158_game_00B9A6(ZTCpu *c){
    calls++;
    if(infinite)for(;;){STEP(c,0xB9A6u,4);}
    memset(c->ram+0x3926,0x66,10240);
}
int main(void){
    ZTR158Game *g=calloc(1,sizeof *g);ZTR166ViewCache *cache=calloc(1,sizeof *cache);
    uint32_t *rgb=calloc(320*224,sizeof *rgb),*exact=calloc(320*224,sizeof *exact);
    assert(g&&cache&&rgb&&exact);g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;g->head_valid=2;
    g->vdp.reg[1]=0x40;g->vdp.reg[12]=1;g->vdp.reg[4]=7;g->vdp.reg[16]=1;
    ZTR158Pose p={0};
    assert(!zt_native_menu_vdp_frame(&g->vdp,exact,320,320,224));
    assert(!zt_r213_present_owned(g,&p,cache,rgb,320,320,224,0,NULL,NULL,1));
    assert(!cache->used&&!calls&&cache->scratch_budget_skips==1&&!memcmp(rgb,exact,320*224*4));
    /* Seed a valid cache, then intentionally change pose and time out.
     * Failed trace must not leave old validity or partly overwritten data. */
    assert(!zt_r213_present_owned(g,&p,cache,rgb,320,320,224,0,NULL,NULL,0));
    assert(cache->used&&cache->valid&&calls==1);
    p.x=1;infinite=1;uint64_t start=zt_r213_monotonic_ns();
    assert(!zt_r213_present_owned(g,&p,cache,rgb,320,320,224,0,NULL,NULL,start+2000000u));
    uint64_t elapsed=zt_r213_monotonic_ns()-start;
    assert(!cache->used&&!cache->valid&&calls==2&&cache->scratch_timeouts==1&&cache->scratch_failures==1);
    assert(cache->scratch_fault_pc==0xB9A6u&&cache->scratch_fault_info==0x2130u);
    assert(!memcmp(rgb,exact,320*224*4)&&g->cpu.steps==0&&g->cpu.fault==0);
    assert(!zt_r213_present_owned(g,&p,cache,rgb,320,320,224,0,NULL,NULL,zt_r213_monotonic_ns()+10000000u));
    assert(calls==2&&cache->scratch_budget_skips==2);
    g->vblanks=4;infinite=0;
    assert(!zt_r213_present_owned(g,&p,cache,rgb,320,320,224,0,NULL,NULL,zt_r213_monotonic_ns()+10000000u));
    assert(calls==3&&cache->used&&cache->valid);
    p.x=2;infinite=1;start=zt_r213_monotonic_ns();
    assert(!zt_r213_present_owned(g,&p,cache,rgb,320,320,224,1,NULL,NULL,start+2000000u));
    assert(!cache->used&&!cache->valid&&cache->scratch_timeouts==2&&calls==4);
    printf("PASS R213 scratch deadline, exact fallback, invalidated provenance and retry cooldown; untraced call incl compose %.3f ms\n",elapsed/1e6);
    free(g);free(cache);free(rgb);free(exact);
}
