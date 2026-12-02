#include "zt_passive_route.h"
#include <stddef.h>

struct zt_passive_plan zt_passive_plan_debit(const struct zt_passive_request *r) {
    struct zt_passive_plan p = {0};
    p.route=ZT_ROUTE_INVALID; p.slot=-1;
    if (!r || r->owned>1 || r->vest_suppressed>1) return p;
    uint32_t entry=0, tail=0;
    switch (r->kind) {
    case 9: entry=0x10bd8; tail=0x112f2; break;
    case 6: entry=0x10cc6; tail=0x1d46; break;
    case 1: entry=0x10dc0; break;
    case 3: entry=0x10eac; break;
    case 5: entry=0x10f98; break;
    default: return p;
    }
    unsigned seen=0;
    int slot=-1;
    for (unsigned i=0;i<5;++i) {
        unsigned k=r->page[i];
        if (k==0 || k==255) continue;
        if (k>14 || (seen & (1u<<k))) return p;
        seen|=1u<<k;
        if (k==r->kind) slot=(int)i;
    }
    if ((!r->owned && (slot>=0 || r->quantity)) ||
        (r->vest_suppressed && r->kind==3 && !r->owned)) return p;
    p.original_entry=entry;
    p.quantity_after=r->quantity;
    if (!r->owned) {p.route=ZT_ROUTE_ABSENT; return p;}
    if (r->kind==3 && r->vest_suppressed) {p.route=ZT_ROUTE_SUPPRESSED; return p;}
    p.slot=(int8_t)slot;
    p.route=slot>=0?ZT_ROUTE_VISIBLE:ZT_ROUTE_OFF_PAGE;
    if (r->quantity<=256u) {
        p.quantity_after=0;
        p.remove_item=1;
        p.set_depletion_latch=1;
        p.original_display_tail=tail;
        if (slot>=0) {
            p.hud=ZT_HUD_CLEAR;
            p.hud_vram_address=(uint16_t)(0x9600u+512u*(unsigned)slot);
        }
    } else {
        p.quantity_after=(uint16_t)(r->quantity-256u);
        if (slot>=0) {
            p.hud=ZT_HUD_AMOUNT;
            p.hud_vram_address=(uint16_t)(0x9600u+512u*(unsigned)slot+104u);
            p.hud_amount_units=(uint16_t)(((p.quantity_after-1u)>>8)+1u);
        }
    }
    return p;
}
