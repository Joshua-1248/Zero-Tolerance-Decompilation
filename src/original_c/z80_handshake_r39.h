#ifndef ZT_Z80_HANDSHAKE_R39_H
#define ZT_Z80_HANDSHAKE_R39_H
#include "reset_reference.h"
#include <stdint.h>
/* ROM 0x0C5BB6..0C5BF3. Original loops until accepted; the host
 * poll/retry budgets are explicit safeguards only, never Genesis timings. */
typedef struct {uint32_t requests;uint32_t poll_reads;uint32_t refusals;uint32_t delay_iterations;} ZTZ80HandshakeR39;
int zt_z80_submit_and_wait_r39(const ZTBus *bus,uint32_t max_polls,uint32_t max_retries,ZTZ80HandshakeR39 *result);
#endif
