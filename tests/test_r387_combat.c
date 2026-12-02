#define main r374_main_unused
#include "test_r374_pickups.c"
#undef main
#include "../src/multiplayer/zt_mp_actor_pool.h"
extern void f_0131E8(ZTCpu *);
static uint8_t ref[65536],before[65536];
static unsigned at(unsigned i){return 0x11e8u+i*76u;}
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
    Trace t={0};ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.raster_hook=observe;active_trace=&t;
    f_0131E8(&c);assert(!c.fault&&c.a[7]==0xfff004&&!t.muted);return t;
}
static void init_actor(unsigned a,unsigned floor,unsigned x,unsigned y,unsigned state,unsigned timer){
    w(a+32,x);w(a+34,y);w(a+56,x+24);w(a+58,y);ram[a+50]=floor;ram[a+52]=state;ram[a+53]=timer;w(a+54,200);l(a+18,0x1a92a);l(a+6,0xff119c);l(a+22,0x13298);
}
#include "../src/multiplayer/zt_mp_combat.h"
extern void f_00D800(ZTCpu *);
extern void f_00D7DC(ZTCpu *);
static uint8_t players[3][65536],initial[3][65536],expected[65536];
static unsigned calls,fail_at;
static int injury(void *u,uint8_t *r,const uint8_t *cart,size_t len,unsigned fire,uint16_t mag,uint16_t dx,uint16_t dy){
    (void)u;if(++calls==fail_at)return -1;
    ZTCpu c={0};c.ram=r;c.rom=cart;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.d[0]=mag;c.d[3]=dx;c.d[4]=dy;
    if(fire)f_00D7DC(&c);else f_00D800(&c);return !c.fault&&c.a[7]==0xfff004?1:-1;
}
static unsigned get(const uint8_t *r,unsigned a){return (unsigned)r[a]*256+r[a+1];}
static void player(unsigned i,unsigned level,unsigned floor,unsigned character,unsigned health,unsigned armor){
    init(3,0,0,0);w(0xde4,health);w(0xde6,health);w(0x1030,character);ram[0x28fc]=level;ram[0x1029]=floor;w(0xdec,i==0?3200:6000);w(0xdee,3200);w(0xeb2,0);if(armor){w(0x1036,3);w(0x1038,armor*256);ram[0x104f]=1;w(0x1064,0);}memcpy(players[i],ram,65536);
}
static void world(unsigned level,unsigned floor,ZtMpActorLife *life,unsigned count){
    memset(ram,0,65536);ram[0x28fc]=level;ram[0x1029]=floor;w(0xdec,3200);w(0xdee,3200);w(0xeb6,1);l(6,0x1234abcd);assert(zt_mp_pool_refresh(ram,life));unsigned slot;uint64_t gen;
    for(unsigned i=0;i<count;i++)assert(zt_mp_pool_allocate(ram,life,&slot,&gen)==1);
}
static void compare_injury(unsigned k,unsigned rollback){
    unsigned level=k%48,floor=k%16,target=k%36,other=(target+1)%36,far=(target+2)%36,armor=(k/16)%4;
    player(0,level,floor,k%5,100,armor);player(1,level,floor,(k+1)%5,100,0);player(2,level,(floor+1)%16,(k+2)%5,100,0);memcpy(initial,players,sizeof initial);
    ZtMpCombatMember actors[36]={0};actors[target]=(ZtMpCombatMember){players[0],NULL,1};actors[other]=(ZtMpCombatMember){players[1],NULL,1};actors[far]=(ZtMpCombatMember){players[2],NULL,1};uint64_t mask=(UINT64_C(1)<<target)|(UINT64_C(1)<<other)|(UINT64_C(1)<<far);
    ZtMpActorLife life={0};world(level,floor,&life,2);unsigned a=at(life.snapshot.order[0]),b=at(life.snapshot.order[1]);init_actor(a,floor,3400,3200,9,7);init_actor(b,floor,3416,3200,9,7);if(rollback==1)l(b+18,0xdead);assert(zt_mp_pool_refresh(ram,&life));ZtMpActorLife old=life;memcpy(before,ram,65536);
    ZtMpActorClock clock={0};ZtMpCombatResult result={0},old_result=result;calls=0;fail_at=rollback==2?2:0;
    int rc=zt_mp_combat_tick(ram,&life,&clock,1,mask,actors,rom,sizeof rom,injury,NULL,&result);
    if(rollback){assert(rc==0&&calls==(rollback==1?1:2)&&!memcmp(ram,before,65536)&&!memcmp(&old,&life,sizeof life)&&!clock.initialized&&!memcmp(&old_result,&result,sizeof result)&&!memcmp(initial,players,sizeof initial));return;}
    assert(rc==1&&calls==2&&result.behavior.attack_count==2&&clock.last_tick==1);memcpy(expected,initial[0],65536);
    for(unsigned i=0;i<2;i++){ZtMpActorAttackEvent *e=&result.behavior.attack[i];assert(e->peer==target&&e->hit&&e->sound==30&&!e->target_generation);assert(result.listeners[i]==((UINT64_C(1)<<target)|(UINT64_C(1)<<other)));assert(injury(NULL,expected,rom,sizeof rom,0,e->magnitude,e->dx,e->dy)==1);}
    static const unsigned spans[][2]={{0xde4,0xde8},{0xdf0,0xdf4},{0xe1c,0xe1e},{0xe20,0xe22},{0xe24,0xe26},{0x1036,0x1050},{0x1051,0x1057},{0x105e,0x1068},{0x1072,0x1074},{0x2728,0x272a}};
    for(unsigned i=0;i<sizeof spans/sizeof spans[0];i++)assert(!memcmp(players[0]+spans[i][0],expected+spans[i][0],spans[i][1]-spans[i][0]));
    assert(!memcmp(players[1],initial[1],65536)&&!memcmp(players[2],initial[2],65536));assert(get(players[0],0xde4)==get(expected,0xde4));assert(!!result.injured==(get(expected,0xde4)!=100));
    memcpy(before,ram,65536);old=life;old_result=result;assert(zt_mp_combat_tick(ram,&life,&clock,1,mask,actors,rom,sizeof rom,injury,NULL,&result)==-1&&!memcmp(before,ram,65536)&&!memcmp(&old,&life,sizeof old)&&!memcmp(&old_result,&result,sizeof result));
}
static int accept(void *u,const ZtMpActorAttackEvent *e){(void)u;(void)e;return 1;}
static void native_compare(unsigned mode){
    unsigned death=mode==1||mode==4;
    for(unsigned k=0;k<1024;k++){
        unsigned level=k%48,floor=k%16,peer=k%36;ZtMpActorLife life={0};world(level,floor,&life,death?1:2);unsigned src=life.snapshot.order[0],a=at(src),target=death?0:life.snapshot.order[1],b=at(target);
        init_actor(a,floor,3400,3200,death?10:9,death?1:7);
        if(death){w(a+54,0xffff);w(a+4,0x00d5);ram[a+48]=(k/16)&1;w(0x272c,mode==4?0:1);w(a+42,44);w(a+44,-24);if(mode==4){w(0x272a,floor);w(0x2730,(k/16)%2?5:0);w(0x90e,k%17);unsigned n=(k/16)%4==0?0:(k/16)%4==1?5:(k/16)%4==2?101:1;ram[0x7bc6+1]=41;ram[0x7bc6+2]=101;for(unsigned j=0;j<n;j++)ram[0x7cd6+floor*1024+j]=1+j%2;}}
        else{w(b+32,3200);w(b+34,3200);ram[b+50]=floor;l(b+10,mode>=2?0x1afc6:0x1570c);l(a+6,0xff0000u+b);w(b+54,mode==3?1:1000);ram[b+31]=100;}
        assert(zt_mp_pool_refresh(ram,&life));memcpy(ref,ram,65536);memcpy(before,ram,65536);Trace t=native_pass();ZtMpActorPeer peers[36]={0};ZtMpActorAttackPeer profiles[36]={0};peers[peer]=(ZtMpActorPeer){1,1,level,floor,3200,3200};ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};
        int rc=zt_mp_actor_behavior_pass_combat(ram,&life,&clock,1,rom,sizeof rom,peers,NULL,profiles,accept,NULL,&e);assert(rc==1&&e.attack_count==1&&e.attack[0].sound==t.sound);
        if(mode==2)assert(t.sounds==2&&e.attack[0].target_sound==113);else assert(t.sounds==1&&!e.attack[0].target_sound);
        if(death)assert(e.deaths==(UINT64_C(1)<<src)&&e.attack[0].kind==ZT_MP_ATTACK_DEATH);else assert(e.attack[0].hit&&e.attack[0].peer==36&&e.attack[0].target_slot==target&&e.attack[0].target_generation==life.generation[target]);
        for(unsigned j=0;j<65536;j++){if((j>=0x119c&&j<0x11e8)||(j>=0xef00&&j<0xf004))assert(ram[j]==before[j]);else if(ram[j]!=ref[j]){fprintf(stderr,"native comparison death=%u k=%u offset=%04x got=%02x expected=%02x\n",death,k,j,ram[j],ref[j]);assert(0);}}
    }
}
static unsigned batches,sound_count,sound_ids[128];
static int sink(void *u,const ZtMpCombatSound *events,size_t n){
    if(u)return 0;
    batches++;sound_count=(unsigned)n;for(size_t i=0;i<n;i++)sound_ids[i]=events[i].sound;return 1;
}
static int new_level(void *u,unsigned level,void **out){
    (void)u;ZtMpCombatWorld *v=calloc(1,sizeof *v);if(!v)return 0;v->ram=malloc(65536);if(!v->ram){free(v);return 0;}
    world(level,3,&v->life,1);init_actor(at(0),3,3400,3200,9,7);assert(zt_mp_pool_refresh(ram,&v->life));memcpy(v->ram,ram,65536);*out=v;return 1;
}
static void free_level(void *u,void *p){(void)u;ZtMpCombatWorld *v=p;free(v->ram);free(v);}
static int new_member(void *u,unsigned i,unsigned character,void **out){(void)u;ZtMpCombatMember *m=calloc(1,sizeof *m);if(!m)return 0;m->ram=malloc(65536);if(!m->ram){free(m);return 0;}player(i%3,0,3,character,100,0);memcpy(m->ram,players[i%3],65536);m->alive=1;*out=m;return 1;}
static void free_member(void *u,void *p){(void)u;ZtMpCombatMember *m=p;free(m->ram);free(m);}
static int attach(void *u,void *w,unsigned i,void *p){(void)u;(void)i;ZtMpCombatMember *m=p;ZtMpCombatWorld *v=w;m->ram[0x28fc]=v->ram[0x28fc];return 1;}
static void detach(void *u,void *w,unsigned i,void *p){(void)u;(void)w;(void)i;(void)p;}
static int unused_render(void *u,void *w,unsigned i,void *p,unsigned viewer,ZtMpFrame *out){(void)u;(void)w;(void)i;(void)p;(void)viewer;(void)out;return 0;}
static void coordinator(void){
    ZtMpCombatDriver d={rom,sizeof rom,zt_mp_combat_native_hit,NULL};ZtMpBackend ops={new_level,free_level,new_member,free_member,attach,detach,zt_mp_combat_coordinator_tick,unused_render};
    for(unsigned mode=0;mode<2;mode++){
        ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.deathmatch=mode;setup.level=16;setup.humans=2;ZtMpSession s={0};assert(zt_mp_start(&s,&setup,&ops,&d));ZtMpCommand cmds[36]={0};
        ZtMpCombatWorld *a=s.worlds[16].context;assert(zt_mp_tick(&s,cmds)&&a->clock.last_tick==1&&a->result.behavior.attack_count==1&&a->result.behavior.attack[0].peer==0&&a->result.injured==1);
        ZtMpCombatAudioCursor cursors[2]={{0}};batches=0;assert(zt_mp_combat_audio(a,0,&cursors[0],sink,&s)==0&&!cursors[0].initialized);assert(zt_mp_combat_audio(a,0,&cursors[0],sink,NULL)==1&&batches==1&&sound_count==1&&sound_ids[0]==30);assert(zt_mp_combat_audio(a,0,&cursors[0],sink,NULL)==0&&batches==1);
        assert(zt_mp_spy(&s,1,0)&&zt_mp_combat_audio(a,s.spy[1],&cursors[1],sink,NULL)==1&&batches==2);
        assert(zt_mp_move(&s,1,17));ZtMpCombatWorld *b=s.worlds[17].context;assert(a!=b&&s.worlds[16].members==1&&s.worlds[17].members==2);
        /* Put the moved member within the second world's firing range. */
        ZtMpCombatMember *m=s.actors[1];m->ram[0xdec]=12;m->ram[0xded]=128;
        assert(zt_mp_tick(&s,cmds)&&a->clock.last_tick==2&&b->clock.last_tick==2&&b->result.behavior.attack_count==1&&b->result.behavior.attack[0].peer==1&&b->result.listeners[0]==2);
        assert(zt_mp_combat_audio(b,0,&cursors[0],sink,NULL)==1&&batches==2); /* unrelated floor/map not delivered */
        assert(zt_mp_combat_audio(b,1,&cursors[1],sink,NULL)==1&&batches==3);
        /* Reject unhandled player input, not pretend to simulate movement. */
        cmds[0].pad=1;assert(!zt_mp_tick(&s,cmds)&&s.faulted&&s.ticks==2);zt_mp_stop(&s);
    }
    puts("PASS two coordinator mode fixtures, shared world clock, cross-level transition, scoped Spycam audio, atomic sink refusal, duplicate suppression and unhandled input guard");
}
static void expanded_and_defeat(void){
    unsigned level=16,floor=3;player(0,level,floor,0,100,1);player(1,level,floor,1,100,0);
    struct zt_native_bank bank;assert(!zt_native_import(&bank,players[0],65536,rom,sizeof rom));assert(!zt_native_publish(&bank,players[0],65536,rom,sizeof rom));
    ZtMpCombatMember actors[36]={{players[0],&bank,1},{players[1],NULL,1}};
    ZtMpActorLife life={0};world(level,floor,&life,2);init_actor(at(life.snapshot.order[0]),floor,3400,3200,9,7);init_actor(at(life.snapshot.order[1]),floor,3416,3200,9,7);assert(zt_mp_pool_refresh(ram,&life));
    ZtMpActorClock clock={0};ZtMpCombatResult e={0};struct zt_native_bank old=bank;memcpy(initial,players,sizeof initial);memcpy(before,ram,65536);ZtMpActorLife saved=life;
    calls=0;fail_at=2;assert(zt_mp_combat_tick(ram,&life,&clock,1,3,actors,rom,sizeof rom,injury,NULL,&e)==0&&!memcmp(&bank,&old,sizeof bank)&&!memcmp(initial,players,sizeof initial)&&!memcmp(before,ram,65536)&&!memcmp(&life,&saved,sizeof life));
    assert(zt_mp_combat_tick(ram,&life,&clock,1,3,actors,rom,sizeof rom,zt_mp_combat_native_hit,NULL,&e)==1);assert(!zt_native_sync(&bank,players[0],65536));assert(get(players[0],0xde4)<100);
    /* Two attacks: first kills participant 0, second selects participant 1. */
    player(0,level,floor,0,1,0);player(1,level,floor,1,100,0);players[1][0xdec]=13;players[1][0xded]=0;actors[0].bank=NULL;actors[0].alive=actors[1].alive=1;memset(&life,0,sizeof life);memset(&clock,0,sizeof clock);world(level,floor,&life,2);init_actor(at(life.snapshot.order[0]),floor,3400,3200,9,7);init_actor(at(life.snapshot.order[1]),floor,3416,3200,9,7);assert(zt_mp_pool_refresh(ram,&life));
    /* Participant 1 needs to be farther than 0 for the first attack. */
    players[1][0xdec]=11;players[1][0xded]=128;
    assert(zt_mp_combat_tick(ram,&life,&clock,1,3,actors,rom,sizeof rom,zt_mp_combat_native_hit,NULL,&e)==1&&e.defeated==1&&!actors[0].alive&&actors[1].alive&&e.behavior.attack[0].peer==0&&e.behavior.attack[1].peer==1);
    puts("PASS expanded armor bank debit/rollback and same-tick defeat/retarget");
}
static void corpses(void){
    unsigned sounds=0,removed=0;
    for(unsigned k=0;k<2048;k++){
        unsigned level=k%48,floor=k%16,peer=k%36,mode=(k/16)%8;ZtMpActorLife life={0};world(level,floor,&life,1);unsigned a=at(0),x=mode==6?5000:mode==7?3240:3400,y=3200;
        init_actor(a,floor,x,y,mode==7?12:11,0);l(a+18,k&1?0x1aeb4:0x1b97a);l(a+22,0x14454);ram[a+71]=53;ram[0x62c6+53]=5;
        if(mode<4){unsigned prop=(unsigned[]){6,7,131,132}[mode];ram[0x7bc6+1]=(uint8_t)prop;ram[0x7cd6+floor*1024+(y/256)*32+x/256]=1;}
        else if(mode<6){w(a+42,k&32?45:-45);w(a+44,k&64?31:-31);}
        w(0xeb6,(k/16)%4);assert(zt_mp_pool_refresh(ram,&life));memcpy(ref,ram,65536);memcpy(before,ram,65536);Trace t=native_pass();ZtMpActorPeer peers[36]={0};ZtMpActorAttackPeer profiles[36]={0};peers[peer]=(ZtMpActorPeer){1,1,level,floor,3200,3200};ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};
        int rc=zt_mp_actor_behavior_pass_combat(ram,&life,&clock,1,rom,sizeof rom,peers,NULL,profiles,accept,NULL,&e);assert(rc==1&&e.corpses==1&&e.attack_count==t.sounds);if(e.attack_count){assert(e.attack[0].sound==t.sound&&t.sound==54);sounds++;}if(e.gate.removed)removed++;
        for(unsigned j=0;j<65536;j++){if((j>=0x119c&&j<0x11e8)||(j>=0xef00&&j<0xf004))assert(ram[j]==before[j]);else if(ram[j]!=ref[j]){fprintf(stderr,"corpse k=%u offset=%04x got=%02x expected=%02x\n",k,j,ram[j],ref[j]);assert(0);}}
    }
    printf("PASS 2048 corpse updates, %u wall sounds, %u fallback removals\n",sounds,removed);
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    for(unsigned i=0;i<576;i++){compare_injury(i,0);}puts("PASS 576 two-hit participant transactions (1152 native injury calls), 36 IDs, 48 maps, 16 floors, 5 characters, four vest amounts");
    for(unsigned i=0;i<128;i++){compare_injury(i,1);compare_injury(i,2);}puts("PASS 256 late actor/callback atomic rollbacks");
    native_compare(0);puts("PASS 1024 NPC-directed native list-stage comparisons");native_compare(1);puts("PASS 1024 native death/corpse transition comparisons");native_compare(2);native_compare(3);puts("PASS 2048 active-enemy nonlethal/lethal NPC hit comparisons");native_compare(4);puts("PASS 1024 active objective count/queue death transitions");corpses();expanded_and_defeat();coordinator();return 0;
}
