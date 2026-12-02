#include "zt_mp_damage.h"
static uint16_t word(const uint8_t *r,unsigned a){return (uint16_t)((unsigned)r[a]*256u+r[a+1]);}
static uint16_t asr(uint16_t w,unsigned n){unsigned fill=(w&0x8000u)?(0xffffu<<(16u-n)):0;return (uint16_t)((w>>n)|fill);}
int zt_mp_damage_capture(const uint8_t *r,ZtMpDamageActor *out){
    if(!r||!out||r[0x28fc]>=ZT_MP_LEVELS||word(r,0x1030)>4)return 0;
    *out=(ZtMpDamageActor){r[0x28fc],word(r,0xde4),word(r,0xde6),word(r,0xde2),word(r,0x1030),word(r,0xe1a),word(r,0x1064),word(r,0xe20),word(r,0x1072)};return 1;
}
int zt_mp_damage_stage(ZtMpDamageActor *a,unsigned level,uint16_t magnitude,const uint8_t *rom,size_t len){
    if(!a||level>=ZT_MP_LEVELS||a->level!=level||a->character>4||!rom||len<0xd940u)return -1;
    if(a->phase)return 0;
    uint16_t v=magnitude;
    if(a->modifier&0x8000u)v=(uint16_t)(v+asr(v,1));else if(a->modifier)v=(uint16_t)(v-asr(v,2));
    if(v>=1024)return 0;
    v=asr(v,6);
    if(a->vest_reference&0x8000u){
        v=(uint16_t)(16u-v);
        if(a->character==3)v=(uint16_t)(v-asr(v,2));else if(a->character==4)v=asr(v,1);
        a->previous_health=a->health;a->health=(uint16_t)(a->health-v);v=(uint16_t)(16u-v);
    }
    unsigned offset=(v<<2)&60u;
    if(a->vest_reference&0x8000u){unsigned flash=15u-(offset>>3);if(flash>a->flash)a->flash=(uint16_t)flash;}
    if(!a->reaction&&!a->modifier)a->reaction=word(rom,0xd900u+offset);
    return 1;
}

#include "zt_mp_pickups.h"
#include <stdlib.h>
#include <string.h>
int zt_mp_native_hit(uint8_t *r,struct zt_native_bank *bank,unsigned level,unsigned fire,uint16_t magnitude,uint16_t dx,uint16_t dy,const uint8_t *rom,size_t len,ZtMpNativeHit hit,void *user){
    if(!r||!rom||len<0x11c2bu||!hit||fire>1||level>=ZT_MP_LEVELS||r[0x28fc]!=level||word(r,0x1030)>4)return -1;
    if(word(r,0x0002))return 0; /* defer the native hardware busy wait */
    if(!bank){ZtMpInventoryActor a;if(!zt_mp_inventory_capture(r,&a))return -1;}
    uint8_t *scratch=malloc(65536);if(!scratch)return -1;
    memcpy(scratch,r,65536);struct zt_native_bank next;struct zt_native_tx tx={0};int rc=-1;
    unsigned kind=fire?5u:3u,ref=fire?0x1066u:0x1064u;
    if(bank){
        next=*bank;if(zt_native_sync(&next,scratch,65536))goto done;
        if(!(word(scratch,ref)&0x8000u)){
            if(zt_native_begin(&next,&tx,scratch,65536,kind,0))goto done;
        }
    }
    if(hit(user,scratch,rom,len,fire,magnitude,dx,dy)!=1)goto done;
    if(bank){
        if(tx.open&&zt_native_finish(&next,&tx,scratch,65536,rom,len,1))goto done;
        if(zt_native_sync(&next,scratch,65536))goto done;
    }else{ZtMpInventoryActor a;if(!zt_mp_inventory_capture(scratch,&a))goto done;}
    /* Commit injury state, original inventory projection, and item-removal
     * marker only. Native visual/sound writes and scratch stacks are discarded. */
    static const unsigned spans[][2]={{0xde4,0xde8},{0xdf0,0xdf4},{0xe1c,0xe1e},{0xe20,0xe22},{0xe24,0xe26},{0x1036,0x1050},{0x1051,0x1057},{0x105e,0x1068},{0x1072,0x1074},{0x2728,0x272a}};
    for(unsigned i=0;i<sizeof spans/sizeof spans[0];i++)memcpy(r+spans[i][0],scratch+spans[i][0],spans[i][1]-spans[i][0]);
    if(bank)*bank=next;
    rc=1;
done:free(scratch);return rc;
}
