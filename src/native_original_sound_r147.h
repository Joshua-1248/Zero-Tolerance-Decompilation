#ifndef ZT_NATIVE_ORIGINAL_SOUND_R147_H
#define ZT_NATIVE_ORIGINAL_SOUND_R147_H
#include <stdint.h>
#include "reset_reference.h"
#include "audio_dispatch_r38.h"
#define ZT_R147_AUDIO_EVENTS 64u
/* Deferred original 68000 helper calls, NOT synthesized FM/PSG audio. */
typedef struct {
    uint32_t pc, args[4];
    unsigned argc;
} ZTR147AudioEvent;
typedef struct {
    unsigned dispatched, deferred, overflow;
    uint16_t last_sound_id;
    uint8_t last_sound_class;
    ZTR147AudioEvent event[ZT_R147_AUDIO_EVENTS];
} ZTR147AudioTrace;
/* Runs recovered original $C615A dispatch and preserves original RAM writes.
 * Host hardware callbacks are recorded rather than discarded or pretended to
 * have executed; the actual Z80 synthesizer still needs native reconstruction. */
int zt_native_original_sound_c615a(const ZTBus *bus, uint16_t sound,
                                   ZTR147AudioTrace *trace);
#endif
