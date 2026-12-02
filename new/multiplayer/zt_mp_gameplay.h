#ifndef ZT_MP_GAMEPLAY_H
#define ZT_MP_GAMEPLAY_H
#include "zt_mp_combat.h"
#include "zt_mp_tile_events.h"
#include "../../src/native_present_r158.h"
/* Scoped native movement + tile stage on a detached level and member RAM.
 * These functions are called inside the combat transaction; they MUST NOT
 * be called with live RAM. No device writes. Only normal 16-floor grids.
 */
int zt_mp_gameplay_command(uint8_t *,uint8_t *,const uint8_t *,size_t,unsigned,const ZtMpCommand *,ZtMpTileResult *);
int zt_mp_gameplay_move(uint8_t *world,uint8_t *member,const uint8_t *rom,size_t len,unsigned id,uint8_t pad,ZtMpTileResult *out);
int zt_mp_world_doors(uint8_t *, const ZtMpActorLife *, const ZtMpActorPeer [ZT_MP_ACTORS], ZtMpCombatResult *);
int zt_mp_world_doors_rom(uint8_t *, const ZtMpActorLife *, const ZtMpActorPeer [ZT_MP_ACTORS], ZtMpCombatResult *,const uint8_t *,size_t);
/* Native floor travel and entry state. Updates only participant scratch. */
int zt_mp_floor_step(const uint8_t *world,uint8_t *member,unsigned *sound);
int zt_mp_floor_step_rom(const uint8_t *world,uint8_t *member,const uint8_t *rom,size_t len,unsigned *sound);
/* Co-op transaction only: on changed floor, finish entry after progression. */
int zt_mp_floor_travel_rom(const uint8_t *,uint8_t *,const uint8_t *,size_t,unsigned *);
int zt_mp_floor_entry_rom(const uint8_t *,uint8_t *,const uint8_t *,size_t,unsigned *);
/* The backend's input-driven tick. Movement/tile effects and combat share
 * one commit boundary. Unsupported commands do not mutate anything. */
int zt_mp_gameplay_coordinator_tick(void *,void *,uint64_t,void *const *,const ZtMpCommand *,uint64_t);
int zt_mp_gameplay_tick(uint8_t *,ZtMpActorLife *,ZtMpActorClock *,uint64_t,uint64_t,ZtMpCombatMember [ZT_MP_ACTORS],const ZtMpCommand [ZT_MP_ACTORS],const uint8_t *,size_t,ZtMpNativeHit,void *,ZtMpCombatResult *);
/* Original $1E0FA radio text and speech sequencer. The text-only entry
 * remains for historical fixtures; live lifecycle uses the voice journal. */
int zt_mp_radio_tick(uint8_t *,const uint8_t *,size_t,uint16_t [36],unsigned *);
int zt_mp_radio_tick_voice(uint8_t *,const uint8_t *,size_t,uint16_t [36],unsigned *,ZtMpRadioVoice *);
int zt_mp_camera_begin(uint8_t *,const uint8_t *,size_t,unsigned *);
int zt_mp_camera_end(uint8_t *,const uint8_t *,size_t);
void zt_mp_death_camera_tick(uint8_t *,const uint8_t *,int newly_dead);
void zt_mp_camera_pose(const uint8_t *,ZTR158Pose *);
/* Previous, if present, is the preceding displaced presentation pose. */
void zt_mp_camera_visual_pose(const uint8_t *,const ZTR158Pose *,double,ZTR158Pose *);
#endif
