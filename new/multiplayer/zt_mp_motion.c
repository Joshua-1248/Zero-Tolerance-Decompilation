#include "zt_mp_motion.h"
#include <string.h>
#include "../../original_c/player_corner_r12.h"
static unsigned w(const uint8_t*r,unsigned a){return (unsigned)r[a]*256u+r[a+1];}
static int sw(const uint8_t*r,unsigned a){unsigned v=w(r,a);return v>=32768u?(int)v-65536:(int)v;}
int zt_mp_motion_world(const uint8_t*r,const uint8_t*rom,size_t len,ZtMpMotionWorld*out){
    if(!r||!rom||!out||len<0xe33e||r[0x28fc]>=ZT_MP_LEVELS)return 0;
    unsigned ptr=w(r,0x1024)*65536u+w(r,0x1026);if(ptr<0xff0000u||ptr>0xfffc00u)return 0;
    ZtMpMotionWorld v={0};v.level=r[0x28fc];memcpy(v.grid,r+(ptr&65535u),1024);memcpy(v.property,r+0x7bc6,256);memcpy(v.shape,rom+0xe23e,256);
    for(unsigned i=0;i<512;i++){v.directions[i].x=w(rom,0x8124+4*i);v.directions[i].y=w(rom,0x8126+4*i);}
    *out=v;return 1;
}
int zt_mp_motion_actor(const uint8_t*r,ZtMpMotionActor*out){
    if(!r||!out||r[0x28fc]>=ZT_MP_LEVELS||w(r,0xdec)>=8192||w(r,0xdee)>=8192)return 0;
    ZtMpMotionActor a={0};a.level=r[0x28fc];ZTPlayerMotionR10*m=&a.motion.input_and_smoothing;ZTPlayerDisplacementR11*d=&a.motion.displacement;
    m->buttons=r[0x2e];m->previous_buttons=r[0x32];m->phase_counter=w(r,0xde2);m->character_variant=w(r,0x1030);
    m->vertical_motion=sw(r,0xe1a);m->scripted_motion=sw(r,0xe1c);m->motion_acceleration=sw(r,0xe20);m->scripted_timer=sw(r,0xe24);
    m->turn_target=sw(r,0xe80);m->turn_current=sw(r,0xe7e);m->forward_target=sw(r,0xe84);m->forward_current=sw(r,0xe82);m->lateral_target=sw(r,0xe88);m->lateral_current=sw(r,0xe86);
    m->heading=w(r,0xe04);m->direction_x=w(r,0xe00);m->direction_y=w(r,0xe02);
    d->x=sw(r,0xdec);d->y=sw(r,0xdee);d->residual_x=sw(r,0xdf0);d->residual_y=sw(r,0xdf2);d->forward_current=m->forward_current;d->lateral_current=m->lateral_current;d->direction_x=sw(r,0xe00);d->direction_y=sw(r,0xe02);
    if(m->heading>=512)return 0;
    *out=a;return 1;
}
static int proportion(int n,int span){int v=n*span/32767;return n&&!v?(n<0?-1:1):v;}
static int responsive(int current,int target,int lo,int hi){if(current<lo||current>hi||target<lo||target>hi)return current;int d=target-current;return current+(d>0?(d+1)/2:(d-1)/2);}
static int noclip_probe(void *ctx,int32_t x,int32_t y,uint8_t *shape){(void)ctx;(void)x;(void)y;*shape=0;return 0;}
int zt_mp_motion_command(const ZtMpMotionWorld*wld,ZtMpMotionActor*a,const ZtMpCommand *cmd){
    if(!cmd)return 0;
    uint8_t pad=cmd->pad&0x4f;
    if(!wld||!a||a->level!=wld->level||(pad&~0x4fu)||a->motion.input_and_smoothing.heading>=512)return 0;
    ZtMpMotionActor copy=*a;ZTPlayerMotionR10*m=&copy.motion.input_and_smoothing;ZTPlayerDisplacementR11*d=&copy.motion.displacement;
    if(d->x<0||d->x>=8192||d->y<0||d->y>=8192)return 0;
    m->buttons=pad;
    ZTMapCollisionR11 map={wld->grid,sizeof wld->grid,wld->property,wld->shape};
    if(zt_player_targets_r10(m,NULL,NULL))return 0;
    if((cmd->pad&0x80)&&!m->phase_counter){
        m->forward_target=proportion(cmd->forward,m->character_variant==3?(cmd->forward>=0?45:35):(cmd->forward>=0?40:20));
        m->lateral_target=proportion(cmd->lateral,40);m->turn_target=proportion(cmd->turn,16);
    }
    if(!m->phase_counter){
        if(cmd->flags&ZT_MP_CMD_QUICK_TURN){m->heading=(m->heading+256u)&511u;m->direction_x=wld->directions[m->heading].x;m->direction_y=wld->directions[m->heading].y;}
        if(cmd->flags&ZT_MP_CMD_DIRECT_YAW)m->turn_current=m->turn_target;
        if((cmd->flags&ZT_MP_CMD_RESPONSIVE)&&!m->vertical_motion&&!m->scripted_motion&&!m->motion_acceleration){m->forward_current=responsive(m->forward_current,m->forward_target,-35,45);m->lateral_current=responsive(m->lateral_current,m->lateral_target,-40,40);}
    }
    if(zt_player_smooth_r10(m,wld->directions))return 0;
    /* R10's semantic helper returns early while airborne. Retail $DC3A
     * skips turn acceleration but still integrates residual yaw at $DC74–94.
     * Correct this only in the new adapter, before original displacement. */
    if(m->vertical_motion>0&&m->turn_current){
        m->heading=(uint16_t)((m->heading+(uint16_t)m->turn_current)&511u);
        m->direction_x=wld->directions[m->heading].x;m->direction_y=wld->directions[m->heading].y;
    }
    d->forward_current=m->forward_current;d->lateral_current=m->lateral_current;
    d->direction_x=m->direction_x>=32768u?(int)m->direction_x-65536:m->direction_x;
    d->direction_y=m->direction_y>=32768u?(int)m->direction_y-65536:m->direction_y;
    int noclip=(cmd->flags&ZT_MP_CHEAT_NOCLIP)&&!m->phase_counter;
    ZTMoveOutcomeR11 result=zt_player_displacement_r11(d,noclip?noclip_probe:zt_map_probe_r11,&map);
    if(noclip&&result==ZT_R11_CONTINUE){if(d->x<256)d->x=256;if(d->x>7935)d->x=7935;if(d->y<256)d->y=256;if(d->y>7935)d->y=7935;}
    if(result==ZT_R11_INVALID||(result==ZT_R11_CONTINUE&&!noclip&&zt_player_corner_adjust_r12(d,&map))||d->x<0||d->x>=8192||d->y<0||d->y>=8192)return 0;
    m->previous_buttons=pad;*a=copy;return 1;
}

int zt_mp_motion_step(const ZtMpMotionWorld*w,ZtMpMotionActor*a,uint8_t pad){if(pad&~0x4f)return 0;ZtMpCommand c={.pad=pad};return zt_mp_motion_command(w,a,&c);}
