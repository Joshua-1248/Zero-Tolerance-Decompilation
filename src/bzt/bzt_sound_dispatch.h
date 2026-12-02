#ifndef BZT_SOUND_DISPATCH_H
#define BZT_SOUND_DISPATCH_H
#include "bzt_native.h"
/* Native bus-visible dispatcher at $7ACE4/$64726, flush at $7AE76/$648C0.
 * IDs outside the verified descriptor table are rejected before queue writes.
 * Hardware wait is bounded; a failed transaction can leave earlier commands
 * committed, just as the original waits occur between separate helpers. */
typedef struct { unsigned requests, queued_bytes; uint8_t sound_class, first, second; } BZTSoundDispatchResult;
unsigned bzt_sound_descriptor_count(const BZTProfile *);
int bzt_sound_dispatch(const BZTProfile *,const uint8_t *,size_t,const ZTBus *,uint16_t sr,unsigned poll_limit,uint16_t id,BZTSoundDispatchResult *);
int bzt_sound_flush(const BZTProfile *,const uint8_t *,size_t,const ZTBus *,uint16_t sr,unsigned poll_limit,BZTSoundDispatchResult *);
int bzt_sound_stop_all_july(const BZTProfile*,const ZTBus*,uint16_t,unsigned,BZTSoundDispatchResult*);
#endif
