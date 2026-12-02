#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../src/multiplayer/zt_mp_lifecycle.h"
static ZtMpArmedDriver driver={{rom,sizeof rom,zt_mp_combat_native_hit,NULL},2,1,NULL};
static ZtMpBackend ops={new_level,free_level,new_member,free_member,attach,detach,zt_mp_armed_coordinator_tick,no_render};
static void start390(ZtMpSession*s,unsigned mode,unsigned limit,unsigned humans,unsigned bots){
    ZtMpSetup z;zt_mp_defaults(&z);z.enabled=1;z.level=16;z.humans=humans;z.bots=bots;z.deathmatch=mode;z.score_limit=limit;z.time_limit=0;driver.humans=humans;driver.deathmatch=mode;
    assert(zt_mp_start(s,&z,&ops,&driver));
    for(unsigned i=0;i<humans+bots;i++){ZtMpCombatMember*m=s->actors[i];uint8_t*r=m->ram;init_member(r,16,0,0,3200+300*i%4000,3200);put(r,0x1036,8);put(r,0x1038,0x1000);r[0x104f]=1;r[0x1050]=8;r[0x1051]=255;}
}
static void deathmatch390(void){
    ZtMpSession s={0};start390(&s,1,0,2,0);ZtMpCombatMember*a=s.actors[0],*b=s.actors[1];ZtMpCombatWorld*v=s.worlds[16].context;
    ZtMpLifecycle*t=zt_mp_lifecycle_create(&s,3);assert(t);put(b->ram,0xde4,1);put(b->ram,0xde6,1);put(b->ram,0x1038,0x0200);
    ZtMpCommand cmd[36]={0};cmd[0].pad=16;uint64_t out=99;assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&!out&&!b->alive&&s.score[0]==1&&zt_mp_lifecycle_due(t,1)==4);
    unsigned ammo=w(a->ram,0x1038);cmd[0].pad=0;cmd[1].pad=16;assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&!out&&!b->alive);assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&!out&&!b->alive);
    memset(v->ram+0x7cd6,1,1024);assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&!out&&!b->alive&&zt_mp_lifecycle_due(t,1)==4);
    put(a->ram,0xdec,3500);put(a->ram,0xdee,3200);unsigned preferred=(3200>>8)*32+(3500>>8),safe=preferred+1;v->ram[0x7cd6+preferred]=0;v->ram[0x7cd6+safe]=0;
    assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&out==2&&b->alive&&!zt_mp_lifecycle_due(t,1)&&s.score[0]==1);
    assert(w(b->ram,0xde4)==100&&w(b->ram,0x1038)==0x1000&&b->ram[0x32]==0&&w(b->ram,0xdec)==(safe%32)*256+128&&w(b->ram,0xdee)==(safe/32)*256+128&&w(a->ram,0x1038)==ammo);
    assert(v->clock.last_tick==5&&s.ticks==5&&s.worlds[16].ticks==5);zt_mp_lifecycle_free(t);zt_mp_stop(&s);
    puts("PASS native PvP kill, exact delay, blocked retry, occupied-cell avoidance, captured inventory restore, score preservation, no fire on respawn tick");
}
static void cross_level390(void){
    ZtMpSession s={0};start390(&s,1,0,2,0);ZtMpLifecycle*t=zt_mp_lifecycle_create(&s,2);assert(t);assert(zt_mp_move(&s,1,17));
    ZtMpCombatWorld*a=s.worlds[16].context,*b=s.worlds[17].context;ZtMpCombatMember*m=s.actors[0],*n=s.actors[1];ZtMpCommand cmd[36]={0};uint64_t out=99;
    unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(b->ram,&b->life,&slot,&gen)==1);unsigned p=0x11e8+76*slot;put(b->ram,p+32,3200);put(b->ram,p+34,3200);lng(b->ram,p+18,0xdead);assert(zt_mp_pool_refresh(b->ram,&b->life));
    ZtMpSession before=s;ZtMpCombatWorld aw=*a,bw=*b;uint8_t*saved=malloc(4*65536);assert(saved);memcpy(saved,a->ram,65536);memcpy(saved+65536,b->ram,65536);memcpy(saved+2*65536,m->ram,65536);memcpy(saved+3*65536,n->ram,65536);
    cmd[0].pad=1;assert(!zt_mp_lifecycle_tick(t,&s,cmd,&out)&&out==99);assert(!memcmp(&before,&s,sizeof s)&&!memcmp(&aw,a,sizeof aw)&&!memcmp(&bw,b,sizeof bw));assert(!memcmp(saved,a->ram,65536)&&!memcmp(saved+65536,b->ram,65536)&&!memcmp(saved+2*65536,m->ram,65536)&&!memcmp(saved+3*65536,n->ram,65536));
    init_world(b->ram,17);memset(&b->life,0,sizeof b->life);assert(zt_mp_pool_refresh(b->ram,&b->life));
    assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&!out&&s.ticks==1&&a->clock.last_tick==1&&b->clock.last_tick==1);free(saved);
    uint8_t*old=n->ram;n->ram=m->ram;assert(!zt_mp_lifecycle_tick(t,&s,cmd,&out)&&s.ticks==1);n->ram=old;
    n->alive=0;put(n->ram,0xde4,0);n->ram[0x1029]=3;assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&!out&&zt_mp_lifecycle_due(t,1)==4);assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&!out);assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&out==2&&n->alive&&n->ram[0x28fc]==17&&n->ram[0x1029]==3&&w(n->ram,0x1026)==0x88d6);zt_mp_lifecycle_free(t);zt_mp_stop(&s);
    puts("PASS two-level atomic rollback/retry, invalid pose guard, independent destination-floor respawn");
}
static void final390(void){
    for(unsigned mode=0;mode<2;mode++){
        ZtMpSession s={0};start390(&s,mode,1,2,0);ZtMpCombatMember*b=s.actors[1];ZtMpLifecycle*t=zt_mp_lifecycle_create(&s,1);assert(t);ZtMpCommand cmd[36]={0};uint64_t out=77;
        if(mode){put(b->ram,0xde4,1);put(b->ram,0xde6,1);cmd[0].pad=16;assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&!out&&!b->alive&&s.finished&&s.score[0]==1);assert(!zt_mp_lifecycle_tick(t,&s,cmd,&out));}
        else{b->alive=0;put(b->ram,0xde4,0);for(unsigned i=0;i<4;i++)assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&!out&&!b->alive&&!zt_mp_lifecycle_due(t,1));}
        zt_mp_lifecycle_free(t);zt_mp_stop(&s);
    }puts("PASS score-limit termination and no automatic Co-op respawn");
}
static void full390(void){
    ZtMpSession s={0};start390(&s,0,0,4,32);ZtMpLifecycle*t=zt_mp_lifecycle_create(&s,1);assert(t);ZtMpCommand cmd[36]={0};uint64_t out=0;assert(zt_mp_lifecycle_tick(t,&s,cmd,&out)&&!out&&s.ticks==1);zt_mp_lifecycle_free(t);zt_mp_stop(&s);puts("PASS all 36 participant slots in lifecycle tick");
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));deathmatch390();cross_level390();final390();full390();return 0;}
