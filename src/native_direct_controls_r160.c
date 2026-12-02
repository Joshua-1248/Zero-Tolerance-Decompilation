#include "native_direct_controls_r160.h"
#include "native_game_r158.h"
#include <stdint.h>

static int16_t signed_word(const ZTCpu *c,unsigned o){
    uint16_t u=(uint16_t)(((uint16_t)c->ram[o]<<8)|c->ram[o+1u]);
    return (int16_t)u;
}
static void write_word(ZTCpu *c,unsigned o,int32_t value){
    uint16_t u=(uint16_t)value;
    c->ram[o]=(uint8_t)(u>>8);c->ram[o+1u]=(uint8_t)u;
}
/* R315: precondition the original ground movement ramp. Move halfway
 * toward the existing target (round toward target); the original $DCA0..DD0C
 * acceleration/braking and downstream collision are still executed. Do not
 * touch yaw, jump, crouch, external knockback, or scripted movement fields. */
static void r315_axis(ZTCpu *c,unsigned current,unsigned target,int lo,int hi){
    int32_t v=signed_word(c,current),t=signed_word(c,target);
    int32_t adjusted=zt_r315_axis_value(v,t,lo,hi);
    if(adjusted!=v)write_word(c,current,adjusted);
}
static void r315_move(ZTCpu *c,ZTR158Game *g){
    if(!g||!g->r315_responsive_movement||c!=&g->cpu||c->in_irq||
       !g->r315_real_campaign||g->head_valid<=0||g->vblanks-g->head_seen_vblank>=90u||
       signed_word(c,0x0DE2)||
       signed_word(c,0x0E1A)||signed_word(c,0x0E1C)||signed_word(c,0x0E20))return;
    /* Native targets already encode each character's original speed caps.
     * Preserve crouch halving and never accelerate outside the retail range. */
    r315_axis(c,0x0E82,0x0E84,-35,45);
    r315_axis(c,0x0E86,0x0E88,-40,40);
}
int zt_r315_movement_set(ZTR158Game *g,int enabled){
    if(!g||!g->thread_started)return -1;
    pthread_mutex_lock(&g->lock);
    if(g->state!=ZT_R158_AT_VBLANK){pthread_mutex_unlock(&g->lock);return -1;}
    g->r315_responsive_movement=!!enabled;
    pthread_mutex_unlock(&g->lock);return 0;
}
/* Track presses on every host VBlank, not just the original game tick.
 * At heavy scene loads that tick can be ~7-15 Hz. Pending actions survive
 * a press/release pair between two original motion updates. */
void zt_r160_sample_quick_turn(ZTR158Game *g,const ZTR160Motion *motion){
    if(!g||!motion)return;
    if(!motion->enabled){
        g->modern_prev_quick_turn=0;
        g->modern_quick_turn_pending=0;
        g->modern_prev_previous=g->modern_previous_pending=0;
        g->modern_prev_kick=g->modern_kick_pending=g->modern_kick_phase=0;
    }else{
        if(motion->quick_turn && !g->modern_prev_quick_turn)
            g->modern_quick_turn_pending=1;
        g->modern_prev_quick_turn=(uint8_t)(motion->quick_turn!=0);
        if(motion->previous&&!g->modern_prev_previous)g->modern_previous_pending=1;
        g->modern_prev_previous=!!motion->previous;
        if(motion->quick_kick&&!g->modern_prev_kick&&!g->modern_kick_phase)g->modern_kick_pending=1;
        g->modern_prev_kick=!!motion->quick_kick;
    }
}

/* Invoked after original $DAB8..$DBE1 pad target decoding, immediately before
 * the ORIGINAL $DBE2..$DD0F momentum/turn/jump/crouch motion routine.  This
 * overrides input targets and stick yaw speed, with optional R315 ground
 * momentum preconditioning. The original collision, height, motion ramp and
 * attack code still execute. */
