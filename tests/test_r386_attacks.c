#define main r374_main_unused
#include "test_r374_pickups.c"
#undef main
#include "../new/multiplayer/zt_mp_actor_pool.h"
extern void f_0131E8(ZTCpu *);
static uint8_t ref[65536],before[65536];
static unsigned at(unsigned i){return 0x11e8u+i*76u;}
static uint32_t rng=0x386c1213;
static unsigned rnd(void){rng=rng*1664525u+1013904223u;return rng>>16;}
typedef struct {unsigned hits,sounds,sound,mag,dx,dy,source,floor,muted;} Trace;
static Trace *active_trace;
/* Observe original call registers; injury suppressed by native phase guard,
 * device access by original different-floor guard (temporary floor swap). */
static void observe(ZTCpu *c){
    Trace *t=active_trace;
    if(c->last_pc==0xd800){t->hits++;t->mag=(uint16_t)c->d[0];t->dx=(uint16_t)c->d[3];t->dy=(uint16_t)c->d[4];assert(c->a[0]==0xff119c);}
    if(c->last_pc==0xd740){t->sounds++;t->sound=(uint16_t)c->d[0];t->source=c->a[0];t->floor=c->ram[0x1029];c->ram[0x1029]=(uint8_t)((t->floor+1)%16);t->muted=1;}
    if(c->last_pc==0xd75c&&t->muted){c->ram[0x1029]=(uint8_t)t->floor;t->muted=0;}
}
static Trace native_pass(void){
    Trace t={0};ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.raster_hook=observe;active_trace=&t;
    f_0131E8(&c);assert(!c.fault&&c.a[7]==0xfff004&&!t.muted);return t;
}
static void init_actor(unsigned a,unsigned floor,unsigned x,unsigned y,unsigned state,unsigned timer){
    w(a+32,x);w(a+34,y);w(a+56,x+24);w(a+58,y);ram[a+50]=floor;ram[a+52]=state;ram[a+53]=timer;w(a+54,200);l(a+18,0x1a92a);l(a+6,0xff119c);l(a+22,0x13298);
}
static void cases(void){
    unsigned hit=0,soundonly=0,silent=0,melee=0,windup=0;
    for(unsigned k=0;k<6400;k++){
        memset(ram,0,sizeof ram);unsigned floor=k%16,level=k%48,peer=k%36;
        unsigned mode=(k/16)%4,modifier=(mode&1)?0xffff:0,status=(mode&2)?0xffff:0;
        ram[0x28fc]=level;ram[0x1029]=floor;w(0xdec,3200);w(0xdee,3200);w(0xeb6,k%8);w(0xde2,1);w(0xe1a,modifier);w(0xeb2,status);l(6,(uint32_t)rnd()<<16|rnd());
        ZtMpActorPeer peers[36]={0};ZtMpActorAttackPeer profiles[36]={0};peers[peer]=(ZtMpActorPeer){1,1,level,floor,3200,3200};profiles[peer]=(ZtMpActorAttackPeer){modifier,status};
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);unsigned a=at(slot);
        unsigned kind=k<4096?ZT_MP_ATTACK_RANGED:k<5248?ZT_MP_ATTACK_MELEE:ZT_MP_ATTACK_WINDUP;
        unsigned delta=kind==ZT_MP_ATTACK_MELEE?35:k%1024;
        unsigned x=(k&32)?3200-delta:3200+delta,y=(k&64)?(kind==ZT_MP_ATTACK_MELEE?3210:3200+delta/3):3200;
        init_actor(a,floor,x,y,kind==ZT_MP_ATTACK_MELEE?8:9,kind==ZT_MP_ATTACK_RANGED?7:kind==ZT_MP_ATTACK_MELEE?12:5+k%2);
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};memcpy(ref,ram,sizeof ram);
        Trace t=native_pass();w(0xe1a,modifier^0xffff);w(0xeb2,status^0xffff);memcpy(before,ram,sizeof ram);
        int rc=zt_mp_actor_behavior_pass_attacks(ram,&life,&clock,1,rom,sizeof rom,peers,NULL,profiles,&e);
        if(rc!=1||e.attack_count!=1)fprintf(stderr,"case %u kind %u rc %d count %u\n",k,kind,rc,e.attack_count);
        assert(rc==1&&e.attack_count==1&&clock.last_tick==1);
        ZtMpActorAttackEvent *v=&e.attack[0];
        if(v->hit!=t.hits||v->sound!=t.sound)fprintf(stderr,"case %u hit %u/%u sound %u/%u\n",k,v->hit,t.hits,v->sound,t.sound);
        assert(v->kind==kind&&v->slot==slot&&v->peer==peer&&v->generation==gen&&v->floor==floor&&v->hit==t.hits&&v->sound==t.sound&&t.sounds==!!v->sound);
        if(v->hit){assert(v->dx==t.dx&&v->dy==t.dy&&v->magnitude==t.mag);}
        if(v->sound)assert(t.source==0xff0000u+a);
        for(unsigned j=0;j<65536;j++){
            if((j>=0x119c&&j<0x11e8)||(j>=0xef00&&j<0xf004)||(j>=0xdec&&j<0xdf0)||(j>=0xe1a&&j<0xe1c)||(j>=0xeb2&&j<0xeb4))assert(ram[j]==before[j]);
            else if(ram[j]!=ref[j]){fprintf(stderr,"case=%u offset=%04x got=%02x expected=%02x\n",k,j,ram[j],ref[j]);assert(0);}
        }
        if(kind==ZT_MP_ATTACK_MELEE)melee++;else if(kind==ZT_MP_ATTACK_WINDUP)windup++;else if(v->hit)hit++;else if(v->sound)soundonly++;else silent++;
        ZtMpActorLife old=life;ZtMpActorBehaviorEffects olde=e;memcpy(before,ram,sizeof ram);assert(zt_mp_actor_behavior_pass_attacks(ram,&life,&clock,1,rom,sizeof rom,peers,NULL,profiles,&e)==-1&&!memcmp(before,ram,sizeof ram)&&!memcmp(&life,&old,sizeof life)&&!memcmp(&olde,&e,sizeof e));
    }
    printf("PASS %u ranged (%u hit, %u sound-only, %u silent), %u melee, %u windup native call comparisons, 6400 duplicate rejections\n",hit+soundonly+silent,hit,soundonly,silent,melee,windup);
}
static void atomic(void){
    for(unsigned k=0;k<256;k++){
        memset(ram,0,sizeof ram);unsigned floor=k%16,level=k%48,peer=k%36;ram[0x28fc]=level;w(0xeb6,1);
        ZtMpActorPeer peers[36]={0};ZtMpActorAttackPeer profiles[36]={0};peers[peer]=(ZtMpActorPeer){1,1,level,floor,3200,3200};profiles[peer].modifier=0xffff;
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned bad,good;uint64_t gen;assert(zt_mp_pool_allocate(ram,&life,&bad,&gen)==1);assert(zt_mp_pool_allocate(ram,&life,&good,&gen)==1);good=life.snapshot.order[0];bad=life.snapshot.order[1];
        init_actor(at(good),floor,3400,3200,9,7);init_actor(at(bad),floor,3400,3200,9,7);l(at(bad)+18,0xdead);assert(zt_mp_pool_refresh(ram,&life));
        ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0},olde=e;ZtMpActorLife old=life;memcpy(before,ram,sizeof ram);
        assert(zt_mp_actor_behavior_pass_attacks(ram,&life,&clock,1,rom,sizeof rom,peers,NULL,profiles,&e)==0&&!clock.initialized&&!memcmp(before,ram,sizeof ram)&&!memcmp(&life,&old,sizeof life)&&!memcmp(&e,&olde,sizeof e));
    }
    puts("PASS 256 later-callback attack journal/RNG rollback checks");
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));cases();atomic();return 0;}
