#ifndef ZT_NATIVE_ORIGINAL_STARTUP_H
#define ZT_NATIVE_ORIGINAL_STARTUP_H
#include <stdint.h>
#include "reset_reference.h"
#include "z80_sound_queue_r17.h"
#include "native_original_sound_r147.h"
/* Bounded authentic 68000 startup fragment. Every unrecovered callback
   blocks: no fake PC menu, no stand-in title, no false successful boot. */
typedef struct ZTNativeOriginalStartup {
    uint32_t blocked_pc;
    unsigned completed_calls;
    unsigned frames;
    ZTR147AudioTrace deferred_audio;
    /* Optional host frame presenter, development-only; never game logic. */
    int (*on_frame)(void *opaque, const ZTBus *bus);
    void *frame_context;
} ZTNativeOriginalStartup;
int zt_native_original_startup_with_audio(const ZTBus *bus,
                                           ZTZ80SoundQueueR17 *audio,
                                           ZTNativeOriginalStartup *state);
/* No ring supplied: stops at original 0xC633A sound command. */
int zt_native_original_startup(const ZTBus *bus,
                               ZTNativeOriginalStartup *state);
/* R142: original $29DA ROM-backed MAIN MENU graphics path. The normal boot
 * still lacks earlier original hardware/state setup and its $C6362 input
 * loop. Do not treat a nonzero return as successfully displaying the menu. */
int zt_native_original_title_graphics_with_audio(const ZTBus *bus,
                            ZTZ80SoundQueueR17 *audio,
                            ZTNativeOriginalStartup *state);
/* One continuation of original $C63F4..$C651E (character selection),
 * preserving the original RAM, VDP and sound-command state between calls.
 * 1=remains in menu, 0=original exit (once implemented),
 * -2=blocked at an unported original callback. This is not power-on title. */
int zt_native_original_menu_step_with_audio(const ZTBus *bus,
             ZTZ80SoundQueueR17 *audio, ZTNativeOriginalStartup *state);
#endif
