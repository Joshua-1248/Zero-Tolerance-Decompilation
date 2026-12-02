#include "zt_mp_gameplay.h"
#include <string.h>
#include <stdlib.h>
#include "../../src/native_game_r158.h"
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t) __attribute__((weak));
static void word(uint8_t *r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static void lng(uint8_t *r,unsigned a,uint32_t v){word(r,a,v>>16);word(r,a+2,v);}
static void publish(uint8_t *r,const ZtMpTileActor *a){
    const ZTPlayerMotionR10 *m=&a->actor.motion.input_and_smoothing;
    const ZTPlayerDisplacementR11 *d=&a->actor.motion.displacement;
    r[0x2e]=m->buttons;r[0x32]=m->previous_buttons;
    word(r,0xe1a,m->vertical_motion);word(r,0xe1c,m->scripted_motion);
    word(r,0xe20,m->motion_acceleration);word(r,0xe24,m->scripted_timer);
    word(r,0xe80,m->turn_target);word(r,0xe7e,m->turn_current);
    word(r,0xe84,m->forward_target);word(r,0xe82,m->forward_current);
    word(r,0xe88,m->lateral_target);word(r,0xe86,m->lateral_current);
    word(r,0xe04,m->heading);word(r,0xe00,m->direction_x);word(r,0xe02,m->direction_y);
    word(r,0xdec,d->x);word(r,0xdee,d->y);word(r,0xdf0,d->residual_x);word(r,0xdf2,d->residual_y);
    word(r,0x116e,a->boundary_gate);
}
/* Production runs the original SP motion AND tile event dispatcher. The
 * bridge commits only validated world writes; sound is routed by the host. */
typedef struct { ZtMpTileResult result; unsigned seen; } MotionTrace;
static _Thread_local MotionTrace *motion_trace;
static void motion_boundary(ZTCpu *c){
    if(c->last_pc==0xa1d2u){
        unsigned grid=0x7cd6u+1024u*c->ram[0x1029];
        ZTMapCollisionR11 map={c->ram+grid,1024,c->ram+0x7bc6,c->rom+0xe23e};
        int x=RD16(c,0xff0dec),y=RD16(c,0xff0dee);
        if(zt_tile_event_select_r13(&map,x,y,&motion_trace->result.selection)<0){FAULT(c,c->last_pc,0x421);return;}
        motion_trace->seen++;
    }
    if(c->last_pc==0xd760u)motion_trace->result.sound=c->d[0]&65535u;
}
/* Original audio driver uses Z80 bus registers; captured sound ID is
 * delivered after commit. No guest device state is published. */
static uint32_t motion_read(ZTCpu*c,uint32_t a,unsigned n){(void)n;if(a>=0xa00000u&&a<0xa12000u)return 0;FAULT(c,c->last_pc,a);return 0;}
static void motion_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)v;(void)n;if(a>=0xa00000u&&a<0xa12000u)return;FAULT(c,c->last_pc,a);}
static int native_motion(uint8_t *world,uint8_t *r,const uint8_t *rom,size_t len,unsigned id,const ZtMpCommand *cmd,ZtMpTileResult *out){
    if(len!=2097152||r[0x1029]>=16)return 0;
    ZTR158Game *g=calloc(1,sizeof *g);if(!g)return 0;
    memcpy(g->ram,r,65536);memcpy(g->ram+0x7bc6,world+0x7bc6,0x110+16*1024);
    memcpy(g->ram+0xec2,world+0xec2,0xfa6-0xec2);memcpy(g->ram+0xeb8,world+0xeb8,2);
    memcpy(g->ram+0x62f3,world+0x62f3,2);g->ram[0xccd6]=world[0xccd6];word(g->ram,0x2912,0);
    unsigned grid=0x7cd6u+1024u*r[0x1029];lng(g->ram,0x1024,0xff0000u+grid);
    unsigned prev_end=(unsigned)world[0xec2]<<24|(unsigned)world[0xec3]<<16|(unsigned)world[0xec4]<<8|world[0xec5]; /* validated by caller */
    ZTCpu *c=&g->cpu;c->ram=g->ram;c->rom=rom;c->rom_len=(uint32_t)len;c->a[6]=0xff8000;c->a[7]=0xffef00;c->irq_at=INT64_MAX;c->step_limit=500000;c->io_read=motion_read;c->io_write=motion_write;c->raster_hook=motion_boundary;c->user=g;
    g->head_valid=1;g->r315_real_campaign=1;
    g->cheats.no_clip=!!(cmd->flags&ZT_MP_CHEAT_NOCLIP);
    g->r315_responsive_movement=!!(cmd->flags&ZT_MP_CMD_RESPONSIVE);
    unsigned pad=cmd->pad&0x4fu;
    g->ram[0x2e]=(uint8_t)pad;
    if((cmd->pad&0x80)||(cmd->flags&(ZT_MP_CMD_QUICK_TURN|ZT_MP_CMD_DIRECT_YAW))){
        ZTR160Motion *m=&g->modern_motion;m->enabled=1;
        m->forward=cmd->forward;m->lateral=cmd->lateral;m->turn=cmd->turn;
        m->jump=(pad&0x41)==0x41;m->crouch=(pad&0x42)==0x42;
        m->turn_source=cmd->flags&ZT_MP_CMD_DIRECT_YAW?ZT_TURN_ANALOG:ZT_TURN_DIGITAL;
        g->modern_prev_jump=(r[0x32]&0x41)==0x41;
        g->modern_quick_turn_pending=!!(cmd->flags&ZT_MP_CMD_QUICK_TURN);
        g->ram[0x2e]=0;
    }
    MotionTrace trace={0};motion_trace=&trace;module_dispatch(c,0xdab8u,0);motion_trace=NULL;
    ZtMpTileActor a;unsigned end=RD32(c,0xff0ec2),changed=0,addr=0;
    int ok=!c->fault&&c->a[7]==0xffef04u&&trace.seen==1&&zt_mp_tile_actor(g->ram,&a);
    if(ok){
        ok=(end==prev_end||end==prev_end+14u)&&end<=ZT_EVENT_QUEUE_END_R14&&
           !memcmp(g->ram+0xec6,world+0xec6,prev_end-ZT_EVENT_QUEUE_START_R14);
        for(unsigned i=0x7cd6;ok&&i<0xbcd6;i++)if(g->ram[i]!=world[i]){changed++;addr=i;if(i<grid||i>=grid+1024||changed>1)ok=0;}
        if(ok&&end!=prev_end){
            unsigned p=prev_end&65535u,record=RD32(c,prev_end);
            unsigned cell=record&65535u;
            if(record<0xff0000u+grid||record>=0xff0000u+grid+1024u||RD16(c,prev_end+4)!=32||RD16(c,prev_end+6)!=world[cell]||g->ram[p+12]!=0||(changed&&addr!=cell)||trace.result.sound!=103)ok=0;
            else {trace.result.changed=1;trace.result.address=record;trace.result.before=world[cell];trace.result.after=g->ram[cell];g->ram[p+13]=(uint8_t)id;}
        }else if(changed||g->ram[0xccd6]!=world[0xccd6]||trace.result.sound)ok=0;
        if(ok&&(a.actor.motion.displacement.x<0||a.actor.motion.displacement.x>=8192||a.actor.motion.displacement.y<0||a.actor.motion.displacement.y>=8192))ok=0;
    }
    if(ok){
        a.actor.motion.input_and_smoothing.buttons=(uint8_t)pad;a.actor.motion.input_and_smoothing.previous_buttons=(uint8_t)pad;
        publish(r,&a);memcpy(world+grid,g->ram+grid,1024);memcpy(world+0xec2,g->ram+0xec2,0xfa6-0xec2);memcpy(world+0xeb8,g->ram+0xeb8,2);*out=trace.result;
    }
    if(!ok&&getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"native DAB8/tile failed pc=%x fault=%x info=%x sp=%x seen=%u end=%x/%x changed=%u sound=%u\n",c->last_pc,c->fault_pc,c->fault_info,c->a[7],trace.seen,end,prev_end,changed,trace.result.sound);
    free(g);return ok;
}
int zt_mp_gameplay_command(uint8_t *world,uint8_t *r,const uint8_t *rom,size_t len,unsigned id,const ZtMpCommand *cmd,ZtMpTileResult *out){
    if(!world||!r||!rom||!out||id>=ZT_MP_ACTORS||!cmd||r[0x1029]>15||r[0x28fc]!=world[0x28fc])return 0;
    unsigned grid=0x7cd6u+1024u*r[0x1029];
    /* Use the authoritative floor, not a private stale copy or camera floor.
     * Keep the level's selected map pointer and floor unchanged. */
    uint8_t view[65536];memcpy(view,world,sizeof view);lng(view,0x1024,0xff0000u+grid);
    ZtMpTileWorld v;ZtMpTileActor a;ZtMpTileResult result;
    if(!zt_mp_tile_world(view,rom,len,&v))return 0;
    if(module_dispatch)return native_motion(world,r,rom,len,id,cmd,out);
    if(!zt_mp_tile_actor(r,&a)||!zt_mp_motion_command(&v.geometry,&a.actor,cmd))return 0;
    /* The original movement routine branches to A1D2 even on the
     * displacement-skip path (E1AE). The actor's floor is not a player ID. */
    int rc=zt_mp_tile_event(&v,&a,id,&result);
    if(rc!=ZT_TILE_NONE&&rc!=ZT_TILE_APPLIED)return 0;
    memcpy(world+grid,v.geometry.grid,1024);world[0xccd6]=v.fallback;
    word(world,0xeb8,v.map_changed);lng(world,0xec2,ZT_EVENT_QUEUE_START_R14+14u*(unsigned)v.record_count);
    for(size_t i=0;i<v.record_count;i++){
        const ZTMapMutationRecordR14 *e=&v.records[i];unsigned p=0xec6u+14u*(unsigned)i;
        lng(world,p,e->cell_bus_address);word(world,p+4,e->event_type);word(world,p+6,e->previous_tile);
        word(world,p+8,e->x_tile_origin);word(world,p+10,e->y_tile_origin);world[p+12]=e->zero;world[p+13]=e->player_slot;
    }
    publish(r,&a);*out=result;return 1;
}
/* $B4E4/B7xx and $E69E..E814: native vertical traversal, separate
 * from disposable rendering. Floor identity is private to a member;
 * all sixteen grids remain shared. Device/message calls stay out of RAM. */
