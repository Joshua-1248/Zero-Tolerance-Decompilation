#include "zt_inventory_scroll.h"
#include <stddef.h>
static unsigned dist(unsigned from,unsigned to) {
    return (to+ZT_SCROLL_SLOTS-from)%ZT_SCROLL_SLOTS;
}
static int valid(const struct zt_scroll *s) {
    return s && s->first<ZT_SCROLL_SLOTS && s->selected<ZT_SCROLL_SLOTS &&
        dist(s->first,s->selected)<ZT_SCROLL_VISIBLE;
}
int zt_scroll_init(struct zt_scroll *s,unsigned first,unsigned selected) {
    if(!s || first>=ZT_SCROLL_SLOTS || selected>=ZT_SCROLL_SLOTS ||
       dist(first,selected)>=ZT_SCROLL_VISIBLE) return -1;
    *s=(struct zt_scroll){(uint8_t)first,(uint8_t)selected};
    return 0;
}
int zt_scroll_step(struct zt_scroll *s,int direction) {
    if(!valid(s) || (direction!=1 && direction!=-1)) return -1;
    unsigned offset=dist(s->first,s->selected);
    unsigned delta=direction==1?1u:ZT_SCROLL_SLOTS-1u;
    if((direction==1 && offset==ZT_SCROLL_VISIBLE-1u) ||
       (direction==-1 && offset==0u))
        s->first=(uint8_t)((s->first+delta)%ZT_SCROLL_SLOTS);
    s->selected=(uint8_t)((s->selected+delta)%ZT_SCROLL_SLOTS);
    return 0;
}
int zt_scroll_project(const struct zt_scroll *s,
                      const struct zt_scroll_item bank[ZT_SCROLL_SLOTS],
                      unsigned reserved,struct zt_scroll_view *out) {
    if(!valid(s) || !bank || !out || reserved>=ZT_SCROLL_SLOTS) return -1;
    unsigned seen=0;
    for(unsigned i=0;i<ZT_SCROLL_SLOTS;i++) {
        unsigned k=bank[i].kind;
        if(k>14u || (i==reserved && k!=0u) || (!k && bank[i].amount) ||
           (k && (seen&(1u<<k)))) return -1;
        if(k) seen|=1u<<k;
    }
    struct zt_scroll_view v={0};
    v.selected_physical=(uint8_t)dist(s->first,s->selected);
    for(unsigned i=0;i<ZT_SCROLL_VISIBLE;i++) {
        unsigned slot=(s->first+i)%ZT_SCROLL_SLOTS;
        v.logical[i]=(uint8_t)slot;
        v.item[i]=bank[slot];
        if(slot==reserved) v.fists_mask=(uint8_t)(1u<<i);
    }
    *out=v;
    return 0;
}