void zt_r160_apply_motion(ZTCpu *c){
    ZTR158Game *g=(ZTR158Game *)c->user;
    const ZTR160Motion *m;
    int32_t forward,backward_speed;
    int jump_edge;
    if(!g||!g->modern_motion.enabled){if(g){g->modern_prev_jump=0;g->r300_analog_turn_last=0;r315_move(c,g);}return;}
    m=&g->modern_motion;
    jump_edge=m->jump&&!g->modern_prev_jump;
    g->modern_prev_jump=m->jump!=0;
    /* Original phase-gated script path ($DAB8), not player-controlled. */
    if(signed_word(c,0x0DE2)!=0){g->r300_analog_turn_last=0;return;}
    if(g->modern_quick_turn_pending){
        /* $FF0E04 is the original 0..511 player facing angle. A 180-degree
         * turn is +256 (mod 512); $DC84 subsequently rebuilds the original
         * direction vectors for collision, actors and the world renderer.
         * Do not emulate any Genesis pad buttons or gameplay ticks here. */
        uint16_t angle=(uint16_t)(((uint16_t)signed_word(c,0x0E04)+256u)&511u);
        write_word(c,0x0E04,angle);
        /* R164: the original only rebuilds the direction vectors at
         * $DC84..$DC94 when the smoothed turn amount $FF0E7E is nonzero
         * ($DC78 BEQ $DC9A).  A Quick Turn with no turn input would leave
         * $FF0E00/$FF0E02 pointing the old way: the raycast ($BC90, uses the
         * angle) and the wall/actor projection ($C9A8, uses the vectors)
         * then disagree and the view keeps the old facing.  Perform exactly
         * the original $DC84..$DC94 lookup: ROM $8124 + 4*angle. */
        write_word(c,0x0E00,(int32_t)zt_mem_rd16(c,0x8124u+4u*angle));
        write_word(c,0x0E02,(int32_t)zt_mem_rd16(c,0x8126u+4u*angle));
        g->modern_quick_turn_pending=0;
    }
    forward=signed_word(c,0x1030)==3?45:40;
    backward_speed=signed_word(c,0x1030)==3?35:20;
    int32_t turn=zt_r160_proportional(m->turn,16);
    write_word(c,0x0E80,turn);
    /* R300: the native $DC3C..$DC70 ramp is a no-op when current equals
     * target. Keep original heading integration and direction lookup.
     * A centered stick stops immediately, but digital buttons retain the
     * original ramp and release behavior (even with a controller connected). */
    if(m->turn_source==ZT_TURN_ANALOG ||
       (g->r300_analog_turn_last && m->turn_source==ZT_TURN_NEUTRAL && !m->turn))
        write_word(c,0x0E7E,turn);
    g->r300_analog_turn_last=(m->turn_source==ZT_TURN_ANALOG);
    write_word(c,0x0E84,m->forward>=0?
        zt_r160_proportional(m->forward,(int)forward):
        zt_r160_proportional(m->forward,backward_speed));
    /* Separate strafe input; does not block simultaneous forward movement. */
    write_word(c,0x0E88,zt_r160_proportional(m->lateral,40));
    /* Reconstruct the original effects of jump and crouch without fabricating
     * A+Up or A+Down input. Jump only on a new press, as the original does. */
    if(jump_edge && signed_word(c,0x0E1A)<=0){
        if(signed_word(c,0x0E1A)<0)write_word(c,0x0E1C,0);
        else {write_word(c,0x0E20,9);write_word(c,0x0E1A,0);}
    }
    if(m->crouch && !m->jump){
        write_word(c,0x0E1C,-16);write_word(c,0x0E24,30);
    }
    r315_move(c,g);
}
/* Pre-rotate twice backwards; the original native cycle rotates forwards once,
 * plays its selection sound and refreshes the actual selected item. */
int zt_r289_previous_prepare(ZTCpu *c){
    ZTR158Game *g=c?(ZTR158Game *)c->user:0;
    if(!g||!g->modern_motion.enabled||!g->modern_previous_pending||signed_word(c,0x0de2))return 0;
    g->modern_previous_pending=0;
    unsigned seen=0;uint8_t slots[5];
    for(unsigned i=0;i<5;i++){unsigned n=c->ram[0x104a+i];if(n>=5||(seen&(1u<<n)))return 0;seen|=1u<<n;slots[i]=(uint8_t)n;}
    for(unsigned i=0;i<5;i++)c->ram[0x104a+i]=slots[(i+3)%5];
    return 1;
}
/* Independent original kick sequence: bank-load tick, three original SAT
 * descriptor ticks, and recovery. Original contact on the first descriptor (counter 3). */
int zt_r289_weapon_action(ZTCpu *c){
    ZTR158Game *g=c?(ZTR158Game *)c->user:0;
    if(!g||!g->modern_motion.enabled)return 0;
    if(signed_word(c,0x0de2)||c->ram[0x1050]>14||g->head_valid<=0||g->vblanks-g->head_seen_vblank>=90u){g->modern_kick_phase=g->modern_kick_pending=0;return 0;}
    if(g->modern_kick_phase){
        if(++g->modern_kick_phase>4)g->modern_kick_phase=0;
        return g->modern_kick_phase==2?1:0;
    }
    if(!g->modern_kick_pending)return 0;
    g->modern_kick_pending=0;g->modern_kick_phase=1;
    return 2;
}
