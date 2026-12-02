#ifndef ZT_NATIVE_ORIGINAL_VDP_SETUP_R143_H
#define ZT_NATIVE_ORIGINAL_VDP_SETUP_R143_H
#include "startup_menu_r44.h"
/* Source-backed original $1F610, $1F62C and $1F578 menu controller
 * hardware preparation, no synthetic title graphics or original ROM bytes. */
int zt_native_original_vdp_setup_r143(const ZTBus *bus,uint32_t pc);
#endif
