#ifndef ZT_AUDIO_DISPATCH_R38_H
#define ZT_AUDIO_DISPATCH_R38_H
#include "reset_reference.h"
#include <stddef.h>
#include <stdint.h>
/* Original 68000 ROM ranges: 0x0C6156..0x0C6339.
 * Native behavior models, NOT a 68000 interpreter or a rewritten Z80 driver.
 * Other original sound routines are explicit callbacks with original call PCs.
 * Args in 68000 stack-top-first order, before the JSR. The callback can
 * inspect/mutate the supplied memory bus; it must not silently invent state. */
typedef int (*ZTExternalAudioR38)(void *context, const ZTBus *bus,
                 uint32_t original_pc, const uint32_t *stack_args, size_t nargs);
typedef struct {
    uint8_t sound_class, first_arg, second_arg;
    uint8_t used_original_entry_word;
    uint32_t called_pc[4];
    uint8_t n_calls;
} ZTAudioDispatchResultR38;
/* 0xC6156 writes D0.W to FF:A708 and falls through 0xC615A. */
int zt_audio_queue_r38(const ZTBus *, uint16_t d0_word,
                        ZTExternalAudioR38,void *,ZTAudioDispatchResultR38 *);
/* 0xC615A dispatches low eight bits of D0, without setting FF:A708. */
int zt_audio_dispatch_r38(const ZTBus *, uint32_t d0,
                           ZTExternalAudioR38,void *,ZTAudioDispatchResultR38 *);
/* 0xC62E8 reads-and-clears FF:A708 then dispatches one sound event. */
int zt_audio_flush_r38(const ZTBus *,ZTExternalAudioR38,void *,
                       ZTAudioDispatchResultR38 *);
#endif