static unsigned readw(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
/* B35C/B3DC/B404/B420/B43C: original timer and queue compaction.
 * Occupancy is shared across living same-floor participants and actors. */
static int inside(unsigned x,unsigned y,unsigned left,unsigned top){
    return x>=left&&x<=left+255u&&y>=top&&y<=top+255u;
}
int zt_mp_world_doors(uint8_t *r,const ZtMpActorLife *life,const ZtMpActorPeer peers[ZT_MP_ACTORS],ZtMpCombatResult *result){
    if(!r||!life||!peers||!result||life->snapshot.count>64)return 0;
    unsigned end=readw(r,0xec2)*65536u+readw(r,0xec4);
    if(end<ZT_EVENT_QUEUE_START_R14||end>ZT_EVENT_QUEUE_END_R14||(end-ZT_EVENT_QUEUE_START_R14)%14u)return 0;
    unsigned count=(end-ZT_EVENT_QUEUE_START_R14)/14u;
    result->door_close_count=0;
    for(unsigned i=0;i<count;){
        unsigned p=0xec6+14*i,kind=r[p+12],timer=readw(r,p+4);
        if(kind==1){i++;continue;}
        unsigned addr=readw(r,p)*65536u+readw(r,p+2),left=readw(r,p+8),top=readw(r,p+10);
        unsigned valid=addr>=0xff7cd6u&&addr<0xffbcd6u;
        unsigned floor=valid?(addr-0xff7cd6u)/1024u:16u;
        unsigned occupied=0;uint64_t listeners=0;
        for(unsigned j=0;j<ZT_MP_ACTORS;j++)if(peers[j].active&&peers[j].level==r[0x28fc]&&peers[j].floor==floor){
            listeners|=UINT64_C(1)<<j;
            if(peers[j].alive&&inside(peers[j].x,peers[j].y,left,top))occupied=1;
        }
        for(unsigned j=0;j<life->snapshot.count&&!occupied;j++){
            unsigned slot=life->snapshot.order[j];if(slot>=64)return 0;
            const uint8_t*a=life->snapshot.record[slot];
            if(a[50]==floor&&(readw(a,4)&16u)&&inside(readw(a,32),readw(a,34),left,top))occupied=1;
        }
        unsigned close=0,sound=0;
        if(kind==2){if(timer==128)close=1;else word(r,p+4,timer+32u);}
        else if(occupied){if(timer!=128)word(r,p+4,timer+32u);}
        else {timer=(timer-32u)&65535u;word(r,p+4,timer);if(!timer)close=sound=1;}
        if(!close){i++;continue;}
        r[valid?(addr&65535u):0xccd6]=r[p+7];word(r,0xeb8,1);
        if(sound&&valid){unsigned j=result->door_close_count++;result->door_close_address[j]=addr;result->door_close_listeners[j]=listeners;}
        memmove(r+p,r+p+14,14*(count-i-1));count--;lng(r,0xec2,ZT_EVENT_QUEUE_START_R14+14*count);
    }
    return 1;
}
/* B35C is the original shared-world mutation queue processor. The only
 * multiplayer extension is a same-floor occupancy projection for each record.
 * The native timer, queue compaction, restoration and sound decisions run
 * unchanged, once per world tick. */
typedef struct {const ZtMpActorLife *life;const ZtMpActorPeer *peers;ZtMpCombatResult *result;} DoorTrace;
static _Thread_local DoorTrace *door_trace;
static void door_scope(ZTCpu *c){
    if(c->last_pc!=0xb390u&&c->last_pc!=0xb3f4u)return;
    DoorTrace *t=door_trace;unsigned p=c->a[3];
    if(p<ZT_EVENT_QUEUE_START_R14||p>=ZT_EVENT_QUEUE_END_R14||(p-ZT_EVENT_QUEUE_START_R14)%14u){FAULT(c,c->last_pc,0x421d);return;}
    unsigned addr=RD32(c,p),left=RD16(c,p+8),top=RD16(c,p+10);
    unsigned valid=addr>=0xff7cd6u&&addr<0xffbcd6u,floor=valid?(addr-0xff7cd6u)/1024u:16u;
    unsigned occupied=0;uint64_t listeners=0;
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(t->peers[i].active&&t->peers[i].level==c->ram[0x28fc]&&t->peers[i].floor==floor){
        listeners|=UINT64_C(1)<<i;
        if(t->peers[i].alive&&inside(t->peers[i].x,t->peers[i].y,left,top))occupied=1;
    }
    if(c->last_pc==0xb3f4u){
        if(valid){unsigned i=t->result->door_close_count;if(i>=16){FAULT(c,c->last_pc,0x421d);return;}t->result->door_close_count++;t->result->door_close_address[i]=addr;t->result->door_close_listeners[i]=listeners;}
        return;
    }
    for(unsigned i=0;i<t->life->snapshot.count&&!occupied;i++){
        unsigned slot=t->life->snapshot.order[i];if(slot>=64){FAULT(c,c->last_pc,0x421d);return;}
        const uint8_t *a=t->life->snapshot.record[slot];if(a[50]==floor&&(readw(a,4)&16u)&&inside(readw(a,32),readw(a,34),left,top))occupied=1;
    }
    /* Project occupancy to the native local-player rectangle test, with
     * no changes to real player coordinates or actor records. */
    word(c->ram,0xdec,occupied?left:0xffffu);word(c->ram,0xdee,occupied?top:0xffffu);
}
int zt_mp_world_doors_rom(uint8_t *r,const ZtMpActorLife *life,const ZtMpActorPeer peers[ZT_MP_ACTORS],ZtMpCombatResult *result,const uint8_t *rom,size_t len){
    if(!r||!life||!peers||!result||!rom||len!=2097152||life->snapshot.count>64)return 0;
    if(!module_dispatch)return zt_mp_world_doors(r,life,peers,result);
    unsigned end=readw(r,0xec2)*65536u+readw(r,0xec4);
    if(end<ZT_EVENT_QUEUE_START_R14||end>ZT_EVENT_QUEUE_END_R14||(end-ZT_EVENT_QUEUE_START_R14)%14u)return 0;
    result->door_close_count=0;if(end==ZT_EVENT_QUEUE_START_R14)return 1;
    uint8_t scratch[65536];memcpy(scratch,r,sizeof scratch);
    word(scratch,0x2912,0);word(scratch,0x24e8,0); /* occupancy already projected */
    ZTCpu c={0};c.ram=scratch;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=200000;c.raster_hook=door_scope;c.io_read=motion_read;c.io_write=motion_write;
    ZtMpCombatResult events={0};DoorTrace trace={life,peers,&events};door_trace=&trace;module_dispatch(&c,0xb35cu,0);door_trace=NULL;
    unsigned next=RD32(&c,0xff0ec2);
    if(c.fault||c.a[7]!=0xffef04u||next<ZT_EVENT_QUEUE_START_R14||next>end||(next-ZT_EVENT_QUEUE_START_R14)%14u)return 0;
    memcpy(r+0xec2,scratch+0xec2,0xfa6-0xec2);memcpy(r+0xeb8,scratch+0xeb8,2);memcpy(r+0x7cd6,scratch+0x7cd6,16*1024);r[0xccd6]=scratch[0xccd6];
    result->door_close_count=events.door_close_count;memcpy(result->door_close_address,events.door_close_address,sizeof events.door_close_address);memcpy(result->door_close_listeners,events.door_close_listeners,sizeof events.door_close_listeners);return 1;
}
static int signedw(unsigned v){return v&32768u?(int)v-65536:(int)v;}
static int asr2(int v){return v>=0?v/4:-((-v+3)/4);}
/* Execute the original height and floor announcement stage in one call.
 * B7EC/B862 are internal branch labels, not standalone dispatch entries.
 * Stop at B8FC before single-view global VDP/loading writes. */
static _Thread_local int floor_delta;
static void floor_boundary(ZTCpu *c){
    if(c->last_pc==0xb7ecu)floor_delta=-1;
    if(c->last_pc==0xb862u)floor_delta=1;
    if(c->last_pc==0xb8fcu)FAULT(c,c->last_pc,0x425f);
}
static int floor_height_native(uint8_t *r,const uint8_t *rom,size_t len,unsigned cls,int *h,int *state,int *delta){
    uint8_t scratch[65536];memcpy(scratch,r,sizeof scratch);
    word(scratch,0x2912,0); /* native link cable is not the host transport */
    ZTCpu c={0};c.ram=scratch;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xffef00;c.d[3]=cls;c.irq_at=INT64_MAX;c.step_limit=50000;c.raster_hook=floor_boundary;
    floor_delta=0;module_dispatch(&c,0xb4e4u,0);
    if(c.fault){
        if(c.fault_info!=0x425f||c.fault_pc!=0xb8fcu||!floor_delta||readw(scratch,0x90e)>16){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"native floor fault pc=%x info=%x delta=%d\n",c.fault_pc,c.fault_info,floor_delta);return 0;}
        *delta=floor_delta;memcpy(r+0x8ce,scratch+0x8ce,0x910-0x8ce);
    }else if(c.a[7]!=0xffef04u||floor_delta)return 0;
    *h=signedw(readw(scratch,0x116e));*state=signedw(readw(scratch,0x1170));return 1;
}
/* Native E3F8 elevator entry/exit dispatcher. Execute ambient state
 * changes on private RAM, with disposable sound I/O. The post-commit
 * listener owns actual device commands. */
