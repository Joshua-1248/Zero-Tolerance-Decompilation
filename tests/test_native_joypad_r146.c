#include "native_original_joypad_r146.h"
#include "controller_r3.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    uint8_t ram[65536],buttons,th,ctl,request;
    unsigned io_reads,io_writes,claims,releases;
    int refuse;
} Pad;
static uint8_t r8(void*c,uint32_t a){
    Pad*p=c;
    if(a==0xA10003u){
        unsigned b=p->buttons;
        p->io_reads++;
        return (uint8_t)((p->th&64u)
            ? (0x7Fu&~(b&63u))
            : (0x33u&~((b&3u)|((b>>2u)&48u))));
    }
    if(a==0xA10009u)return p->ctl;
    if(a>=0xFF0000u)return p->ram[a&65535u];
    return 0;
}
static uint16_t r16(void*c,uint32_t a){
    if(a==0xA11100u){Pad*p=c;return p->request?(uint16_t)(p->refuse?1u:0u):0x100u;}
    return ((uint16_t)r8(c,a)<<8u)|r8(c,a+1u);
}
static uint32_t r32(void*c,uint32_t a){return ((uint32_t)r16(c,a)<<16u)|r16(c,a+2u);}
static void w8(void*c,uint32_t a,uint8_t v){
    Pad*p=c;
    if(a==0xA10003u){p->th=(uint8_t)(v&64u);p->io_writes++;return;}
    if(a==0xA10009u){p->ctl=v;p->io_writes++;return;}
    if(a>=0xFF0000u)p->ram[a&65535u]=v;
}
static void w16(void*c,uint32_t a,uint16_t v){
    Pad*p=c;
    if(a==0xA11100u){p->request=(uint8_t)(!!(v&0x100u));
       if(p->request)p->claims++;else p->releases++;return;}
    w8(c,a,(uint8_t)(v>>8u));w8(c,a+1u,(uint8_t)v);
}
static void w32(void*c,uint32_t a,uint32_t v){w16(c,a,(uint16_t)(v>>16u));w16(c,a+2u,(uint16_t)v);}
int main(void){
    Pad p={0};
    ZTBus bus={&p,r8,r16,r32,w8,w16,w32,NULL};
    ZTControllerResult probe;
    unsigned count=0u;
    assert(zt_controller_probe_8f8(&bus,&probe)==0);
    assert(probe.detected_flag==1u && p.ram[0x0018u]==1u);
    assert(probe.decoded_nibble==13u);
    for(unsigned previous=0u;previous<256u;previous++){
        for(unsigned buttons=0u;buttons<256u;buttons++){
            p.buttons=(uint8_t)buttons;
            p.ram[0x002Eu]=(uint8_t)previous;
            p.ram[0x002Fu]=0u;
            p.ram[0x0032u]=0x5Au;
            p.ram[0x0033u]=0xA5u;
            unsigned claim=p.claims,release=p.releases;
            assert(zt_native_original_joypad_804(&bus)==0);
            assert(p.ram[0x002Eu]==(uint8_t)buttons);
            assert(p.ram[0x002Fu]==0u);
            assert(p.ram[0x0032u]==(uint8_t)previous);
            assert(p.ram[0x0033u]==0u);
            assert(p.claims==claim+1u && p.releases==release+1u);
            assert(p.th==0x40u && p.request==0u);
            count++;
        }
    }
    p.ram[0x0018u]=0u;
    p.ram[0x002Eu]=0xB3u;
    unsigned claim=p.claims;
    assert(zt_native_original_joypad_804(&bus)==0);
    assert(p.ram[0x002Eu]==0xB3u && p.claims==claim);
    p.ram[0x0018u]=1u;p.refuse=1;
    assert(zt_native_original_joypad_804(&bus)==-2);
    assert(p.ram[0x002Eu]==0xB3u && p.request==0u);
    assert(zt_native_original_joypad_804(NULL)==-1);
    printf("PASS R146 original $000804 3-button controller host adapter: %u current/previous pairs, original $8F8 detection, gate and refused Z80 bus grant\n",count);
    return 0;
}
