#ifndef ZT_LINK_STREAM_R40_H
#define ZT_LINK_STREAM_R40_H
#include "reset_reference.h"
#include <stdint.h>
/* 000D36..000D97 serial byte producer/consumer, signed A6 offsets. */
typedef int (*ZTLinkSampleR40)(void*,const ZTBus*,uint32_t original_target);
int zt_link_stream_step_r40(const ZTBus *bus,ZTLinkSampleR40 sample,void *user);
#endif
