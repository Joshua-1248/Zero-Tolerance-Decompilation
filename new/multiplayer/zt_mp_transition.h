#ifndef ZT_MP_TRANSITION_H
#define ZT_MP_TRANSITION_H
#include <stdint.h>
/* R446: pure preview of original $1728..$173E and $1A48 dispatch.
 * This does NOT execute $1A40 (display/audio/region/roster lifecycle).
 * Do not use this preview as authority to advance a multiplayer session. */
typedef enum {
    ZT_MP_TRANSITION_NONE=0,
    ZT_MP_TRANSITION_CAMPAIGN=0x1a5a,
    ZT_MP_TRANSITION_MODE3=0x1ac4,
    ZT_MP_TRANSITION_OTHER=0x1ad6
} ZtMpTransitionBranch;
typedef struct {
    uint16_t countdown, request;
    ZtMpTransitionBranch branch;
} ZtMpTransitionPreview;
static inline ZtMpTransitionPreview zt_mp_transition_preview(uint16_t countdown,uint16_t request,uint16_t mode){
    if(countdown&&!--countdown)request=1;
    ZtMpTransitionPreview p={countdown,request,ZT_MP_TRANSITION_NONE};
    if(request)p.branch=mode==0?ZT_MP_TRANSITION_CAMPAIGN:mode==3?ZT_MP_TRANSITION_MODE3:ZT_MP_TRANSITION_OTHER;
    return p;
}
/* Original explicit writes to the transition words, not inferred deaths.
 * Actor traces use these addresses to recognize writes even if a callback
 * overwrites 15 with 15. The list also includes non-actor producers. */
static inline unsigned zt_mp_transition_producer(uint32_t pc){
    switch(pc){
    case 0x18e5c:case 0x1933c:case 0x1a696:case 0x1c5f8:return 0x2724;
    case 0xd66:case 0xd78:case 0xd48:case 0xe634:return 0x2722;
    default:return 0;
    }
}
/* Only these three writes are inside scheduled actor death callbacks. */
static inline int zt_mp_transition_actor_producer(uint32_t pc){
    return pc==0x18e5c||pc==0x1933c||pc==0x1a696;
}
/* Host-only pending state. Rearm even when a new write repeats 15.
 * Caller invokes exactly once after successful co-op frame stages. */
static inline ZtMpTransitionPreview zt_mp_transition_actor_tail(ZtMpTransitionPreview old,unsigned writes,uint16_t timer,uint16_t mode){
    return zt_mp_transition_preview(writes?timer:old.countdown,old.request,mode);
}
/* R448: capture native CRAM uploads on private state; no live side effects. */
#define ZT_MP_FADE_MAX_FIELDS 64u
typedef struct { uint16_t field, colors[64]; } ZtMpFadeFrame;
typedef struct { unsigned fields, count; ZtMpTransitionBranch branch; ZtMpFadeFrame frame[ZT_MP_FADE_MAX_FIELDS]; } ZtMpFadePlan;
int zt_mp_transition_capture(const uint8_t *ram,const uint8_t *rom,unsigned rom_len,uint16_t request,ZtMpFadePlan *out);
/* R449: exact native five-slot campaign serialization, before checkpoint encoding. */
typedef struct { uint8_t kinds[5], quantities[5], health; } ZtMpCampaignInventory;
int zt_mp_campaign_inventory_capture(const uint8_t *ram,const uint8_t *rom,unsigned rom_len,ZtMpCampaignInventory *out);
/* R450: capture the original region-completion checkpoint before $58048.
 * Does not advance the objective or load a region. Native format is lossy. */
typedef struct { ZtMpCampaignInventory inventory; uint8_t checkpoint[9], completed_level; } ZtMpCampaignCheckpoint;
int zt_mp_campaign_checkpoint_capture(const uint8_t *ram,const uint8_t *rom,unsigned rom_len,ZtMpCampaignCheckpoint *out);
/* R451: private preparation of $1A9C..$1AC0 and original $E78.
 * Separate checkpoint from native loader bytes; no session commit.
 * On final completion, loader_valid is zero, next_region remains 2. */
typedef struct {
    ZtMpCampaignCheckpoint checkpoint;
    uint16_t next_region, entry_pc;
    uint8_t loader_valid, loader_bytes[12]; /* $28F1..$28FC */
} ZtMpCampaignRegionPlan;
int zt_mp_campaign_region_plan(const uint8_t *ram,const uint8_t *rom,unsigned rom_len,ZtMpCampaignRegionPlan *out);
/* R452: execute $102C..$1134 on private RAM, stopping before $1136.
 * Requires an R451 next-region plan. Produces a staged RAM image, not a
 * playable world. Output must be disjoint from input RAM, ROM and plan. */
int zt_mp_campaign_region_load_prefix(const uint8_t *ram,const uint8_t *rom,unsigned rom_len,const ZtMpCampaignRegionPlan *plan,uint8_t *out_ram);
/* R453: extend the prefix through the native reverse tile index at $1136..$1150.
 * Still private and not sufficient to start a live region. */
int zt_mp_campaign_region_load_metadata(const uint8_t *ram,const uint8_t *rom,unsigned rom_len,const ZtMpCampaignRegionPlan *plan,uint8_t *out_ram);
#endif
