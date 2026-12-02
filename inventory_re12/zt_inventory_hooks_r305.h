#ifndef ZT_INVENTORY_HOOKS_R305_H
#define ZT_INVENTORY_HOOKS_R305_H
#include "zt_inventory_live_r304.h"
struct zt_r305_hooks {struct zt_native_bank bank; ZTCpu *cpu; unsigned next,previous,pickup,debit,sat,depth; int direction;};
int zt_r305_attach(struct zt_r305_hooks *,ZTCpu *,void (*)(ZTCpu *));
void zt_r305_dispatch(ZTCpu *,unsigned,void (*)(ZTCpu *),void (*)(ZTCpu *));
int zt_r305_previous(ZTCpu *);
#endif