static _Thread_local unsigned lift_sound;
static void lift_boundary(ZTCpu *c){if(c->last_pc==0xd760u)lift_sound=c->d[0]&65535u;}
static int lift_contact_native(const uint8_t *world,uint8_t *r,const uint8_t *rom,size_t len,unsigned cls,unsigned address,unsigned raw,unsigned dest,int *h,int *state,unsigned *snd){
    uint8_t scratch[65536];memcpy(scratch,r,sizeof scratch);
    /* The three native lift-start callbacks ($E69E/$E6FE/$E75E)
     * consult the current objective latch and objective floor, not the
     * member's boot-time copies. Keep these shared fields read-only. */
    memcpy(scratch+0x272a,world+0x272a,4);
    unsigned cell=address&65535u;scratch[cell]=(uint8_t)raw;scratch[0x7bc6+raw]=(uint8_t)cls;
    word(scratch,0x1028,dest);lng(scratch,0x1024,0xff7cd6u+1024u*dest);lng(scratch,0xe12,address);
    word(scratch,0x116e,*h);word(scratch,0x1170,*state);
    ZTCpu c={0};c.ram=scratch;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=address;c.irq_at=INT64_MAX;c.step_limit=50000;c.raster_hook=lift_boundary;c.io_read=motion_read;c.io_write=motion_write;
    lift_sound=0;module_dispatch(&c,0xe3f8u,0);
    if(c.fault||c.a[7]!=0xffef04u||readw(scratch,0x90e)>16||(lift_sound&&lift_sound!=111)){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"native lift fault pc=%x info=%x sp=%x sound=%u\n",c.fault_pc,c.fault_info,c.a[7],lift_sound);return 0;}
    *h=signedw(readw(scratch,0x116e));*state=signedw(readw(scratch,0x1170));*snd=lift_sound;
    memcpy(r+0x8ce,scratch+0x8ce,0x910-0x8ce);word(r,0x2708,readw(scratch,0x2708));return 1;
}
/* The destination callback follows $B906 progression on a floor change.
 * Same-floor contacts retain their existing execution position. */
