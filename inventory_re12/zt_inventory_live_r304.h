#ifndef ZT_INVENTORY_LIVE_R304_H
#define ZT_INVENTORY_LIVE_R304_H
#include "zt_native_transaction.h"
#include "zt_inventory_hud_r304.h"
#include "native_inventory_fault_r322.h"
/* Live game-thread routine-boundary adapters. Entry stack contains the real
 * original return PC. `cycle` / `item` execute the original routine once and
 * consume that return PC. Diagnostic integration only until lifecycle hooks
 * are complete; no enhancement/menu toggle yet. Caller must validate VDP
 * mode/autoincrement and route every index consumer while bank is active. */
int zt_r304_live_cycle(struct zt_native_bank *bank,ZTCpu *c,int direction,
                       void (*cycle)(ZTCpu *),void (*redraw)(ZTCpu *));
int zt_r322_live_cycle(struct zt_native_bank *,ZTCpu *,int,void (*)(ZTCpu *),void (*)(ZTCpu *),ZTInventoryFaultR322 *);
/* item: 0 original call completed (D7 contains pickup result); 1 no
 * native call was executed (stack unchanged); -1 invalid/fault. On -1
 * callers must stop, not retry an original call on possibly changed stack. */
int zt_r304_live_item(struct zt_native_bank *bank,ZTCpu *c,unsigned kind,int pickup,
                      void (*item)(ZTCpu *),void (*redraw)(ZTCpu *));
#endif
