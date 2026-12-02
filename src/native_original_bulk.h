#ifndef ZT_NATIVE_ORIGINAL_BULK_H
#define ZT_NATIVE_ORIGINAL_BULK_H
#include "startup_menu_r44.h"
/* Manual translation of the original 68000 001F72..002020 VDP transfer.
 * ROM-backed caller input only, with bounded validation BEFORE any VDP write.
 * This is a native transfer routine, NOT a 68000 emulator.
 * 0 = completed, negative = cannot safely reproduce this call. */
int zt_native_original_bulk_1f72(const ZTBus *bus, ZT44MenuRegs *regs);
#endif
