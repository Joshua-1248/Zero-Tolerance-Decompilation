#ifndef ZT_NATIVE_INVENTORY_R298_H
#define ZT_NATIVE_INVENTORY_R298_H
/* Experimental logical inventory bank, not connected to live game RAM.
 * R298 deliberately does not expose this as a gameplay toggle yet. */
#include <stdint.h>
#include <stddef.h>
#define ZT_R298_ITEM_KINDS 14u
#define ZT_R298_VISIBLE_SLOTS 5u
typedef struct {
    uint16_t amount[ZT_R298_ITEM_KINDS+1]; /* original 8.8 quantity */
    uint8_t order[ZT_R298_ITEM_KINDS]; /* acquisition order */
    uint8_t count,selected;
} ZTR298Inventory;
static inline unsigned zt_r298_inv_word(const uint8_t *rom,size_t at){return (unsigned)rom[at]*256u+rom[at+1];}
static inline int zt_r298_inv_receive(ZTR298Inventory *s,const uint8_t *rom,size_t len,unsigned kind,uint16_t incoming){
    if(!s||!rom||len<0x1125eu||!kind||kind>ZT_R298_ITEM_KINDS||s->count>ZT_R298_ITEM_KINDS)return -1;
    unsigned qty=incoming?incoming:zt_r298_inv_word(rom,0x11222u+2u*kind);
    unsigned cap=zt_r298_inv_word(rom,0x11240u+2u*kind);
    if(!qty)return -1;
    if(s->amount[kind]){
        if(s->amount[kind]==cap)return 0;
        /* Original repeat-pickup addition is 16-bit unsigned, then capped. */
        unsigned total=(uint16_t)(s->amount[kind]+qty);
        s->amount[kind]=(uint16_t)(total>cap?cap:total);
        return 1;
    }
    if(s->count==ZT_R298_ITEM_KINDS)return -1;
    s->amount[kind]=(uint16_t)qty;s->order[s->count++]=(uint8_t)kind;return 1;
}
/* Includes unarmed as a logical selection, without occupying an item slot. */
static inline unsigned zt_r298_inv_cycle(ZTR298Inventory *s,int direction){
    if(!s||!s->count||s->count>ZT_R298_ITEM_KINDS){if(s)s->selected=0;return 0;}
    unsigned pos=0;for(unsigned i=0;i<s->count;i++)if(s->order[i]==s->selected){pos=i+1;break;}
    pos=(pos+(direction<0?s->count:1u))%(s->count+1u);
    return s->selected=(uint8_t)(pos?s->order[pos-1]:0);
}
static inline int zt_r298_inv_consume(ZTR298Inventory *s,unsigned kind,unsigned qty){
    if(!s||!kind||kind>ZT_R298_ITEM_KINDS||!qty||s->count>ZT_R298_ITEM_KINDS)return -1;
    if(qty>s->amount[kind])return 0;
    s->amount[kind]=(uint16_t)(s->amount[kind]-qty);
    if(!s->amount[kind]){
        unsigned i=0;while(i<s->count&&s->order[i]!=kind)i++;
        if(i==s->count)return -1;
        if(s->selected==kind)s->selected=0;
        for(;i+1<s->count;i++)s->order[i]=s->order[i+1];
        s->order[--s->count]=0;
    }
    return 1;
}
/* Five-position view only, not a destructive inventory swap. The selected
 * item is always visible. Remaining items retain quantities in the bank. */
static inline void zt_r298_inv_visible(const ZTR298Inventory *s,uint8_t slots[5]){
    for(unsigned i=0;i<5;i++)slots[i]=0;
    if(!s||s->count>ZT_R298_ITEM_KINDS)return;
    unsigned start=0;
    for(unsigned i=0;i<s->count;i++)if(s->order[i]==s->selected){start=i/5u*5u;break;}
    for(unsigned i=0;i<5&&start+i<s->count;i++)slots[i]=s->order[start+i];
}
#endif
