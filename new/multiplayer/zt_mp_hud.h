#ifndef ZT_MP_HUD_H
#define ZT_MP_HUD_H
#include "zt_mp_view.h"
/* R392 native HUD subset on private copies: shared raster and automap,
 * participant health, five native inventory slots and map marker. The
 * saved character chassis is reused; weapon/remote sprites are not drawn.
 * On failure no output or original state changes. */
int zt_mp_sat_finish(uint8_t *,unsigned count);
int zt_mp_sat_transfer(ZTNativeMenuVDP *,const uint8_t *,unsigned count);
int zt_mp_view_environment(uint8_t *,const uint8_t *,size_t,ZTNativeMenuVDP *,unsigned,int);
int zt_mp_hud_vdp(const ZTR158Game *,const ZtMpCombatWorld *,const ZtMpCombatMember *,unsigned phase,ZTNativeMenuVDP *);
int zt_mp_hud_frame(const ZTR158Game *,const ZtMpCombatWorld *,const ZtMpCombatMember *,unsigned phase,uint32_t pixels[320*224],ZtMpFrame *);
/* Zoom 0..-5 uses the original-style R388 zoom renderer; -5 = 32x32. */
int zt_mp_hud_frame_zoom(const ZTR158Game *,const ZtMpCombatWorld *,const ZtMpCombatMember *,unsigned phase,int zoom,uint32_t pixels[320*224],ZtMpFrame *);
int zt_mp_hud_weapon_apply(ZTNativeMenuVDP *,const uint8_t *,size_t,const ZtMpWeaponEvent *);
int zt_mp_hud_frame_weapon(const ZTR158Game *,const ZtMpCombatWorld *,const ZtMpCombatMember *,unsigned,int,const ZtMpWeaponEvent *,uint32_t pixels[320*224],ZtMpFrame *);
int zt_mp_link_render_peers(uint8_t *,const ZtMpCombatMember *,const ZtMpCombatMember *const [36],uint64_t);
#include "../../src/native_enhancements_r160.h"
#include "../../src/native_automap_smooth_r352.h"
int zt_mp_coop_map_markers(ZTR352Markers *,const ZTNativeMenuVDP *,const uint8_t *,size_t,const ZtMpCombatMember *,const ZtMpCombatMember *const [36],uint64_t,unsigned,ZTR352Point,unsigned);
typedef struct {
    ZTNativeMenuVDP vdp;
    ZTR206WallTrace walls;
    ZTR158Pose pose;
    uint8_t raster[10240],protect[10240],palette[320*224],under[320*224];
    /* R472: exact private native raster input, including projected peers. */
    uint8_t scene_ram[65536];
    uint16_t owner[320*224];
    uint32_t raw[320*224],base[320*224],dither_map[320*224];
    uint32_t map_pixels[256u*256u]; ZTR352Markers map_markers;
    unsigned map_valid,map_cells,map_smooth,kick_phase;
    unsigned valid,trace_valid,subject,level,floor;
    uint64_t tick;
    /* Palette-63 winning pixels in the native HUD before the clipped weapon pass. */
    unsigned hud_flash_valid; uint8_t hud_flash[320*224];
} ZtMpRenderView;
/* Optional visual pose already includes native walking displacement. */
int zt_mp_hud_frame_roster_view(const ZTR160Enhancements *,const ZTR158Game *,const ZtMpCombatWorld *,const ZtMpCombatMember *,unsigned,int,const ZtMpWeaponEvent *,const ZtMpCombatMember *const [36],uint64_t,uint32_t [320*224],ZtMpFrame *,ZtMpRenderView *,const ZTR158Pose *);
int zt_mp_hud_frame_roster_options(const ZTR160Enhancements *,const ZTR158Game *,const ZtMpCombatWorld *,const ZtMpCombatMember *,unsigned,int,const ZtMpWeaponEvent *,const ZtMpCombatMember *const [36],uint64_t,uint32_t [320*224],ZtMpFrame *);
int zt_mp_hud_frame_roster(const ZTR158Game *,const ZtMpCombatWorld *,const ZtMpCombatMember *,unsigned,int,const ZtMpWeaponEvent *,const ZtMpCombatMember *const [36],uint64_t,uint32_t [320*224],ZtMpFrame *);
/* HD HUD matches the neutral reference, but never overwrites native flash pixels. */
#include "../../src/native_hud_assets_r275.h"
size_t zt_mp_hud_draw_hd(const ZtMpRenderView *,const ZTR274Hud *,const ZTR275Hud *,const uint8_t *,size_t,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,ZTR274HudPixel,void *);
#endif
