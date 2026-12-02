#ifndef ZT_MENU_GRAPHICS_R43_H
#define ZT_MENU_GRAPHICS_R43_H
#include "zt_r41_bus.h"
#include <stdint.h>
/* Original 0x0029DA..0x002CC7: ROM-backed VDP transfers / menu setup.
 * External original routines remain explicit callbacks and receive the
 * input register values. Outputs may be changed by the callee. */
typedef int (*ZT43GraphicsHook)(void*user,const ZTBus*b,uint32_t pc,
                         uint32_t*a0,uint32_t*d0,uint32_t*d1,
                         uint32_t*d2,uint32_t*d3,uint32_t*d6);
int zt43_menu_graphics_setup(const ZTBus*b,ZT43GraphicsHook cb,void*user);
#endif
