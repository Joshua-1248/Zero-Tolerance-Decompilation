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
static void patrol_cases(void){
    unsigned turns=0,walks=0,alerts=0,neighbors=0;
    for(unsigned k=0;k<8192;k++){
        unsigned state=k%8,floor=(k/8)%16,level=(k/8)%48,peer=(k/128)%36,mode=(k/128)%8;
        static const int dxs[8]={0,-16,-16,-16,0,16,16,16},dys[8]={-16,-16,0,16,16,16,0,-16};
        memset(ram,0,sizeof ram);ram[0x28fc]=level;ram[0x1029]=floor;w(0xeb6,k%7+1);l(6,(uint32_t)rnd()<<16|rnd());
        unsigned x=3968,y=3968,tx=5500,ty=4000;
        if(mode==1){x+=32;y-=48;}
        if(mode==2||mode==3){tx=x+100;ty=y+100;}
        if(mode==4||mode==5){tx=(unsigned)((int)x+33*dxs[state]);ty=(unsigned)((int)y+33*dys[state]);}
        if(mode==6){tx=6600;ty=4300;}
        if(mode==7){tx=3000;ty=3000;}
        w(0xdec,tx);w(0xdee,ty);
        ZtMpActorPeer peers[36]={0};ZtMpActorAttackPeer profiles[36]={0};peers[peer]=(ZtMpActorPeer){1,1,level,floor,tx,ty};
        ZtMpActorLife life={0};unsigned slot;uint64_t gen;assert(zt_mp_pool_refresh(ram,&life)&&zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);unsigned a=at(slot);
        init_actor(a,floor,x,y,state,20);ram[a+62]=(uint8_t)k;
        if(mode==0){unsigned nx=(unsigned)((int)x+16*dxs[state]),ny=(unsigned)((int)y+16*dys[state]);ram[0x7bc7]=1;ram[0x7cd6+1024*floor+32*(ny>>8)+(nx>>8)]=1;}
        if(mode==5){unsigned j;assert(zt_mp_pool_refresh(ram,&life)&&zt_mp_pool_allocate(ram,&life,&j,&gen)==1);init_actor(at(j),floor,x+200,y+100,3,20);ram[at(j)+31]=8;}
        assert(zt_mp_pool_refresh(ram,&life));ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};memcpy(ref,ram,sizeof ram);memcpy(before,ram,sizeof ram);Trace t=native_pass();
        int rc=zt_mp_actor_behavior_pass_attacks(ram,&life,&clock,1,rom,sizeof rom,peers,NULL,profiles,&e);
        if(rc!=1)fprintf(stderr,"patrol case=%u mode=%u state=%u rc=%d\n",k,mode,state,rc);
        assert(rc==1&&e.patrol==(UINT64_C(1)<<slot)&&e.peer[slot]==peer&&e.attack_count==t.sounds);
        if(t.sounds){assert(t.sound==113&&e.attack[0].kind==ZT_MP_ATTACK_ALERT&&e.attack[0].sound==113&&!e.attack[0].hit);alerts++;if(mode==5)neighbors++;}
        else if(ram[a+52]!=state)turns++;else walks++;
        for(unsigned j=0;j<65536;j++){
            if((j>=0x119c&&j<0x11e8)||(j>=0xef00&&j<0xf004)||(j>=0xdec&&j<0xdf0))assert(ram[j]==before[j]);
            else if(ram[j]!=ref[j]){fprintf(stderr,"patrol case=%u mode=%u offset=%04x got=%02x ref=%02x\n",k,mode,j,ram[j],ref[j]);assert(0);}
        }
    }
    printf("PASS 8192 patrol differential comparisons: turns=%u walks=%u alerts=%u neighbor-alert cases=%u\n",turns,walks,alerts,neighbors);
}
int main(int argc,char **argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));patrol_cases();return 0;}
