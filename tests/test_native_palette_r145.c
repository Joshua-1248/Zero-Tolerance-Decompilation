#include "native_original_palette_r145.h"
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint8_t ram[65536], rom[0x20000];
    ZTNativeMenuVDP vdp;
    unsigned ticks;
} T;
static uint8_t r8(void*c,uint32_t addr){
    T*t=c;
    if(addr>=0xFF0000u)return t->ram[addr&65535u];
    if(addr>=0x1FBFEu&&addr<0x1FC20u)return t->rom[addr-0x1FBFEu];
    return 0;
}
static uint16_t r16(void*c,uint32_t a){return ((uint16_t)r8(c,a)<<8u)|r8(c,a+1u);}
static uint32_t r32(void*c,uint32_t a){return ((uint32_t)r16(c,a)<<16u)|r16(c,a+2u);}
static void w8(void*c,uint32_t a,uint8_t value){((T*)c)->ram[a&65535u]=value;}
static void w16(void*c,uint32_t a,uint16_t value){
    T*t=c;
    if(a==0xC00004u){zt_native_menu_vdp_control(&t->vdp,value);return;}
    if(a==0xC00000u){zt_native_menu_vdp_data_write(&t->vdp,value);return;}
    w8(c,a,(uint8_t)(value>>8u));w8(c,a+1u,(uint8_t)value);
}
static void w32(void*c,uint32_t a,uint32_t value){
    if(a==0xC00004u||a==0xC00000u){
        zt_native_menu_vdp_write32(&((T*)c)->vdp,a,value);return;
    }
    w16(c,a,(uint16_t)(value>>16u));w16(c,a+2u,(uint16_t)value);
}
static int step(void*ctx,const ZTBus*b){
    T*t=ctx;
    uint16_t frames=r16(ctx,0xFF0000u);
    w16(b->context,0xFF0000u,(uint16_t)(frames+1u));t->ticks++;
    return 0;
}
static int step_failure(void*ctx,const ZTBus*b){(void)ctx;(void)b;return -1;}
static void set_word(T*t,unsigned i,uint16_t word){
    unsigned at=0x0776u+i*2u;
    t->ram[at]=(uint8_t)(word>>8u);t->ram[at+1u]=(uint8_t)word;
}
int main(void){
    T*t=calloc(1u,sizeof(*t));
    unsigned frames=0u,updates=0u;
    assert(t);
    ZTBus bus={t,r8,r16,r32,w8,w16,w32,NULL};
    zt_native_menu_vdp_reset(&t->vdp);
    for(unsigned i=0;i<64u;i++)set_word(t,i,(uint16_t)(i&1u?0x0246u:0x0EEEu));
    assert(zt_native_original_palette_1f85e(&bus,0xFF0776u,4u,
                 step,t,&frames,&updates)==0);
    assert(frames==t->ticks && frames==28u);
    assert(updates==6u);
    assert(r16(t,0xFF0000u)==28u);
    assert(t->vdp.unsupported_commands==0u);
    for(unsigned i=0;i<64u;i++){
        uint16_t tword=r16(t,0xFF0776u+i*2u);
        assert(r16(t,0xFF06F6u+i*2u)==tword);
    }
    /* Original branch $01F8FA intentionally exits when staging matches;
     * the final palette step is not uploaded to the VDP. This is a faithful
     * consequence of the original source, not an assumed ideal fade. */
    assert(t->vdp.cram[0]==0x0Cu && t->vdp.cram[1]==0xCCu);
    assert(t->vdp.transfers==16u+6u*64u);
    assert(zt_native_original_palette_1f85e(&bus,0xFF0776u,4u,
                 step_failure,t,&frames,&updates)==-2);
    assert(zt_native_original_palette_1f85e(&bus,0x000100u,4u,
                 step,t,&frames,&updates)==-1);
    assert(zt_native_original_palette_1f85e(NULL,0xFF0776u,4u,
                 step,t,&frames,&updates)==-1);
    free(t);
    puts("PASS R145 original $1F85E palette staging, CRAM writes, frame pacing, failure boundaries");
    return 0;
}
