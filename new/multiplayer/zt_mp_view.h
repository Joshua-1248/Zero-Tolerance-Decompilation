#ifndef ZT_MP_VIEW_H
#define ZT_MP_VIEW_H
#include "zt_mp_combat.h"
#include "../../src/native_present_r158.h"
/* R389 viewport only: original initialized same-level/floor VDP scene,
 * authoritative world RAM and an independently selected participant pose.
 * No player HUD, weapon sprite, remote-player sprites or audio device.
 * Call while the source runtime is parked. The output is viewer-owned. */
int zt_mp_native_view(const ZTR158Game *source,const ZtMpCombatWorld *world,const ZtMpCombatMember *subject,uint32_t pixels[256*80],ZtMpFrame *out);
#endif
