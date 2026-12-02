#ifndef ZT_INVENTORY_CAPTURE_R316_H
#define ZT_INVENTORY_CAPTURE_R316_H
#include "zt_inventory_hooks_r308.h"
int zt_r316_capture(const struct zt_r305_hooks *,ZTCpu *,unsigned,uint32_t,const char *);
void zt_r316_encode_hook(ZTCpu *,void (*)(ZTCpu *));
#endif
