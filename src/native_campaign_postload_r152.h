#ifndef ZT_NATIVE_CAMPAIGN_POSTLOAD_R152_H
#define ZT_NATIVE_CAMPAIGN_POSTLOAD_R152_H
#include "level_post_r6.h"

/* Full bus-visible $001256..$001294 prefix, including the four clears
 * omitted from the isolated original R6 $1256/$128A translation and the
 * ORIGINAL $0133A4 priority/actor-list reset invoked at $00128E.
 * No actor allocation, enemy spawning, or gameplay scheduler is implied.
 * The next original call is $001298 -> $00B8FC, whose status callbacks
 * ($057E0C, $057EC4 and $001D46) are not yet connected as a group.
 * Writes are made to the supplied private transaction's ZTBus only. */
int zt_native_campaign_postload_1256_1294_r152(const uint8_t *rom,
                              size_t rom_size,const ZTBus *bus,ZTGridR6 *grid);

/* Original $01E0DE..$01E0F9 animation queue reset.  This is the helper
 * called at $0012B0, AFTER a second $0133A4 reset and the missing
 * $00B8FC status path; it must not be invoked early in the live handoff. */
int zt_native_campaign_anim_queue_reset_e0de_r152(const ZTBus *bus);
#endif