static int floor_entry(const uint8_t *world,uint8_t *r,const uint8_t *rom,size_t len,unsigned dest,unsigned cell,int *h,int *state,unsigned *sound){
    unsigned ng=0x7cd6+1024*dest,address=0xff0000u+ng+cell;
    unsigned prior=(readw(r,0xe16)<<16)|readw(r,0xe18),snd=0;
    /* Native automap E3F8 on a changed cell pointer, after B910. */
    if(address!=prior){
        unsigned k=world[0x7bc6+world[ng+cell]];
        if(module_dispatch&&rom&&((k>=49&&k<=52)||(k>=80&&k<=91))){
            if(!lift_contact_native(world,r,rom,len,k,address,world[ng+cell],(unsigned)dest,h,state,&snd))return 0;
        }else if(k==49||k==80||k==84||k==88){if(*state)*state=*state<0?-2:2;*h=0;}
        else if(!*h){
            if(k==50||k==81||k==85||k==89){*state=1;snd=111;}
            else if(k==51||k==82||k==86||k==90){*state=-1;snd=111;}
            else if(k==52||k==83||k==87||k==91){*state=*state<0?-1:1;snd=111;}
        }
    }
    *sound=snd;return 1;
}
static int floor_step(const uint8_t *world,uint8_t *r,const uint8_t *rom,size_t len,unsigned *sound,int defer_entry){
    if(!world||!r||!sound||r[0x28fc]!=world[0x28fc]||r[0x28fc]>=48||readw(r,0x1028)>=16||readw(r,0xdec)>=8192||readw(r,0xdee)>=8192)return 0;
    unsigned floor=readw(r,0x1028),x=readw(r,0xdec),y=readw(r,0xdee),cell=(y>>8)*32+(x>>8),grid=0x7cd6+1024*floor;
    unsigned cls=world[0x7bc6+world[grid+cell]],fx=x&255u,fy=y&255u;
    int h=signedw(readw(r,0x116e)),state=signedw(readw(r,0x1170)),delta=0;
    if(h< -64||h>64||state< -2||state>2)return 0;
    if(rom&&len==2097152&&module_dispatch){
        if(!floor_height_native(r,rom,len,cls,&h,&state,&delta))return 0;
    }else { /* historical ROM-free/reference fixtures */
    switch(cls){
    case 18:h=asr2((int)fy-255);break;
    case 60:h=asr2(-(int)fy);break;
    case 68:h=asr2(-(int)fx);break;
    case 76:h=asr2((int)fx-255);break;
    case 19:case 61:case 69:case 77:h=0;break;
    case 20:h=(255-fy)/4;break;
    case 62:h=fy/4;break;
    case 70:h=fx/4;break;
    case 78:h=(255-fx)/4;break;
    case 21:h=-64;break;
    case 22:h=64;break;
    case 23:case 63:case 71:case 79:{
        unsigned high=(cls==23||cls==63?fx:fy)>=128;
        unsigned upper=cls==23||cls==71?high:!high;
        if(h==64){if(!upper){h=-64;delta=1;}}
        else if(upper){h=64;delta=-1;}
        break;
    }
    default:break;
    }
    if(!delta&&cls>=18){
        if(state==1){h-=4;if(cls==51||cls==82||cls==86||cls==90){if(h<0){h=0;state=2;}}else if(h< -64){h=64;delta=-1;}}
        else if(state==-1){h+=4;if(cls==50||cls==81||cls==85||cls==89){if(h>=0){h=0;state=-2;}}else if(h>64){h=-64;delta=1;}}
    }
    }
    int dest=(int)floor+delta;
    if(dest<0||dest>=16||h< -64||h>64)return 0;
    unsigned ng=0x7cd6+1024*(unsigned)dest,address=0xff0000u+ng+cell,snd=0;
    if(!(defer_entry&&delta)&&!floor_entry(world,r,rom,len,(unsigned)dest,cell,&h,&state,&snd))return 0;
    word(r,0x116e,h);word(r,0x1170,state);word(r,0x1028,(unsigned)dest);lng(r,0x1024,0xff0000u+ng);lng(r,0xe12,address);*sound=snd;return 1;
}
int zt_mp_floor_step(const uint8_t *world,uint8_t *r,unsigned *sound){return floor_step(world,r,NULL,0,sound,0);}
int zt_mp_floor_step_rom(const uint8_t *world,uint8_t *r,const uint8_t *rom,size_t len,unsigned *sound){
    if(!rom||len!=2097152)return 0;
    return floor_step(world,r,rom,len,sound,0);
}
int zt_mp_floor_travel_rom(const uint8_t *world,uint8_t *r,const uint8_t *rom,size_t len,unsigned *sound){
    if(!rom||len!=2097152)return 0;
    return floor_step(world,r,rom,len,sound,1);
}
int zt_mp_floor_entry_rom(const uint8_t *world,uint8_t *r,const uint8_t *rom,size_t len,unsigned *sound){
    if(!world||!r||!rom||len!=2097152||!sound||r[0x28fc]!=world[0x28fc]||r[0x28fc]>=48||readw(r,0x1028)>=16||readw(r,0xdec)>=8192||readw(r,0xdee)>=8192)return 0;
    unsigned dest=readw(r,0x1028),cell=(readw(r,0xdee)>>8)*32+(readw(r,0xdec)>>8);
    int h=signedw(readw(r,0x116e)),state=signedw(readw(r,0x1170));
    if(h< -64||h>64||state< -2||state>2)return 0;
    if(!floor_entry(world,r,rom,len,dest,cell,&h,&state,sound))return 0;
    word(r,0x116e,h);word(r,0x1170,state);return 1;
}

