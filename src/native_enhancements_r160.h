#ifndef ZT_NATIVE_ENHANCEMENTS_R160_H
#define ZT_NATIVE_ENHANCEMENTS_R160_H
#include <stddef.h>
#include <stdint.h>
typedef struct {
    int stabilize_frame_rate;
    int window_resolution_3d;
    int remove_vertical_striping;
    int smooth_gradients;
    int disable_player_knockback;
    int skip_intro_parts;
    int high_resolution_hud; /* legacy configuration */
    unsigned hd_texture_mask;
    int hd_texture_mask_set;
    int quick_kick;
    int remove_checkerboarding;
    int extended_inventory;
    int responsive_movement;
    int smooth_automap;
} ZTR160Enhancements;
enum {ZT_HD_HUD=1u, ZT_HD_WEAPONS=2u, ZT_HD_SPRITES=4u, ZT_HD_WALLS=8u,
      ZT_HD_RETIRED_PLANES=16u, ZT_HD_SCENERY=32u, ZT_HD_TITLE=64u, ZT_HD_ALL=111u,
      ZT_HD_WORLD=ZT_HD_SPRITES|ZT_HD_WALLS|ZT_HD_SCENERY};
static inline unsigned zt_r288_hd_mask(const ZTR160Enhancements *e){
    return e->hd_texture_mask_set?e->hd_texture_mask&ZT_HD_ALL:(e->high_resolution_hud?ZT_HD_ALL:0u);
}
static inline int zt_r290_geometry(const ZTR160Enhancements *e){return e->window_resolution_3d||!!(zt_r288_hd_mask(e)&ZT_HD_WORLD);}
/* Gradients can use the same trace/worker without enabling geometry reconstruction. */
static inline int zt_r288_high3d(const ZTR160Enhancements *e){return zt_r290_geometry(e)||e->smooth_gradients||e->remove_checkerboarding;}
void zt_r160_enhancements_defaults(ZTR160Enhancements *e);
int zt_r160_enhancements_load(ZTR160Enhancements *e,const char *path);
int zt_r160_enhancements_save(const ZTR160Enhancements *e,const char *path);
/* Host presentation only. Only the original 3D viewport is modified.
 * Never touches the native game RAM/VDP or the HUD. */
void zt_r160_enhance_view(const ZTR160Enhancements *e,
                         uint32_t *rgb,unsigned stride,unsigned width,unsigned height);
#endif
