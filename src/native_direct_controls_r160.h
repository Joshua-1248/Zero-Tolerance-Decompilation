#ifndef ZT_NATIVE_DIRECT_CONTROLS_R160_H
#define ZT_NATIVE_DIRECT_CONTROLS_R160_H
#include <stdint.h>
enum { ZT_TURN_NEUTRAL=0, ZT_TURN_ANALOG=1, ZT_TURN_DIGITAL=2 };
/* True analog motion targets in signed full-travel units, independent of
 * Genesis pad buttons. No synthesized A+direction combinations. */
typedef struct {
    int16_t forward, lateral, turn; /* -32767 to 32767 */
    uint8_t jump, crouch, quick_turn, enabled;
    uint8_t previous, quick_kick;
    uint8_t turn_source; /* distinguishes stick from digital turning */
} ZTR160Motion;
/* Shared signed axis scaling; each cartridge supplies its own caps. */
static inline int32_t zt_r160_proportional(int value,int span){
 if(value < -32767)value=-32767;
 if(value > 32767)value=32767;
 int32_t scaled=(value*span)/32767;
 return value&&!scaled?(value<0?-1:1):scaled;
}
/* Optional R315 ground-axis preconditioning (round halfway toward target).
 * Caller verifies script/stance conditions; never replaces native smoothing. */
static inline int32_t zt_r315_axis_value(int32_t v,int32_t t,int lo,int hi){
 if(v<lo||v>hi||t<lo||t>hi)return v;
 int32_t d=t-v;
 return v+(d>0?(d+1)/2:(d<0?(d-1)/2:0));
}
struct ZTCpu;
struct ZTR158Game;
/* Sample at 60 Hz VBlank, then consume the press in the original update. */
void zt_r160_sample_quick_turn(struct ZTR158Game *g,const ZTR160Motion *motion);
int zt_r315_movement_set(struct ZTR158Game *g,int enabled);
void zt_r160_apply_motion(struct ZTCpu *cpu);
int zt_r289_previous_prepare(struct ZTCpu *cpu);
int zt_r289_weapon_action(struct ZTCpu *cpu);
#endif
