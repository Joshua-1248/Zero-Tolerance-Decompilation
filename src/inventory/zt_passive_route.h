#ifndef ZT_PASSIVE_ROUTE_H
#define ZT_PASSIVE_ROUTE_H
#include <stdint.h>

/* Detached preflight only. No production CPU, RAM, VDP or inventory mutation.
 * Caller supplies current ownership from the R302 bank, not a physical slot.
 * A page is five item kinds (0=fists/empty, 255=padding).
 * A temporarily suppressed vest is still owned. */
enum zt_route_status { ZT_ROUTE_INVALID=-1, ZT_ROUTE_ABSENT=0,
    ZT_ROUTE_SUPPRESSED, ZT_ROUTE_VISIBLE, ZT_ROUTE_OFF_PAGE };
enum zt_route_hud { ZT_HUD_NONE=0, ZT_HUD_AMOUNT, ZT_HUD_CLEAR };
struct zt_passive_request {
    uint8_t kind, owned, vest_suppressed;
    uint16_t quantity;
    uint8_t page[5];
};
struct zt_passive_plan {
    enum zt_route_status route;
    enum zt_route_hud hud;
    int8_t slot; /* -1 means never use a physical slot */
    uint16_t quantity_after, hud_vram_address, hud_amount_units;
    uint8_t remove_item, set_depletion_latch;
    uint32_t original_entry, original_display_tail;
};
/* Plans exactly ONE requested original debit, NOT its scheduling or timing.
 * Display tails must run via a future adapter with original side effects.
 * All output fields are initialized even for invalid requests. */
struct zt_passive_plan zt_passive_plan_debit(const struct zt_passive_request *r);
#endif
