#ifndef ZT_INVENTORY_SCROLL_H
#define ZT_INVENTORY_SCROLL_H
#include <stdint.h>

enum { ZT_SCROLL_SLOTS=15, ZT_SCROLL_VISIBLE=5 };
/* Stable logical slot IDs 0..14. The caller owns contents and reserves one
 * logical ID for fists. Unlike a compact item list, holes are real slots. */
struct zt_scroll { uint8_t first, selected; };
struct zt_scroll_item { uint16_t kind, amount; uint8_t status; };
struct zt_scroll_view {
    uint8_t logical[ZT_SCROLL_VISIBLE], selected_physical, fists_mask;
    struct zt_scroll_item item[ZT_SCROLL_VISIBLE];
};
/* All functions return 0 on success, -1 on invalid input, leaving outputs
 * untouched on failure. Init retains requested origin if selection is visible. */
int zt_scroll_init(struct zt_scroll *s, unsigned first, unsigned selected);
/* One selection step, no movement of origin until selection crosses an edge. */
int zt_scroll_step(struct zt_scroll *s, int direction);
/* Map without touching the logical bank or original RAM. All five slots are
 * real; kind zero maps both ordinary empties and reserved fists to unarmed. */
int zt_scroll_project(const struct zt_scroll *s,
                      const struct zt_scroll_item bank[ZT_SCROLL_SLOTS],
                      unsigned reserved, struct zt_scroll_view *out);
#endif
