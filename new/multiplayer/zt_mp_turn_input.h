#ifndef ZT_MP_TURN_INPUT_H
#define ZT_MP_TURN_INPUT_H
#include "zt_multiplayer.h"
#include "../../src/native_direct_controls_r160.h"
/* Analog ownership must survive neutral host samples between gameplay ticks.
 * Digital input takes ownership back only when the simulation consumes it. */
static inline unsigned zt_mp_turn_input(unsigned *analog,const ZTR160Motion *motion,int commit){
    unsigned current=*analog;
    if(motion->turn_source==ZT_TURN_ANALOG)current=1;
    else if(motion->turn_source==ZT_TURN_DIGITAL)current=0;
    if(commit)*analog=current;
    return current?ZT_MP_CMD_DIRECT_YAW:0;
}
#endif