int zt_mp_gameplay_coordinator_tick(void *u,void *context,uint64_t members,void *const *actors,const ZtMpCommand *commands,uint64_t tick){
    ZtMpCombatDriver *d=u;ZtMpCombatWorld *w=context;ZtMpCombatMember m[ZT_MP_ACTORS]={0};
    if(!d||!w||!actors||!commands||!members||members>>ZT_MP_ACTORS)return 0;
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(members&(UINT64_C(1)<<i)){
        if(!actors[i])return 0;
        m[i]=*(ZtMpCombatMember *)actors[i];
    }
    if(zt_mp_gameplay_tick(w->ram,&w->life,&w->clock,tick,members,m,commands,d->rom,d->len,d->hit,d->user,&w->result)!=1)return 0;
    for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(members&(UINT64_C(1)<<i))((ZtMpCombatMember *)actors[i])->alive=m[i].alive;
    return 1;
}

int zt_mp_gameplay_move(uint8_t*w,uint8_t*r,const uint8_t*rom,size_t len,unsigned id,uint8_t pad,ZtMpTileResult*out){if(pad&~0x4f)return 0;ZtMpCommand c={.pad=pad};return zt_mp_gameplay_command(w,r,rom,len,id,&c,out);}

/* Execute the original radio text and speech sequencer. Shared reminders
 * have already been scheduled. Capture private native sound requests rather
 * than issuing hardware writes on a speculative gameplay transaction. */
