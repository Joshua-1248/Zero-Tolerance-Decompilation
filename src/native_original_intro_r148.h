#ifndef ZT_NATIVE_ORIGINAL_INTRO_R148_H
#define ZT_NATIVE_ORIGINAL_INTRO_R148_H
#include "reset_reference.h"
#include <stdint.h>
/* Original $CAA4E-$CAAC0 intro entry prelude and six-way callback table.
 * An explicit blocked callback is returned to the native front-end dispatcher;
 * this is not an emulator, a replacement menu or a successful boot. */
typedef struct {
    uint32_t dispatch_pc;
    uint32_t blocked_pc;
    uint32_t vdp_words;
    uint8_t index;
} ZTR148IntroResult;
int zt_native_original_intro_preflight_r148(const ZTBus *bus, uint16_t mode,
                                            ZTR148IntroResult *result);
/* The original first intro page at $CAAF0..$CAB60, with the separate $CB1E4 incremental text/timing routine.  Returns 1 and next_pc=$CB1E4. */
typedef int (*ZTR148Frame)(void *context, const ZTBus *bus);
int zt_native_original_intro_first_page_r148(const ZTBus *bus,
                   ZTR148Frame frame, void *context, uint32_t *next_pc);

/* Second original briefing scene from $CAB88..$CABF6. The caller
 * performs the real $01F866 fade-out of the previous scene first. */
int zt_native_original_intro_second_page_r148(const ZTBus *bus,
             ZTR148Frame frame,void *context,uint32_t *text_source);

/* $0CB1E4..$0CB362: original text/lettering animation, stepped by a
 * host frame adapter.  This preserves the 68000's 4-VBlank pacing and
 * ROM-resident two-row glyph maps without running an emulated CPU.
 * Returns 1 on the original rising-edge START transition, 2 if the
 * cartridge text terminator is reached (the caller selects the next
 * original page or the end-of-intro fade), 0 while ongoing, or a negative
 * value on failure. */
typedef struct {
    uint32_t source;
    uint16_t counter;
    uint8_t vblank_phase;
    uint8_t finished;
    unsigned lines_written;
    unsigned frames;
} ZTR148IntroText;
int zt_native_original_intro_text_begin_r148(const ZTBus *bus,
                                          uint32_t source,
                                          ZTR148IntroText *state);
int zt_native_original_intro_text_tick_r148(const ZTBus *bus,
                                         ZTR148IntroText *state);
#endif
