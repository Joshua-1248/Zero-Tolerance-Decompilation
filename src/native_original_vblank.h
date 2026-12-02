#ifndef ZT_NATIVE_ORIGINAL_VBLANK_H
#define ZT_NATIVE_ORIGINAL_VBLANK_H
#include <stdint.h>
#include "reset_reference.h"
/* Original VBlank interrupt 0x000AA2..0x000AC8 followed by the minimal
   0x000BAC RTE path (FF0002==0). This is not the full VDP/DMA IRQ path. */
int zt_native_vblank_minimal(const ZTBus *bus);
/* Original 0x001A34: caller samples FF0000 and waits for a different word.
   A caller-supplied native host pulse drives the independent IRQ service.
   The waiter must not silently fabricate a counter change itself. */
typedef int (*ZTVBlankPulse)(void *ctx, const ZTBus *bus);
int zt_native_wait_vblank(const ZTBus *bus, ZTVBlankPulse pulse, void *ctx,
                          unsigned max_pulses);
/* Original 0x001A0C..0x001A32: blank eight consecutive VRAM words while
   preserving the 68000 interrupt mask (done in native host, not CPU emu). */
int zt_native_vdp_blank_1a0c(const ZTBus *bus);
#endif