typedef struct {uint16_t tile[36];unsigned writes,controls,voice;ZtMpRadioVoice journal;} RadioTrace;
static _Thread_local RadioTrace *radio_trace;
static int radio_sound_io(uint32_t addr){return (addr>=0xa00000u&&addr<0xa10000u)||(addr&~1u)==0xa11100u||(addr&~1u)==0xa11200u;}
static uint32_t radio_read(ZTCpu*c,uint32_t addr,unsigned n){(void)n;if(radio_trace->voice&&radio_sound_io(addr))return 0;FAULT(c,c->last_pc,addr);return 0;}
static void radio_boundary(ZTCpu*c){
    RadioTrace*t=radio_trace;
    /* $1E29C copies duration/sound pairs, followed by a word sentinel.
     * $1E2CC shifts seven longs; reject records that cannot fit that queue. */
    if(c->last_pc==0x1e29cu){
        unsigned a=c->a[0];int found=0;
        for(unsigned i=0;i<=7;i++,a+=4){
            if(a>c->rom_len||c->rom_len-a<2)break;
            unsigned duration=readw(c->rom,a);
            if(duration==65535){found=1;break;}
            if(i==7||c->rom_len-a<4||!duration||duration>=32768||!readw(c->rom,a+2)||readw(c->rom,a+2)>255)break;
        }
        if(!found)FAULT(c,c->last_pc,0x50001u);
    }
    if(c->last_pc==0xd796u){
        unsigned sound=c->d[0]&65535u;
        if(!sound||sound>255||t->journal.count>=2){FAULT(c,c->last_pc,0x50002u);return;}
        t->journal.sound[t->journal.count++]=sound;
    }
}
static void radio_write(ZTCpu *c,uint32_t addr,uint32_t value,unsigned n){
    RadioTrace *t=radio_trace;
    if(t->voice&&radio_sound_io(addr))return;
    if(n!=2){FAULT(c,c->last_pc,addr);return;}
    if(addr==0xc00004u&&t->controls%2==0&&t->controls<8&&t->writes==9*(t->controls/2)&&value==0x4a04u+128*(t->controls/2)){t->controls++;return;}
    if(addr==0xc00006u&&t->controls%2==1&&value==3){t->controls++;return;}
    if((addr==0xc00000u||addr==0xc00002u)&&t->controls%2==0&&t->writes<36&&t->writes<9*(t->controls/2)){t->tile[t->writes++]=(uint16_t)value;return;}
    FAULT(c,c->last_pc,addr);
}
int zt_mp_radio_tick_voice(uint8_t *r,const uint8_t *rom,size_t len,uint16_t panel[36],unsigned *valid,ZtMpRadioVoice *voice){
    if(!r||!rom||len!=2097152||!panel||!valid||readw(r,0x90e)>16)return 0;
    if(!module_dispatch){if(voice)*voice=(ZtMpRadioVoice){0};return 1;} /* historical standalone fixtures only */
    if(!readw(r,0x90e)&&!readw(r,0x910)&&!voice)return 1;
    uint8_t scratch[65536];memcpy(scratch,r,sizeof scratch);
    word(scratch,2,0);word(scratch,0x272c,0);
    /* Retain the old text-only entry for standalone diagnostics. */
    if(!voice){word(scratch,0x2716,0);scratch[0x15]&=(uint8_t)~2u;}
    if(readw(r,0x90e)&&!readw(r,0x910)){
        unsigned addr=readw(r,0x8ce)*65536u+readw(r,0x8d0);
        if(addr>len||len-addr<36)return 0;
    }
    ZTCpu c={0};c.ram=scratch;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=100000;c.io_write=radio_write;c.io_read=radio_read;c.raster_hook=voice?radio_boundary:NULL;
    RadioTrace trace={.voice=voice!=NULL};radio_trace=&trace;module_dispatch(&c,0x1e0fau,0);radio_trace=NULL;
    if(c.fault||c.a[7]!=0xffef04u||(trace.writes&&trace.writes!=36)||trace.controls!=(trace.writes?8u:0u))return 0;
    memcpy(r+0x8ce,scratch+0x8ce,0x912-0x8ce);
    if(trace.writes){memcpy(panel,trace.tile,sizeof trace.tile);*valid=1;}
    if(voice){memcpy(r+0x88c,scratch+0x88c,0x8ce - 0x88c);word(r,0x2716,readw(scratch,0x2716));trace.journal.active=readw(scratch,0x2716)!=0;trace.journal.valid=1;*voice=trace.journal;}
    return 1;
}
int zt_mp_radio_tick(uint8_t *r,const uint8_t *rom,size_t len,uint16_t panel[36],unsigned *valid){return zt_mp_radio_tick_voice(r,rom,len,panel,valid,NULL);}

