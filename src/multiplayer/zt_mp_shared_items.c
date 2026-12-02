#include "zt_mp_shared_items.h"
#include <stdlib.h>
#include <string.h>
static unsigned word(const uint8_t *p){return (unsigned)p[0]*256u+p[1];}
static void putword(uint8_t *p,unsigned v){p[0]=(uint8_t)(v>>8);p[1]=(uint8_t)v;}
static uint64_t bit(unsigned slot){return UINT64_C(1)<<slot;}
static int snapshot_valid(const ZtMpActorSnapshot *s){
    if(!s||s->level>=0x30u||s->count>ZT_MP_NATIVE_SLOTS)return 0;
    uint64_t seen=0;
    for(unsigned i=0;i<s->count;i++){
        unsigned k=s->order[i];if(k>=ZT_MP_NATIVE_SLOTS||(seen&bit(k)))return 0;
        seen|=bit(k);
    }
    return seen==s->occupied;
}
int zt_mp_life_update(ZtMpActorLife *life,const ZtMpActorSnapshot *s){
    if(!life||!snapshot_valid(s)||(life->initialized&&life->snapshot.level!=s->level))return 0;
    ZtMpActorLife next=*life;
    uint64_t added=s->occupied&~(next.initialized?next.snapshot.occupied:0);
    for(unsigned k=0;k<ZT_MP_NATIVE_SLOTS;k++)if(added&bit(k)){
        if(next.generation[k]==UINT64_MAX)return 0;
        ++next.generation[k];
    }
    next.snapshot=*s;next.initialized=1;*life=next;return 1;
}
int zt_mp_life_matches(const ZtMpActorLife *life,unsigned level,unsigned slot,uint64_t gen){
    return life&&life->initialized&&slot<ZT_MP_NATIVE_SLOTS&&gen&&level==life->snapshot.level&&
        (life->snapshot.occupied&bit(slot))&&life->generation[slot]==gen;
}
int zt_mp_life_retire(ZtMpActorLife *life,unsigned slot,uint64_t gen){
    if(!life||!zt_mp_life_matches(life,life->snapshot.level,slot,gen))return 0;
    ZtMpActorSnapshot *s=&life->snapshot;unsigned i=0;
    while(i<s->count&&s->order[i]!=slot)i++;
    if(i==s->count)return 0;
    for(;i+1<s->count;i++)s->order[i]=s->order[i+1];
    s->order[--s->count]=0;s->occupied&=~bit(slot);memset(s->record[slot],0,ZT_MP_NATIVE_RECORD);return 1;
}
uint16_t zt_mp_native_distance(uint16_t dx,uint16_t dy){
    /* NEG.W, unsigned max, ADD.W twice, ASR.W #1. Preserve wrap and sign. */
    unsigned a=dx&0x8000u?(uint16_t)(0u-dx):dx;
    unsigned b=dy&0x8000u?(uint16_t)(0u-dy):dy;
    unsigned sum=(uint16_t)(a+b+(a>b?a:b));
    return (uint16_t)((sum>>1)|(sum&0x8000u));
}
int zt_mp_contact_186b8(const ZtMpActorLife *life,unsigned level,unsigned slot,uint64_t gen,uint16_t x,uint16_t y){
    if(!zt_mp_life_matches(life,level,slot,gen))return 0;
    const uint8_t *r=life->snapshot.record[slot];
    return r[52]==3&&zt_mp_native_distance((uint16_t)(word(r+32)-x),(uint16_t)(word(r+34)-y))<96u;
}
int zt_mp_expanded_collect(ZtMpPickupWorld *world,struct zt_native_bank *bank,uint8_t *ram,unsigned participant,unsigned slot,uint64_t gen,const uint8_t *rom,size_t len,ZtMpReceipt receipt,void *user){
    if(!world||!bank||!ram||!rom||len<0x11c2bu||!receipt||world->level>=0x30u||ram[0x28fc]!=world->level||participant>=ZT_MP_ACTORS||slot>=ZT_MP_NATIVE_SLOTS||!gen)return ZT_MP_PICK_INVALID;
    ZtMpPickup *e=&world->entry[slot];
    if(e->generation!=gen||e->kind<1||e->kind>14)return ZT_MP_PICK_INVALID;
    if(e->collected_by||word(ram+0xde2))return ZT_MP_PICK_REFUSED;
    if(word(ram+0x0002))return ZT_MP_PICK_BUSY;
    uint8_t *scratch=malloc(65536);if(!scratch)return ZT_MP_PICK_INVALID;
    memcpy(scratch,ram,65536);struct zt_native_bank next=*bank;struct zt_native_tx tx;
    int rc=zt_native_begin(&next,&tx,scratch,65536,e->kind,1);
    int result=ZT_MP_PICK_INVALID;
    if(rc==1){result=ZT_MP_PICK_REFUSED;goto done;}
    if(rc)goto done;
    putword(scratch+0x1034,e->amount);
    rc=receipt(user,scratch,rom,len,e->kind);
    if(rc!=0&&rc!=1)goto done;
    int finish=zt_native_finish(&next,&tx,scratch,65536,rom,len,rc==1);
    if(!rc){if(finish==1)result=ZT_MP_PICK_REFUSED;goto done;}
    if(finish||zt_native_sync(&next,scratch,65536))goto done;
    /* These ranges are exactly the projection fields and the R24 receipt
     * screen fields. Leave incoming amount, health, world and stack untouched. */
    static const unsigned spans[][2]={{0x1036,0x1050},{0x1051,0x1057},{0x105e,0x1068},{0xeaa,0xeb6},{0x1096,0x109a}};
    for(unsigned i=0;i<sizeof spans/sizeof spans[0];i++)memcpy(ram+spans[i][0],scratch+spans[i][0],spans[i][1]-spans[i][0]);
    *bank=next;e->collected_by=participant+1;result=ZT_MP_PICK_COLLECTED;
done:free(scratch);return result;
}
static int contact_eligible(const ZtMpPickupWorld *w,const ZtMpActorLife *life,unsigned slot,uint64_t gen,uint16_t x,uint16_t y){
    if(!w||slot>=ZT_MP_NATIVE_SLOTS||w->entry[slot].kind!=8||w->entry[slot].generation!=gen||!zt_mp_life_matches(life,w->level,slot,gen))return ZT_MP_PICK_INVALID;
    return zt_mp_contact_186b8(life,w->level,slot,gen,x,y)?ZT_MP_PICK_COLLECTED:ZT_MP_PICK_REFUSED;
}
int zt_mp_collect_186b8(ZtMpPickupWorld *w,const ZtMpActorLife *life,ZtMpInventoryActor *a,unsigned p,unsigned slot,uint64_t gen,uint16_t x,uint16_t y,const uint8_t *rom,size_t len){
    if(!a||!w||a->level!=w->level||p>=ZT_MP_ACTORS)return ZT_MP_PICK_INVALID;
    int rc=contact_eligible(w,life,slot,gen,x,y);return rc==ZT_MP_PICK_COLLECTED?zt_mp_pick_collect(w,a,p,slot,gen,rom,len):rc;
}
int zt_mp_expanded_collect_186b8(ZtMpPickupWorld *w,const ZtMpActorLife *life,struct zt_native_bank *b,uint8_t *r,unsigned p,unsigned slot,uint64_t gen,uint16_t x,uint16_t y,const uint8_t *rom,size_t len,ZtMpReceipt cb,void *user){
    if(!r||!w||r[0x28fc]!=w->level||p>=ZT_MP_ACTORS)return ZT_MP_PICK_INVALID;
    int rc=contact_eligible(w,life,slot,gen,x,y);return rc==ZT_MP_PICK_COLLECTED?zt_mp_expanded_collect(w,b,r,p,slot,gen,rom,len,cb,user):rc;
}
