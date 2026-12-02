#ifndef ZT_VDP_COMMAND_QUEUE_R40_H
#define ZT_VDP_COMMAND_QUEUE_R40_H
#include "reset_reference.h"
#include <stdint.h>
/* ROM 000744..000803. The original A6=FF8000; its FF8036 storage
 * expression therefore means absolute FF0036, whose value is FF0544.
 * Model writes to VDP ports, not a framebuffer or render thread. */
int zt_vdp_command_enqueue_r40(const ZTBus*,uint16_t d6,uint32_t d4,uint16_t d5);
typedef int (*ZTVDPExternalR40)(void*,const ZTBus*,uint32_t original_pc);
/* old_sr supplied by CPU harness; poll_budget and max_entries protect host
 * from an infinite original hardware wait/corrupt FIFO. */
int zt_vdp_command_flush_r40(const ZTBus*,ZTVDPExternalR40,void*,uint16_t old_sr,
                             uint32_t poll_budget,uint32_t max_entries,uint32_t *flushed);
#endif