/* Native displacement is live through discovery and weapon processing.
 * Only the outer transaction may publish these private RAM changes. */
static _Thread_local unsigned camera_sound;
static void camera_boundary(ZTCpu *c){if(c->last_pc==0xd760u)camera_sound=c->d[0]&65535u;}
static int camera_stage(uint8_t *r,const uint8_t *rom,size_t len,unsigned entry,unsigned *sound){
    if(!r||!rom||len!=2097152||!sound)return 0;
    *sound=0;
    if(!module_dispatch)return 1;
    uint8_t *s=malloc(65536);if(!s)return 0;memcpy(s,r,65536);
    word(s,0x2912,0); /* no cartridge serial link */
    ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=motion_read;c.io_write=motion_write;c.raster_hook=camera_boundary;
    camera_sound=0;module_dispatch(&c,entry,0);
    int ok=!c.fault&&c.a[7]==0xffef04u&&(camera_sound==0||camera_sound==101||camera_sound==102);
    if(ok){memcpy(r+0xe00,s+0xe00,6);memcpy(r+0xe1a,s+0xe1a,2);memcpy(r+0xe26,s+0xe26,14);r[0x2726]=s[0x2726];*sound=camera_sound;}
    free(s);return ok;
}
int zt_mp_camera_begin(uint8_t *r,const uint8_t *rom,size_t len,unsigned *sound){return camera_stage(r,rom,len,0xec1cu,sound);}
int zt_mp_camera_end(uint8_t *r,const uint8_t *rom,size_t len){unsigned sound;return camera_stage(r,rom,len,0xecc0u,&sound);}
/* Original $173A..$177E starts death phase 1 at the loop tail.
 * Subsequent gameplay heads run $DAB8/$DBE2: target -28, four units
 * per grounded step. Reuse the recovered R10 motion helpers for the
 * camera and residual yaw; the MP lifecycle owns death/respawn and
 * corpse position, not the original single-player roster transition. */
