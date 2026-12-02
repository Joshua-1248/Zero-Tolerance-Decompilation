#include "zt_mp_tile_events.h"
#include <string.h>
static unsigned w(const uint8_t*r,unsigned a){return (unsigned)r[a]*256u+r[a+1];}
static uint32_t l(const uint8_t*r,unsigned a){return (uint32_t)w(r,a)*65536u+w(r,a+2);}
static int sw(const uint8_t*r,unsigned a){unsigned x=w(r,a);return x>=32768u?(int)x-65536:(int)x;}
int zt_mp_tile_world(const uint8_t*r,const uint8_t*rom,size_t len,ZtMpTileWorld*out){
    if(!r||!out)return 0;
    ZtMpTileWorld v={0};
    if(!zt_mp_motion_world(r,rom,len,&v.geometry))return 0;
    v.grid_bus_address=l(r,0x1024);uint32_t end=l(r,0xec2);
    if(end<ZT_EVENT_QUEUE_START_R14||end>ZT_EVENT_QUEUE_END_R14||(end-ZT_EVENT_QUEUE_START_R14)%14u)return 0;
    v.record_count=(end-ZT_EVENT_QUEUE_START_R14)/14u;
    v.replacement[0]=r[0x62f3];v.replacement[1]=r[0x62f4];v.fallback=r[0xccd6];v.map_changed=w(r,0xeb8);
    for(size_t i=0;i<v.record_count;i++){
        unsigned a=0xec6u+14u*(unsigned)i;
        v.records[i]=(ZTMapMutationRecordR14){l(r,a),w(r,a+4),w(r,a+6),w(r,a+8),w(r,a+10),r[a+12],r[a+13]};
    }
    *out=v;return 1;
}
int zt_mp_tile_actor(const uint8_t*r,ZtMpTileActor*out){
    ZtMpTileActor a={0};if(!out||!zt_mp_motion_actor(r,&a.actor))return 0;
    a.boundary_gate=sw(r,0x116e);*out=a;return 1;
}
static void changed(void*p,uint32_t a,uint8_t old,uint8_t next){ZtMpTileResult*r=p;r->changed=1;r->address=a;r->before=old;r->after=next;}
static void sound(void*p,uint16_t id){((ZtMpTileResult*)p)->sound=id;}
int zt_mp_tile_event(ZtMpTileWorld*wld,ZtMpTileActor*a,unsigned id,ZtMpTileResult*out){
    if(!wld||!a||!out||id>=ZT_MP_ACTORS||a->actor.level!=wld->geometry.level||wld->geometry.level>=ZT_MP_LEVELS||wld->record_count>ZT_EVENT_RECORD_CAPACITY_R14||wld->grid_bus_address<0xff0000u||wld->grid_bus_address>0xfffc00u)return ZT_TILE_INVALID;
    ZtMpTileActor v=*a;ZTPlayerMotionR10*m=&v.actor.motion.input_and_smoothing;ZTPlayerDisplacementR11*d=&v.actor.motion.displacement;
    if(d->x<0||d->x>=8192||d->y<0||d->y>=8192)return ZT_TILE_INVALID;
    /* R14 validates neighbor indices and queue capacity before mutation.
     * Work on a detached copy so rejection cannot partially change either owner. */
    ZtMpTileWorld next=*wld;ZtMpTileResult res={0};
    ZTMapCollisionR11 map={next.geometry.grid,sizeof next.geometry.grid,next.geometry.property,next.geometry.shape};
    ZTTileEventStateR13 s={d->x,d->y,m->vertical_motion,m->scripted_motion,m->motion_acceleration,m->forward_current,m->lateral_current,d->residual_x,d->residual_y,v.boundary_gate};
    ZTTileEventWorldR14 e={0};e.map=&map;e.mutable_grid=next.geometry.grid;e.grid_bus_address=next.grid_bus_address;e.fallback_tile=&next.fallback;e.event11_replacement=next.replacement[0];e.event12_replacement=next.replacement[1];e.player_slot=(uint8_t)id;e.map_changed=next.map_changed;e.record_count=next.record_count;
    memcpy(e.records,next.records,sizeof e.records);e.on_change=changed;e.on_sound=sound;e.hook_context=&res;
    int r=zt_tile_event_dispatch_r14(&s,&e,&res.selection);
    if(r<0||s.x<0||s.x>=8192||s.y<0||s.y>=8192)return ZT_TILE_INVALID;
    d->x=s.x;d->y=s.y;m->vertical_motion=s.vertical_motion;m->scripted_motion=s.scripted_motion;m->motion_acceleration=s.motion_acceleration;
    d->forward_current=m->forward_current=s.forward_current;d->lateral_current=m->lateral_current=s.lateral_current;d->residual_x=s.residual_x;d->residual_y=s.residual_y;
    next.record_count=e.record_count;next.map_changed=e.map_changed;memcpy(next.records,e.records,sizeof next.records);
    *wld=next;*a=v;*out=res;return r;
}
int zt_mp_tile_take(ZtMpTileWorld*w,ZTMapMutationRecordR14*out,size_t n){
    if(!w||w->record_count>ZT_EVENT_RECORD_CAPACITY_R14||n>w->record_count||(n&&!out))return 0;
    if(n){memcpy(out,w->records,n*sizeof *out);memmove(w->records,w->records+n,(w->record_count-n)*sizeof *out);w->record_count-=n;memset(w->records+w->record_count,0,n*sizeof *out);}return 1;
}
