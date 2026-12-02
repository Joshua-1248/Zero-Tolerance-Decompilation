#include "item_inventory_r24.h"

#define DEFAULT_AT 0x011222u
#define LIMIT_AT 0x011240u
#define ATTRIBUTE_AT 0x011C1Cu
static uint16_t read16(const uint8_t *rom,size_t len,size_t pos) {
    if (!rom || pos+1>=len) return 0;
    return (uint16_t)((unsigned)rom[pos]<<8|rom[pos+1]);
}
static int rom_has(const uint8_t *rom,size_t len,size_t addr,size_t count) {
    return rom && addr<=len && count<=len-addr;
}
static int16_t signed_word(uint16_t x){
    return (int16_t)(x < 0x8000u ? (int)x : (int)x-65536);
}
uint32_t zt_item_vram_command_r24(unsigned slot) {
    const uint16_t addr=(uint16_t)(0x9600u+(uint16_t)(slot*0x200u));
    return ((uint32_t)((addr&0x3fffu)|0x4000u)<<16)|(addr>>14);
}
int zt_item_refresh_active_r24(ZTItemInventoryR24 *s,const uint8_t *rom,
                               size_t rom_size){
    int32_t off;
    uint8_t slot;
    if(!s || !rom)return ZT_ITEM_R24_INVALID;
    slot=s->selected_slots[0];
    if(slot>=5)return ZT_ITEM_R24_INVALID;
    /* 11C06: CLR.W D0; 11C08 MOVE.B -> low byte; MULU #4;
     * 11C10 MOVE.W (A0,D0.W) -> D0; PC-index sign-extends WORD. */
    off=(int32_t)ATTRIBUTE_AT + signed_word(s->slots[slot].kind);
    if(off<0 || (size_t)off>=rom_size)return ZT_ITEM_R24_INVALID;
    s->active_attribute=rom[off];
    return ZT_ITEM_R24_CHANGED;
}
static void emit_slot_vdp(unsigned slot,const ZTItemHooksR24 *hooks,
                          ZTItemInventoryR24 *s){
    if(hooks && hooks->vdp_command)hooks->vdp_command(hooks->context,zt_item_vram_command_r24(slot));
    else s->unresolved_external|=16u;
    if(hooks && hooks->redraw_slot)hooks->redraw_slot(hooks->context,slot);
    else s->unresolved_external|=1u;
}
static void prepare(ZTItemInventoryR24 *s,const ZTItemHooksR24 *h,uint32_t a0){
    if(h && h->prepare_screen)h->prepare_screen(h->context,0x3fu,a0);
    else s->unresolved_external|=2u;
}
static void transition(ZTItemInventoryR24 *s,const ZTItemHooksR24 *h,uint32_t dest){
    if(h && h->tail_transition)h->tail_transition(h->context,dest);
    else s->unresolved_external|=4u;
}
int zt_item_special_open_r24(ZTItemInventoryR24 *s,const ZTItemHooksR24 *hooks){
    if(!s)return ZT_ITEM_R24_INVALID;
    /* 11286 selects one of two ROM-resident screen resources. */
    prepare(s,hooks,s->video_variant?0x2172u:0x2072u);
    s->screen_arg0=0x4436u;
    s->screen_arg1=s->screen_state==3u?0x14ef06u:0x14ee66u;
    s->screen_timer=0x10u;
    s->screen_resource=0xed8cu;
    transition(s,hooks,0x00D494u);
    return ZT_ITEM_R24_CHANGED;
}
int zt_item_special_close_r24(ZTItemInventoryR24 *s,const ZTItemHooksR24 *hooks){
    if(!s)return ZT_ITEM_R24_INVALID;
    prepare(s,hooks,s->video_variant?0x21f2u:0x20f2u);
    s->screen_state=0xffffu;
    transition(s,hooks,0x001D46u);
    return ZT_ITEM_R24_CHANGED;
}
int zt_item_receive_r24(ZTItemInventoryR24 *s, const uint8_t *rom,
                        size_t rom_size,uint16_t kind,const ZTItemHooksR24 *hooks){
    unsigned i;
    uint16_t qty,limit,new_amount;
    int is_new=0;
    if(!s || kind>=15u || !rom_has(rom,rom_size,DEFAULT_AT,60u))
        return ZT_ITEM_R24_INVALID;
    /* At 11084..110AC original searches all five 4-byte slot records,
     * regardless of FF104F; empty slots must have kind == 0. */
    for(i=0;i<5;i++) if(s->slots[i].kind==kind)break;
    if(i==5){
        if(s->item_count==5u)return ZT_ITEM_R24_NO_CHANGE;
        for(i=0;i<5;i++)if(s->slots[i].kind==0u)break;
        if(i==5){
            s->item_count=5u;
            return ZT_ITEM_R24_NO_CHANGE;
        }
        is_new=1;
    }
    /* The original spins on FF8002 until it clears. The native C version
     * returns BUSY without mutating state; retry when hardware is ready. */
    if(s->busy)return ZT_ITEM_R24_BUSY;
    qty=s->incoming_amount ? s->incoming_amount : read16(rom,rom_size,DEFAULT_AT+2u*kind);
    if(is_new){
        s->item_count=(uint8_t)(s->item_count+1u);
        s->slots[i].kind=kind;
        s->slots[i].amount=qty;
    }else{
        limit=read16(rom,rom_size,LIMIT_AT+2u*kind);
        if(limit==s->slots[i].amount)return ZT_ITEM_R24_NO_CHANGE;
        /* ADD.W and BLS use 16-bit wrap and unsigned condition codes. */
        new_amount=(uint16_t)(s->slots[i].amount+qty);
        s->slots[i].amount=new_amount<=limit?new_amount:limit;
    }
    emit_slot_vdp(i,hooks,s);
    if(is_new){
        /* Original 111B0: active attribute is recalculated on new slots,
         * but not during quantity-only updates. */
        (void)zt_item_refresh_active_r24(s,rom,rom_size);
    }
    s->slot_status[i]=3u;
    if(kind==9u){
        if(signed_word(s->special_slots[0])<0){
            s->special_slots[0]=(uint16_t)i;
            (void)zt_item_special_open_r24(s,hooks);
        }
    }else if(kind==6u){
        if(signed_word(s->special_slots[1])<0){
            s->special_slots[1]=(uint16_t)i;
            s->screen_timer=0x10u;
        }
    }else {
        int spec=(kind==1u?2:kind==3u?3:kind==5u?4:-1);
        if(spec>=0 && signed_word(s->special_slots[spec])<0)
            s->special_slots[spec]=(uint16_t)i;
    }
    return ZT_ITEM_R24_CHANGED;
}
int zt_item_cycle_r24(ZTItemInventoryR24 *s,const uint8_t *rom,
                      size_t rom_size,const ZTItemHooksR24 *hooks){
    uint8_t first;
    unsigned i;
    if(!s || !rom)return ZT_ITEM_R24_INVALID;
    /* BSR 0xD760 occurs BEFORE rotating the five selection bytes. */
    if(hooks && hooks->sound)hooks->sound(hooks->context,0x6bu);
    else s->unresolved_external|=8u;
    first=s->selected_slots[0];
    for(i=0;i<4u;i++)s->selected_slots[i]=s->selected_slots[i+1];
    s->selected_slots[4]=first;
    return zt_item_refresh_active_r24(s,rom,rom_size);
}
