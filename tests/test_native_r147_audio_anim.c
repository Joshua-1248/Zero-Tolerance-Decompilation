#include "native_original_sound_r147.h"
#include "native_original_menu_anim_r147.h"
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
    uint8_t *rom;
    uint8_t ram[65536];
    ZTNativeMenuVDP vdp;
    unsigned tick;
} Test;
static uint8_t rd8(void *c,uint32_t a){
    Test*t=c;a&=0xffffffu;
    if(a<0x200000u)return t->rom[a];
    if(a>=0xff0000u)return t->ram[a&65535u];
    return 0;
}
static uint16_t rd16(void *c,uint32_t a){return (uint16_t)((uint16_t)rd8(c,a)<<8u|rd8(c,a+1u));}
static uint32_t rd32(void *c,uint32_t a){return (uint32_t)rd16(c,a)<<16u|rd16(c,a+2u);}
static void wr8(void *c,uint32_t a,uint8_t v){Test*t=c;if(a>=0xff0000u)t->ram[a&65535u]=v;}
static void wr16(void *c,uint32_t a,uint16_t v){
    Test*t=c;
    if(a==0xc00004u){zt_native_menu_vdp_control(&t->vdp,v);return;}
    if(a==0xc00000u){zt_native_menu_vdp_data_write(&t->vdp,v);return;}
    wr8(c,a,(uint8_t)(v>>8));wr8(c,a+1u,(uint8_t)v);
}
static void wr32(void *c,uint32_t a,uint32_t v){
    Test*t=c;
    if(a==0xc00000u || a==0xc00004u){zt_native_menu_vdp_write32(&t->vdp,a,v);return;}
    wr16(c,a,(uint16_t)(v>>16));wr16(c,a+2u,(uint16_t)v);
}
static int frame(void *c,const ZTBus*b){Test*t=c;(void)b;++t->tick;return 0;}
static void set_descriptor(Test *t,unsigned id,uint8_t cls,uint8_t first,uint8_t second){
    unsigned a=0xc5eb4u+id*3u;
    t->rom[a]=cls;t->rom[a+1]=first;t->rom[a+2]=second;
}
int main(void){
    Test*t=calloc(1u,sizeof(*t));
    ZTR147AudioTrace trace={0};
    ZTBus b;
    unsigned frames=0;
    assert(t);t->rom=calloc(1u,0x200000u);assert(t->rom);
    b=(ZTBus){t,rd8,rd16,rd32,wr8,wr16,wr32,NULL};
    set_descriptor(t,0x6bu,1u,0x16u,0x48u);
    set_descriptor(t,0x69u,1u,0x16u,0x3cu);
    set_descriptor(t,0x10u,0u,0x99u,0x4bu);
    /* Original flag gate: no low-level sound helpers dispatched. */
    assert(zt_native_original_sound_c615a(&b,0x6bu,&trace)==0);
    assert(trace.dispatched==1u && trace.deferred==0u && trace.last_sound_class==1u);
    wr16(t,0xff0014u,4u);
    wr16(t,0xff270au,13u);
    wr32(t,0xff270cu,0xffffffffu);
    wr32(t,0xff2710u,0xffffffffu);
    assert(zt_native_original_sound_c615a(&b,0x6bu,&trace)==0);
    assert(trace.deferred==2u && trace.event[0].pc==0x0c5dcau);
    assert(trace.event[1].pc==0x0c5de8u && trace.event[0].args[2]==0x48u);
    assert(rd32(t,0xff270cu)==0x48u && rd16(t,0xff270au)==14u);
    assert(zt_native_original_sound_c615a(&b,0x69u,&trace)==0);
    assert(trace.deferred==4u && rd16(t,0xff270au)==13u &&
           rd32(t,0xff2710u)==0x3cu);
    assert(zt_native_original_sound_c615a(&b,0x6bu,&trace)==0);
    assert(trace.deferred==7u && trace.event[4].pc==0x0c5df0u);
    assert(trace.event[5].pc==0x0c5dcau && trace.event[6].pc==0x0c5de8u);
    wr16(t,0xff0014u,1u);
    assert(zt_native_original_sound_c615a(&b,0x10u,&trace)==0);
    assert(trace.deferred==9u && trace.event[7].pc==0x0c5d88u &&
           trace.event[8].pc==0x0c5d6au);
    trace.deferred=ZT_R147_AUDIO_EVENTS-2u;
    assert(zt_native_original_sound_c615a(&b,0x6bu,&trace)==-2);
    assert(trace.overflow==1u && trace.deferred==ZT_R147_AUDIO_EVENTS-2u);
    /* The original $C68F0 selects the opposite name-table plane, and the
       original scroll loop uses 32 successive +/-8 updates. */
    memset(t->ram,0,sizeof(t->ram));
    zt_native_menu_vdp_reset(&t->vdp);
    t->vdp.reg[15]=2u;
    wr32(t,0x0c634eu,0u); /* fixture ROM read-only: set directly below */
    t->rom[0x0c634eu]=0x00;
    t->rom[0x0c634fu]=0x01;
    t->rom[0x0c6350u]=0x10;
    t->rom[0x0c6351u]=0x00; /* original tile-map descriptor at 0x11000 */
    t->rom[0x11004u]=0;t->rom[0x11005u]=1;
    t->rom[0x11006u]=0;t->rom[0x11007u]=1;
    t->rom[0x11008u]=0;t->rom[0x11009u]=0x42;
    /* Avoid optional background transfer in this synthetic branch. */
    wr8(t,0xff28ecu,1u);
    wr16(t,0xff2704u,0xe082u);
    wr32(t,0xff06f2u,0x78000002u);
    assert(zt_native_original_menu_refresh_c68f0(&b)==0);
    assert(rd16(t,0xff2704u)==0xf082u && t->vdp.transfers>0u);
    wr16(t,0xff2704u,0xe082u); t->tick=0;
    assert(zt_native_original_menu_anim_r147(&b,1,frame,t,&frames)==0);
    assert(frames==32u && t->tick==32u);
    assert(rd16(t,0xff2706u)==256u);
    wr16(t,0xff2704u,0xe082u);t->tick=0;
    frames=0;
    assert(zt_native_original_menu_anim_r147(&b,-1,frame,t,&frames)==0);
    assert(frames==32u && t->tick==32u && rd16(t,0xff2706u)==0u);
    assert(zt_native_original_menu_anim_r147(&b,0,frame,t,&frames)==-1);
    printf("PASS R147 exact original audio dispatch classes/gates/slot rotation and 32-frame menu scroll, deferred hardware effects only\n");
    free(t->rom);free(t);return 0;
}
