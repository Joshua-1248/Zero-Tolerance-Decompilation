#include "zt_mp_spawn.h"
#include "zt_mp_hud.h"
#include "zt_mp_gameplay.h"
#include "../../src/native_game_r158.h"
#include "../../src/native_game_r158_gen.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
extern void f_009226(ZTCpu *);
#define BUS 0xff0000u
#define GRID 0x7cd6u
#define POOL 0x11e8u
#define END 0x24eeu
#define RAM 65536u
static unsigned word(const uint8_t *r,unsigned a){return 256u*r[a]+r[a+1];}
static unsigned lng(const uint8_t *r,unsigned a){return (uint32_t)word(r,a)<<16|word(r,a+2);}
static void put(uint8_t *r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static void putl(uint8_t *r,unsigned a,unsigned v){put(r,a,v>>16);put(r,a+2,v);}
static uint64_t bit(unsigned i){return UINT64_C(1)<<i;}
static uint32_t rd(ZTCpu *c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void wr(ZTCpu *c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
static unsigned template_address(unsigned cls){
    if(cls>=0x29&&cls<=0x2b)return 0xab0c+38*(cls-0x29);
    if(cls>=0x65&&cls<=0x6b)return 0xab7e + 38*(cls-0x65);
    return 0;
}
typedef struct {unsigned cell,bx,by,x,y,d[3],cls,observer;} Candidate;
typedef struct {unsigned grid,count,sounds,sound,all,observer;uint8_t seen[1024];Candidate list[1024];} Trace;
static _Thread_local Trace *trace;
static void discover(ZTCpu *c){
    Trace *t=trace;
    /* $9B60 is reached only after the native render-only and distance
     * gates. $9226 is also used by draw-only passes; recording its first
     * visit can lose a subsequent real activation of the same tile. */
    if(c->last_pc!=0x9b60)return;
    unsigned addr=c->a[0];if(addr<BUS+t->grid||addr>=BUS+t->grid+1024)return;
    unsigned cell=addr-BUS-t->grid;
    unsigned cls=c->ram[0x7bc6+c->ram[t->grid+cell]];
    if((!t->all?cls!=0x66:!template_address(cls))||word(c->ram,0xe7c))return;
    if(t->seen[cell])return;
    t->seen[cell]=1;
    t->list[t->count++]=(Candidate){cell,word(c->ram,0xe06),word(c->ram,0xe08),word(c->ram,0xdec),word(c->ram,0xdee),{c->d[0],c->d[1],c->d[2]},cls,t->observer};
}
static void sound(ZTCpu *c){if(c->last_pc==0xd760){trace->sounds++;trace->sound=(uint16_t)c->d[0];}}
static ZTCpu cpu(uint8_t *r,const uint8_t *rom,ZTR158Game *g){ZTCpu c={0};c.ram=r;c.rom=rom;c.rom_len=2097152;c.user=g;c.a[6]=BUS+0x8000;c.a[7]=BUS+0xef00;c.step_limit=20000000;c.irq_at=INT64_MAX;c.io_read=rd;c.io_write=wr;return c;}
static int replay(ZtMpCombatWorld *w,unsigned floor,const Candidate *q,const uint8_t *rom,uint8_t *r,ZTR158Game *g){
    unsigned grid=GRID+1024*floor,cell=q->cell;if(w->ram[0x7bc6+w->ram[grid+cell]]!=q->cls||w->life.snapshot.count==64)return 1;
    if(q->bx>31||q->by>31||q->x>=8192||q->y>=8192)return 0;
    /* The renderer can leave a projected coordinate in D1 at a tile
     * dispatch. Use the validated map pointer to recover the two cell
     * offsets that the native spawn routine $9B24 consumes. */
    unsigned dx=(uint16_t)(cell%32-q->bx),dy=(uint16_t)(cell/32-q->by);
    if(getenv("ZT_MP_TRACE_DEFER")&&((q->d[0]&65535u)!=dx||(q->d[1]&65535u)!=dy))fprintf(stderr,"spawn normalized class=%x cell=%u d0=%x d1=%x offsets=%x,%x\n",q->cls,cell,q->d[0],q->d[1],dx,dy);
    memcpy(r,w->ram,RAM);put(r,0x1028,floor);putl(r,0x1024,BUS+grid);put(r,0xdec,q->x);put(r,0xdee,q->y);put(r,0xe06,q->bx);put(r,0xe08,q->by);put(r,2,0);
    /* The recorded $9B60 entry proves the original draw-only gate was
     * clear. Do not replay with the unrelated startup/world raster gate. */
    put(r,0xe7c,0);
    ZTCpu c=cpu(r,rom,g);c.a[0]=BUS+grid+cell;c.d[0]=dx;c.d[1]=dy;c.d[2]=q->d[2];c.d[3]=q->cls;c.raster_hook=sound;Trace t={0};trace=&t;f_009226(&c);trace=NULL;
    if(c.fault||c.a[7]!=BUS+0xef04){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"spawn dispatcher fault pc=%x info=%x\n",c.fault_pc,c.fault_info);return 0;}
    ZtMpActorLife next=w->life;if(!zt_mp_pool_refresh(r,&next)){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"spawn pool refresh reject class=%x\n",q->cls);return 0;}
    uint64_t added=next.snapshot.occupied&~w->life.snapshot.occupied;
    if(!added)return 1;
    if((added&(added-1))||next.snapshot.count!=w->life.snapshot.count+1||next.snapshot.occupied!=(w->life.snapshot.occupied|added)||r[grid+cell]||t.sounds!=1||!t.sound||t.sound>255){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"spawn postcondition class=%x added=%llx count=%u/%u tile=%u sounds=%u sound=%u\n",q->cls,(unsigned long long)added,next.snapshot.count,w->life.snapshot.count,r[grid+cell],t.sounds,t.sound);return 0;}
    unsigned slot=0;while(!(added&bit(slot)))slot++;const uint8_t *a=next.snapshot.record[slot];
    if(lng(a,18)!=lng(rom,template_address(q->cls))||a[50]!=floor||word(a,32)!=256*(cell%32)+128||word(a,34)!=256*(cell/32)+128||a[62]!=slot+1){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"spawn actor mismatch class=%x cb=%x expected=%x floor=%u/%u xy=%u,%u expected=%u,%u id=%u/%u\n",q->cls,lng(a,18),lng(rom,template_address(q->cls)),a[50],floor,word(a,32),word(a,34),256*(cell%32)+128,256*(cell/32)+128,a[62],slot+1);return 0;}
    for(unsigned i=0;i<64;i++)if(w->life.snapshot.occupied&bit(i))if(memcmp(next.snapshot.record[i]+4,w->life.snapshot.record[i]+4,72)){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"spawn mutated occupied slot=%u\n",i);return 0;}
    for(unsigned i=GRID;i<GRID+16*1024;i++)if(i!=grid+cell&&r[i]!=w->ram[i]){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"spawn mutated other cell=%x\n",i);return 0;}
    unsigned n=w->result.spawn_count;if(n>=64)return 0;
    memcpy(w->ram+POOL,r+POOL,END-POOL);memcpy(w->ram+6,r+6,4);w->ram[grid+cell]=0;/* $9C32 assigns the local-player proxy. Retain the actual observer. */
    if(lng(a,18)==0x1a92a&&lng(a,6)==BUS+0x119c&&q->observer<ZT_MP_ACTORS){next.owner_peer[slot]=(uint8_t)(q->observer+1);next.owner_generation[slot]=next.generation[slot];}
    w->life=next;
    w->result.spawn[n]=(ZtMpSpawnEvent){slot,floor,t.sound,next.generation[slot],(uint16_t)word(a,32),(uint16_t)word(a,34),0};w->result.spawn_count++;
    return 1;
}
static int spawn_stage(ZtMpCombatWorld *w,uint64_t members,const ZtMpCombatMember roster[36],const uint8_t *rom,size_t len,unsigned all){
    if(!w||!w->ram||!roster||!rom||len!=2097152||!members||members>>36||w->ram[0x28fc]>=48||!w->life.initialized||w->result.spawn_count)return 0;
    uint8_t *r=NULL;ZTR158Game *g=NULL;Trace *t=NULL;int ok=0;
    for(unsigned p=0;p<36;p++)if((members&bit(p))&&roster[p].alive){
        const uint8_t *s=roster[p].ram;if(!s||s[0x28fc]!=w->ram[0x28fc]||s[0x1029]>=16||word(s,0xdec)>=8192||word(s,0xdee)>=8192||word(s,0xe04)>=512)goto done;
        /* B9A6 is also the weapon's wall-depth producer, not just an actor
         * discovery callback. Run even when no spawn tile is nearby or the
         * native actor pool is full. Its 128 words belong to this view. */
        unsigned floor=s[0x1029],grid=GRID+1024*floor,x=word(s,0xdec),y=word(s,0xdee),angle=word(s,0xe04);
        if(!r){r=malloc(RAM);g=calloc(1,sizeof *g);t=calloc(1,sizeof *t);if(!r||!g||!t)goto done;}
        ZTR158Pose camera;zt_r158_pose_from_ram(s,&camera);angle=camera.angle;
        memcpy(r,w->ram,RAM);put(r,2,0);put(r,0x1028,floor);putl(r,0x1024,BUS+grid);putl(r,0xe12,BUS+grid+(y>>8)*32+(x>>8));put(r,0xdec,x);put(r,0xdee,y);put(r,0xe04,angle);put(r,0xe00,word(rom,0x8124+4*angle));put(r,0xe02,word(rom,0x8126+4*angle));put(r,0xe1a,(uint16_t)camera.vertical);put(r,0x116e,word(s,0x116e));put(r,0x1170,0);
        /* Discover exactly the tiles the native viewport can see. An older
         * 9-tile radius discarded actors visible in a 16-tile view, leaving
         * them as disposable render-only spawns. Use the actual observer's
         * floor environment and equipment instead of the startup snapshot. */
        if(zt_mp_native_effects_available()){
            memcpy(r+0x105e,s+0x105e,6);
            if(!zt_mp_view_environment(r,rom,len,&g->vdp,floor,camera.vertical))goto done;
        }
        memset(t,0,sizeof *t);t->grid=grid;t->all=all;t->observer=p;ZTCpu c=cpu(r,rom,g);c.raster_hook=discover;trace=t;PUSH32(&c,0x16d4);zt_r158_game_00B9A6(&c);trace=NULL;
        if(c.fault||c.a[7]!=BUS+0xef00){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"spawn discovery fault pc=%x info=%x\n",c.fault_pc,c.fault_info);goto done;}
        /* B9D2/BA00 clears 128 words at FF6126; $167C4 reads the
         * center word at FF61A6 and $1266E uses adjacent columns.
         * Keep the actual depth results before replay reuses scratch RAM. */
        memcpy(roster[p].ram+0x6126,r+0x6126,256);
        for(unsigned j=0;j<t->count;j++)if(!replay(w,floor,&t->list[j],rom,r,g)){if(getenv("ZT_MP_TRACE_DEFER"))fprintf(stderr,"spawn replay reject cell=%u base=%u,%u\n",t->list[j].cell,t->list[j].bx,t->list[j].by);goto done;}
    }
    for(unsigned i=0;i<w->result.spawn_count;i++)for(unsigned p=0;p<36;p++)if((members&bit(p))&&roster[p].ram[0x1029]==w->result.spawn[i].floor)w->result.spawn[i].listeners|=bit(p);
    ok=1;
done:free(r);free(g);free(t);return ok;
}

int zt_mp_spawn_soldiers(ZtMpCombatWorld *w,uint64_t members,const ZtMpCombatMember roster[36],const uint8_t *rom,size_t len){return spawn_stage(w,members,roster,rom,len,0);}
int zt_mp_spawn_enemies(ZtMpCombatWorld *w,uint64_t members,const ZtMpCombatMember roster[36],const uint8_t *rom,size_t len){return spawn_stage(w,members,roster,rom,len,1);}
