#ifndef ZT_NATIVE_CONTROLS_R159_H
#define ZT_NATIVE_CONTROLS_R159_H
#include <stdint.h>
#include <stddef.h>
#include "native_host_gamepad_r151.h"
#include "native_direct_controls_r160.h"
/* Host-only binding layout. Original mode keeps the three-button Sega pad.
 * Modern mode feeds independent analog movement targets to original movement
 * code and retains B/C/Start for fire, item cycle, and map/pause. */
enum {ZT_R159_ORIGINAL=0,ZT_R159_MODERN=1};
enum {ZT_R159_FORWARD,ZT_R159_BACKWARD,ZT_R159_STRAFE_LEFT,
      ZT_R159_STRAFE_RIGHT,ZT_R159_TURN_LEFT,ZT_R159_TURN_RIGHT,
      ZT_R159_JUMP,ZT_R159_CROUCH,ZT_R159_FIRE,ZT_R159_NEXT,
      ZT_R159_MAP,ZT_R159_QUICK_TURN,ZT_R159_PREVIOUS,ZT_R159_QUICK_KICK,ZT_R159_QUICKSAVE,ZT_R159_QUICKLOAD,ZT_R159_ZOOM_IN,ZT_R159_ZOOM_OUT,
      ZT_R159_TOGGLE_FLASHLIGHT,ZT_R159_TOGGLE_NIGHT_VISION,ZT_R159_TOGGLE_BIO_SCANNER,ZT_R159_TOGGLE_SELECTED,ZT_R159_ACTIONS};
typedef struct {
    int scheme;
    unsigned long key[ZT_R159_ACTIONS]; /* X11 KeySym; 0 = unbound */
    int pad[ZT_R159_ACTIONS];             /* AVP button/axis binding tokens */
    int move_x_axis,move_y_axis,look_x_axis;
    int deadzone_percent;
} ZTR159Controls;
/* One press event, even for a tap completed between device polls. */
unsigned zt_r368_pad_edge(const ZTHostGamepadR151 *pad,int token,unsigned *held);
void zt_r159_controls_defaults(ZTR159Controls *c);
const char *zt_r159_action_name(unsigned action);
int zt_r159_controls_load(ZTR159Controls *c,const char *path);
int zt_r159_controls_save(const ZTR159Controls *c,const char *path);
void zt_r160_modern_sample(const ZTR159Controls *c,
             const unsigned char pressed[ZT_R159_ACTIONS],
             const ZTHostGamepadR151 *pad, ZTR160Motion *motion, uint8_t *genesis_bits);
uint8_t zt_r159_modern_bits(const ZTR159Controls *c,
             const unsigned char pressed[ZT_R159_ACTIONS],
             const ZTHostGamepadR151 *pad);
#endif