void zt_mp_death_camera_tick(uint8_t*r,const uint8_t*rom,int newly_dead){
    if(!r||!rom)return;
    unsigned phase=readw(r,0xde2);
    if(newly_dead||!phase){word(r,0xde2,1);word(r,0xe28,0);word(r,0xe2a,0);return;}
    if(phase<30)word(r,0xde2,phase+1);
    ZtMpMotionActor a;
    if(!zt_mp_motion_actor(r,&a))return;
    ZTPlayerMotionR10*m=&a.motion.input_and_smoothing;
    ZTDirectionR10 dirs[512];for(unsigned i=0;i<512;i++){dirs[i].x=readw(rom,0x8124+4*i);dirs[i].y=readw(rom,0x8126+4*i);}
    if(zt_player_targets_r10(m,NULL,NULL)||zt_player_smooth_r10(m,dirs))return;
    /* $DC3A skips smoothing while airborne but $DC74 integrates yaw. */
    if(m->vertical_motion>0&&m->turn_current){m->heading=(m->heading+(uint16_t)m->turn_current)&511u;m->direction_x=dirs[m->heading].x;m->direction_y=dirs[m->heading].y;}
    word(r,0xe1a,m->vertical_motion);word(r,0xe1c,m->scripted_motion);word(r,0xe20,m->motion_acceleration);word(r,0xe24,m->scripted_timer);
    word(r,0xe80,m->turn_target);word(r,0xe7e,m->turn_current);word(r,0xe84,m->forward_target);word(r,0xe82,m->forward_current);word(r,0xe88,m->lateral_target);word(r,0xe86,m->lateral_current);
    word(r,0xe04,m->heading);word(r,0xe00,m->direction_x);word(r,0xe02,m->direction_y);word(r,0xe28,0);word(r,0xe2a,0);
}
void zt_mp_camera_pose(const uint8_t *r,ZTR158Pose *pose){
    unsigned yaw=(unsigned)r[0xe28]*256u+r[0xe29],pitch=(unsigned)r[0xe2a]*256u+r[0xe2b];
    pose->angle=(uint16_t)((pose->angle+yaw)&511u);
    pose->vertical=(int16_t)((uint16_t)pose->vertical+pitch);
}
/* Presentation-only pose: capture both endpoints after the original walking
 * displacement, then use the shared single-player interpolation. Applying
 * only the newest displacement after interpolation causes a discontinuity
 * at each committed tick even if the underlying player pose is smooth. */
void zt_mp_camera_visual_pose(const uint8_t *r,const ZTR158Pose *previous,double alpha,ZTR158Pose *out){
    ZTR158Pose current;zt_r158_pose_from_ram(r,&current);zt_mp_camera_pose(r,&current);
    if(previous)(void)zt_r158_pose_lerp(previous,&current,alpha,out);
    else *out=current;
}
