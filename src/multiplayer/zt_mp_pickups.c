#include "zt_mp_pickups.h"
#include <string.h>
static unsigned word(const uint8_t *r,unsigned a){return (unsigned)r[a]*256u+r[a+1];}
static uint32_t lng(const uint8_t *r,unsigned a){return (uint32_t)word(r,a)*65536u+word(r,a+2);}
static int level_ok(unsigned v){return v<0x30u;}
static int valid(const ZTItemInventoryR24 *v){
    unsigned used=0,order=0,kinds=0;
    for(unsigned i=0;i<5;i++){
        unsigned k=v->slots[i].kind,p=v->selected_slots[i];
        if(k>14||p>=5||(order&(1u<<p)))return 0;
        order|=1u<<p;
        if(k){if(kinds&(1u<<k))return 0;kinds|=1u<<k;used++;}
    }
    if(used!=v->item_count)return 0;
    const unsigned special[5]={9,6,1,3,5};
    for(unsigned i=0;i<5;i++){unsigned p=v->special_slots[i];if(p<0x8000u&&(p>=5||v->slots[p].kind!=special[i]))return 0;}
    return 1;
}
int zt_mp_inventory_capture(const uint8_t *r,ZtMpInventoryActor *out){
    if(!r||!out||!level_ok(r[0x28fc]))return 0;
    ZtMpInventoryActor a={0};ZTItemInventoryR24 *v=&a.inventory;
    a.level=r[0x28fc];a.health=word(r,0xde4);a.phase=word(r,0xde2);a.character=word(r,0x1030);
    for(unsigned i=0;i<5;i++){v->slots[i].kind=word(r,0x1036+4*i);v->slots[i].amount=word(r,0x1038+4*i);v->selected_slots[i]=r[0x104a+i];v->slot_status[i]=r[0x1052+i];v->special_slots[i]=word(r,0x105eu+2*i);}
    v->item_count=r[0x104f];v->active_attribute=r[0x1051];v->incoming_amount=word(r,0x1034);v->busy=word(r,0x0002);v->screen_state=word(r,0xeb2);v->screen_timer=word(r,0xeb4);v->video_variant=word(r,0x271a);v->screen_arg0=lng(r,0xeaa);v->screen_arg1=lng(r,0xeae);v->screen_resource=lng(r,0x1096);
    if(!valid(v))return 0;
    *out=a;return 1;
}
int zt_mp_actor_snapshot(const uint8_t *r,ZtMpActorSnapshot *out){
    if(!r||!out||!level_ok(r[0x28fc]))return 0;
    ZtMpActorSnapshot a={0};a.level=r[0x28fc];a.count=word(r,0x24e8);uint32_t p=lng(r,0x24ea);
    if(a.count>ZT_MP_NATIVE_SLOTS)return 0;
    for(unsigned i=0;i<a.count;i++){
        if(p<0xff11e8u||p>=0xff24e8u||(p-0xff11e8u)%ZT_MP_NATIVE_RECORD)return 0;
        unsigned slot=(p-0xff11e8u)/ZT_MP_NATIVE_RECORD;uint64_t bit=UINT64_C(1)<<slot;
        if(a.occupied&bit)return 0;
        a.occupied|=bit;a.order[i]=(uint8_t)slot;memcpy(a.record[slot],r+(p&65535u),ZT_MP_NATIVE_RECORD);p=lng(a.record[slot],0);
    }
    if(p)return 0;
    *out=a;return 1;
}
int zt_mp_pick_publish(ZtMpPickupWorld *w,unsigned slot,uint64_t gen,uint16_t kind,uint16_t amount){
    if(!w||!level_ok(w->level)||slot>=ZT_MP_NATIVE_SLOTS||!gen||kind<1||kind>14||gen<=w->entry[slot].generation)return 0;
    w->entry[slot]=(ZtMpPickup){gen,kind,amount,0};return 1;
}
int zt_mp_pick_collect(ZtMpPickupWorld *w,ZtMpInventoryActor *a,unsigned p,unsigned slot,uint64_t gen,const uint8_t *rom,size_t len){
    if(!w||!a||!rom||len<0x11c2bu||!level_ok(w->level)||a->level!=w->level||p>=ZT_MP_ACTORS||slot>=ZT_MP_NATIVE_SLOTS||!gen||!valid(&a->inventory))return ZT_MP_PICK_INVALID;
    ZtMpPickup *e=&w->entry[slot];if(e->generation!=gen||e->kind<1||e->kind>14)return ZT_MP_PICK_INVALID;
    if(e->collected_by||a->phase)return ZT_MP_PICK_REFUSED;
    ZTItemInventoryR24 v=a->inventory;uint16_t old=v.incoming_amount;v.incoming_amount=e->amount;
    int rc=zt_item_receive_r24(&v,rom,len,e->kind,NULL);
    if(rc==ZT_ITEM_R24_BUSY)return ZT_MP_PICK_BUSY;
    if(rc==ZT_ITEM_R24_NO_CHANGE)return ZT_MP_PICK_REFUSED;
    if(rc!=ZT_ITEM_R24_CHANGED||!valid(&v))return ZT_MP_PICK_INVALID;
    v.incoming_amount=old;a->inventory=v;e->collected_by=p+1u;return ZT_MP_PICK_COLLECTED;
}
