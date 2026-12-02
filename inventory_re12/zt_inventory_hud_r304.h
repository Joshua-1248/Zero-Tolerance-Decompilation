#ifndef ZT_INVENTORY_HUD_R304_H
#define ZT_INVENTORY_HUD_R304_H
#include "native_m68k_rt_r158.h"
#include "native_menu_vdp.h"
#include "zt_inventory_scroll.h"
/* Game-thread only. Caller supplies original $10A7A and must be at a safe
 * inventory graphics upload boundary, with VDP autoincrement 2. */
unsigned zt_r304_hud_dirty(const struct zt_scroll_view *old, const struct zt_scroll_view *next);
int zt_r304_hud_redraw(ZTCpu *c,unsigned mask,void (*original)(ZTCpu *));
/* Remap only the five native inventory SAT descriptors, emitted by $108D6.
 * Preserve priority, tile index, link, and blink omissions. No selected-grid
 * relocation here; that is separate from the item sprite records. */
int zt_r304_hud_order(uint8_t *records,unsigned count);
/* Relocate the exact original red grid in a PRESENTATION COPY of VDP.
 * Requires verified native five-slot tile map and unscrolled plane B.
 * Never mutates the gameplay VDP or any sprite data. */
int zt_r304_hud_highlight(ZTNativeMenuVDP *copy,unsigned selected);
int zt_r312_hud_tiles(ZTNativeMenuVDP*,const uint8_t*,size_t,const uint16_t kind[5],const uint16_t amount[5]);
#endif
