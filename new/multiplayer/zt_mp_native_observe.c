#include "zt_mp_native_observe.h"
#include "../../src/native_game_r158.h"
#include <string.h>
static unsigned word(const uint8_t*r,unsigned a){return (unsigned)r[a]*256u+r[a+1];}
static int signedword(unsigned v){return v>=32768u?(int)v-65536:(int)v;}
static int magnitude(int v){return v<0?-v:v;}
int zt_mp_native_observe(const ZTR158Game *g,ZtMpNativeObservation *out){
    if(!g||!out||g->state!=ZT_R158_AT_VBLANK||!g->head_valid||!g->r315_real_campaign||!zt_r164_in_gameplay(g)||g->cpu.fault||!g->cpu.rom||g->cpu.rom_len<0xe33eu)return 0;
    const uint8_t*r=g->head_ram,*rom=g->cpu.rom;
    unsigned level=r[0x28fc],ptr=word(r,0x1024)*65536u+word(r,0x1026);
    if(level>=ZT_MP_LEVELS||level!=g->ram[0x28fc]||ptr<0xff0000u||ptr>0xfffc00u)return 0;
    ZtMpNativeObservation o={0};o.tick=g->ticks;o.vblank=g->head_seen_vblank;o.world.level=level;
    ZtMpNativePlayer*p=&o.player;
    p->x=word(r,0xdec);p->y=word(r,0xdee);p->heading=word(r,0xe04)&511u;
    if(p->x>=8192||p->y>=8192)return 0;
    p->health=word(r,0xde4);p->phase=word(r,0xde2);p->variant=word(r,0x1030);p->turn_velocity=word(r,0xe7e);
    for(unsigned i=0;i<5;i++){p->kind[i]=word(r,0x1036 + 4*i);p->amount[i]=word(r,0x1038 + 4*i);p->selected[i]=r[0x104a + i];p->special[i]=word(r,0x105e + 2*i);}
    p->active_attribute=r[0x1051];
    memcpy(o.world.cell,r+(ptr&65535u),1024);
    for(unsigned i=0;i<1024;i++){
        unsigned prop=r[0x7bc6 + o.world.cell[i]],shape=rom[0xe23e + prop];
        o.world.property[i]=(uint8_t)prop;o.world.shape[i]=(uint8_t)shape;
        /* Shape >= 6 can have scripted material behavior. Do not route through
         * these or diagonal partial walls until native interactions are modeled. */
        o.world.passable[i]=(uint8_t)(shape==0||prop==0);
    }
    *out=o;return 1;
}
int zt_mp_native_walk(ZtMpNativePilot*s,const ZtMpNativeObservation*o,const uint8_t*rom,size_t len,unsigned goal,ZtMpCommand*c){
    if(!c)return 0;
    *c=(ZtMpCommand){0};
    if(!s||!o||!rom||len<0x8924||goal>=1024||o->world.level>=ZT_MP_LEVELS||o->player.x>=8192||o->player.y>=8192||o->player.phase||!o->player.health){if(s)s->valid=0;return 0;}
    unsigned from=(o->player.y>>8)*32+(o->player.x>>8);
    uint8_t passable[1024];memcpy(passable,o->world.passable,sizeof passable);
    /* A player can spawn on a scripted but collision-free tile. Allow exit
     * from that tile, not planning entry to other scripted tiles. */
    if(o->world.shape[from]>=6)passable[from]=1;
    if(!passable[from]||!passable[goal]){s->valid=0;return 0;}
    if(!s->valid||s->level!=o->world.level||s->goal!=goal||s->waypoint>=1024||!o->world.passable[s->waypoint]){
        s->valid=0;if(!zt_mp_bot_route(passable,from,goal,1024,&s->waypoint))return 0;
        s->valid=1;s->level=o->world.level;s->goal=goal;
    }
    int dx=(int)(s->waypoint%32*256+128)-o->player.x,dy=(int)(s->waypoint/32*256+128)-o->player.y;
    if(magnitude(dx)<=48&&magnitude(dy)<=48){
        if(s->waypoint==goal){s->valid=0;return 2;}
        if(!zt_mp_bot_route(passable,from,goal,1024,&s->waypoint)){s->valid=0;return 0;}
        dx=(int)(s->waypoint%32*256+128)-o->player.x;dy=(int)(s->waypoint/32*256+128)-o->player.y;
    }
    int best=-2147483647;unsigned heading=0;
    for(unsigned a=0;a<512;a++){int score=dx*signedword(word(rom,0x8124 + 4*a))+dy*signedword(word(rom,0x8126 + 4*a));if(score>best){best=score;heading=a;}}
    int error=(int)((heading+512u-o->player.heading+256u)&511u)-256;
    int velocity=signedword(o->player.turn_velocity);
    /* Native turn inertia decays after release. Aim against predicted residual
     * rotation and use only original left/right/up controls. */
    int predicted=error-velocity;
    if(predicted>12)c->pad=8;
    else if(predicted< -12)c->pad=4;
    else if(magnitude(error)<=24)c->pad=1;
    return 1;
}
