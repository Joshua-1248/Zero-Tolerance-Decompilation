#ifndef ZT_INVENTORY_RESTORE_R317_H
#define ZT_INVENTORY_RESTORE_R317_H
#include "zt_inventory_password_r310.h"
/* Development-only explicit record selection on the game thread. */
void zt_r317_decode_hook(ZTCpu *,void (*)(ZTCpu *));
void zt_r317_campaign_entry(ZTCpu *);
int zt_r317_take(ZTCpu *,struct zt_native_bank *);
/* Reject non-reconstructible records before any live writes. */
int zt_r317_compatible(const struct zt_native_bank *,const struct zt_native_bank *);
#endif
