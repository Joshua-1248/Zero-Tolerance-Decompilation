#ifndef ZT_STARTUP_MENU_R44_H
#define ZT_STARTUP_MENU_R44_H
#include "zt_r41_bus.h"
#include <stdint.h>
typedef struct {uint32_t a0,a1,a2,d0,d1,d2,d3,d6,d7;} ZT44MenuRegs;
typedef int (*ZT44StartupCall)(void*,const ZTBus*,uint32_t,ZT44MenuRegs*);
/* 0 original RTS, 1 host-only frame budget exhausted, negative error */
int zt44_startup_menu(const ZTBus*,ZT44StartupCall,void*,unsigned max_frames);
/* Original 0x002FA0 16x16 two-layer tile painter, plus 16-digit HUD strip. */
int zt44_menu_tile_painter(const ZTBus*,ZT44StartupCall,void*);
#endif
