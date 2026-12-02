#ifndef ZT_BZT_MODERN_R549_H
#define ZT_BZT_MODERN_R549_H
#include "native_direct_controls_r160.h"
#include "player_controls_r10.h"
#include <string.h>
typedef struct { ZTR160Motion motion; unsigned jump_pending,turn_pending,previous_pending,analog_last,responsive,kick_pending,kick_phase; } BZTModernInput;
static inline void bzt_modern_sample(BZTModernInput *s,const ZTR160Motion *m){
 if(!m||!m->enabled){
  /* Host focus loss/menu pause releases input, not an active animation. */
  unsigned responsive=s->responsive,kick_phase=s->kick_phase;
  memset(s,0,sizeof *s);s->responsive=responsive;s->kick_phase=kick_phase;return;
 }
 if(m->quick_kick&&!s->motion.quick_kick&&!s->kick_phase)s->kick_pending=1;
 if(m->jump&&!s->motion.jump)s->jump_pending=1;
 if(m->quick_turn&&!s->motion.quick_turn)s->turn_pending=1;
 if(m->previous&&!s->motion.previous)s->previous_pending=1;
 s->motion=*m;
}
static inline int bzt_modern_targets(BZTModernInput *s,ZTPlayerMotionR10 *m){
 if(!s||!s->motion.enabled)return 0;
 if(m->phase_counter){s->analog_last=0;s->jump_pending=s->turn_pending=s->previous_pending=0;return 0;}
 const ZTR160Motion *in=&s->motion;
 m->forward_target=zt_r160_proportional(in->forward,in->forward>=0?(m->character_variant==3?45:40):(m->character_variant==3?35:20));
 m->lateral_target=zt_r160_proportional(in->lateral,60);
 m->turn_target=zt_r160_proportional(in->turn,40);
 if(s->jump_pending&&m->vertical_motion<=0){
  if(m->vertical_motion<0)m->scripted_motion=0;
  else {m->motion_acceleration=9;m->vertical_motion=0;}
 }
 s->jump_pending=0;
 if(in->crouch&&!in->jump){m->scripted_motion=-16;m->scripted_timer=30;}
 int direct=in->turn_source==ZT_TURN_ANALOG||(s->analog_last&&in->turn_source==ZT_TURN_NEUTRAL&&!in->turn);
 s->analog_last=in->turn_source==ZT_TURN_ANALOG;
 return direct;
}
#endif
