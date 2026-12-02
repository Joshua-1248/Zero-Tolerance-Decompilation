#ifndef BZT_SOUND_INIT_H
#define BZT_SOUND_INIT_H
#include "bzt_native.h"
/* Functional bus-level reconstruction of the cold audio entry. The caller
 * supplies the current SR and advances hardware during native wait loops.
 * Stack scratch and instruction-cycle timing are not reproduced here. */
typedef void (*BZTSoundWait)(void *context,unsigned iterations);
typedef struct { unsigned driver_bytes, zero_bytes, requests, queued_bytes; uint32_t next_pc; } BZTSoundInitResult;
int bzt_sound_init(const BZTProfile *,const uint8_t *,size_t,const ZTBus *,uint16_t sr,unsigned poll_limit,BZTSoundWait, BZTSoundInitResult *);
#endif
