#ifndef ZT_INVENTORY_ADAPTER_H
#define ZT_INVENTORY_ADAPTER_H
#include "zt_inventory_scroll.h"
#include "zt_passive_route.h"
#include <stddef.h>
/* Detached integration adapter, not a replacement for R302 production code.
 * Uses original big-endian work RAM offsets, base FF0000. */
struct zt_bank { struct zt_scroll cursor; struct zt_scroll_item items[15]; uint8_t reserved; };
struct zt_snapshot { struct zt_scroll_view view; uint8_t original_attr; };
enum { ZT_ADAPTER_BAD=-1, ZT_ADAPTER_OK=0, ZT_ADAPTER_NO_CHANGE=1, ZT_ADAPTER_BUSY=2 };
/* Preserve exact five original positions; reserve slot 15. */
int zt_bank_import(struct zt_bank *, const uint8_t *,size_t);
/* Only writes slots, selection permutation, occupied count, attribute and statuses.
 * Does NOT rewrite passive indices: off-screen routing and transitions need live hooks.
 * Output must never be installed in live RAM until passive routing is connected. */
int zt_bank_project(const struct zt_bank *,uint8_t *,size_t,const uint8_t *,size_t,struct zt_snapshot *);
/* Reconcile existing visible items after native quantity/status update. Reject inserts,
 * movement, growth or stale mappings. No mutation on failure. */
int zt_bank_reconcile(struct zt_bank *,const struct zt_snapshot *,const uint8_t *,size_t);
/* Pickup quantity semantics from original 11084; caller handles sound, special
 * activation, flags, redraw. Slot result optional. */
int zt_bank_pickup(struct zt_bank *,const uint8_t *,size_t,unsigned,uint16_t,int,unsigned *);
/* Plan debit and update logical quantity; caller MUST dispatch original transition. */
int zt_bank_debit(struct zt_bank *,unsigned,int,struct zt_passive_plan *);
#endif
