#ifndef ZT_NATIVE_ORIGINAL_MENU_SELECTION_H
#define ZT_NATIVE_ORIGINAL_MENU_SELECTION_H
#include "startup_menu_r44.h"
#include "zt_r41_bus.h"
/* Original 68000 routine $05755E..$0575EC and its two recovered
 * callees $0575EE..$05761C, $05761E..$057690, $057B5A..$057B8E and $057D2E..$057DDA.
 * No replacement menu graphics are synthesized. Returns nonzero before
 * writing anything when the ROM text references are invalid. */
int zt_native_menu_selection_5755e(const ZTBus *bus, ZT44MenuRegs *r);
#endif
