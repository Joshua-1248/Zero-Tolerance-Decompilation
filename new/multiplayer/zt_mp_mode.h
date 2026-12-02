#ifndef ZT_MP_MODE_H
#define ZT_MP_MODE_H
#include "zt_multiplayer.h"
#include "zt_mp_hud.h"
#include "../../src/native_enhancements_r160.h"
typedef struct ZtMpMode ZtMpMode;
/* Host owns window, event pump, clock, settings and mode lifetime. No host I/O
 * or secondary main loop inside this module. Native adapters are transitional. */
int zt_mp_mode_supports_rom(const uint8_t *rom,size_t size);
ZtMpMode *zt_mp_mode_start(const uint8_t *rom,size_t size,const ZtMpSetup *,int expanded,int device,int volume,int muted);
void zt_mp_mode_stop(ZtMpMode *);
/* 1 committed, 0 ended, -1 rejected. */
int zt_mp_mode_tick(ZtMpMode *,const ZtMpCommand commands[ZT_MP_ACTORS]);
/* One host VBlank. Gameplay advances once per four; audio every VBlank. */
int zt_mp_mode_vblank(ZtMpMode *,const ZtMpCommand commands[ZT_MP_ACTORS]);
int zt_mp_mode_next_is_tick(const ZtMpMode *);
double zt_mp_mode_alpha(const ZtMpMode *,double);
void zt_mp_mode_pause(ZtMpMode *);
int zt_mp_mode_spy(ZtMpMode *,unsigned viewer,unsigned keys,unsigned pads,int allow);
void zt_mp_mode_options(ZtMpMode *,const ZTR160Enhancements *,int,int);
void zt_mp_mode_zoom_change(ZtMpMode *,unsigned,int);
void zt_mp_mode_zoom(ZtMpMode *,unsigned viewer);
void zt_mp_mode_interpolate(ZtMpMode *,int,double);
const ZtMpRenderView *zt_mp_mode_view(const ZtMpMode *,unsigned);
/* Read the most recently rendered composite without advancing or rerendering. */
int zt_mp_mode_last_frame(const ZtMpMode *,const uint32_t **,unsigned *,unsigned *);
/* Shared native completion, defeat or checkpoint uses a single viewport. */
int zt_mp_mode_cutscene(const ZtMpMode *);
/* First human with a private roster, or -1; multiple may be active. */
int zt_mp_mode_successor_viewer(const ZtMpMode *);
int zt_mp_mode_dm_choice(const ZtMpMode *,unsigned viewer);
int zt_mp_mode_private_successor(const ZtMpMode *,unsigned viewer);
int zt_mp_mode_frame(ZtMpMode *,const uint32_t **pixels,unsigned *w,unsigned *h);
unsigned zt_mp_mode_cheats(const ZtMpMode *,unsigned);
int zt_mp_mode_cheat_toggle(ZtMpMode *,unsigned,unsigned);
int zt_mp_mode_cheat_grant(ZtMpMode *,unsigned,unsigned);
int zt_mp_mode_cheat_kill(ZtMpMode *,unsigned);
void zt_mp_mode_pain_preferences(ZtMpMode *,uint64_t);
unsigned zt_mp_mode_audio_options_get(const ZtMpMode *);
int zt_mp_mode_audio_options_set(ZtMpMode *,unsigned);
#endif
