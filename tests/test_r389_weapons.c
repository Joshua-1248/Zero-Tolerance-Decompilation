#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../src/multiplayer/zt_mp_weapon.h"
#include "../src/multiplayer/zt_mp_view.h"
#include "native_quicksave_r320.h"
static uint8_t target_ram[65536];
static void armed(uint8_t*r,unsigned level,unsigned floor,unsigned k,unsigned x,unsigned y){
    init_member(r,level,floor,0,x,y);put(r,0x1036,k);put(r,0x1038,0x1000);r[0x104f]=1;r[0x1050]=(uint8_t)k;r[0x1051]=255;put(r,0x1058,0);put(r,0x105a,0);
}
static unsigned sounds_seen;
static int audio_sink(void *u,const ZtMpCombatSound *events,size_t n){(void)u;assert(n&&events[0].sound);sounds_seen+=(unsigned)n;return 1;}
static void integrated(void){
    ZtMpArmedDriver d={{rom,sizeof rom,zt_mp_combat_native_hit,NULL},2,1,NULL};
    ZtMpBackend ops={new_level,free_level,new_member,free_member,attach,detach,zt_mp_armed_coordinator_tick,no_render};
    for(unsigned mode=0;mode<2;mode++){
        d.deathmatch=mode;ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.level=16;setup.humans=2;setup.bots=0;setup.deathmatch=mode;setup.score_limit=1;
        ZtMpSession s={0};assert(zt_mp_start(&s,&setup,&ops,&d));ZtMpCombatWorld *v=s.worlds[16].context;ZtMpCombatMember *a=s.actors[0],*b=s.actors[1];
        armed(a->ram,16,0,8,3200,3200);armed(b->ram,16,0,8,3500,3200);put(b->ram,0xde4,1);put(b->ram,0xde6,1);
        ZtMpCommand cmd[36]={0};cmd[0].pad=16;int rc=zt_mp_armed_session_tick(&s,cmd);printf("session mode=%u rc=%d hit=%u hp=%u score=%u\n",mode,rc,v->result.weapons[0].hit,w(b->ram,0xde4),s.score[0]);fflush(stdout);assert(rc);assert(w(a->ram,0x1038)<0x1000);
        assert(mode?(!b->alive&&s.score[0]==1&&s.finished&&v->result.pvp_defeated[0]==2):(b->alive&&w(b->ram,0xde4)==1&&!s.score[0]&&!s.finished));
        ZtMpCombatAudioCursor cur={0};sounds_seen=0;assert(zt_mp_combat_audio(v,0,&cur,audio_sink,NULL)==1&&sounds_seen);assert(zt_mp_combat_audio(v,0,&cur,audio_sink,NULL)==0);zt_mp_stop(&s);
    }
    d.deathmatch=1;d.humans=1;ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.level=16;setup.humans=1;setup.bots=1;setup.deathmatch=1;setup.score_limit=1;ZtMpSession s={0};assert(zt_mp_start(&s,&setup,&ops,&d));
    ZtMpCombatMember *a=s.actors[0],*b=s.actors[1];armed(a->ram,16,0,8,3500,3200);armed(b->ram,16,0,8,3200,3200);put(a->ram,0xde4,1);put(a->ram,0xde6,1);ZtMpCommand cmd[36]={0};assert(zt_mp_armed_session_tick(&s,cmd));assert(!a->alive&&b->alive&&s.score[1]==1&&s.finished);zt_mp_stop(&s);
    puts("PASS armed coordinator co-op friendly fire suppression, PvP defeat/score/limit, once-only sound journal and autonomous bot kill");
}
static void npc_and_rollback(void){
    for(unsigned mode=0;mode<2;mode++){
        init_world(world_ram,16);armed(private_ram,16,0,8,3200,3200);armed(target_ram,16,1,8,3500,3200);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(world_ram,&life,&slot,&gen)==1);unsigned p=0x11e8+76*slot;
        put(world_ram,p+4,0x40);put(world_ram,p+32,3500);put(world_ram,p+34,3200);put(world_ram,p+54,2000);world_ram[p+31]=100;world_ram[p+62]=5;world_ram[p+52]=8;world_ram[p+53]=5;lng(world_ram,p+10,0x1afc6);lng(world_ram,p+18,0x1a92a);lng(world_ram,p+6,0xff119c);assert(zt_mp_pool_refresh(world_ram,&life));
        if(mode){unsigned j;uint64_t g;assert(zt_mp_pool_allocate(world_ram,&life,&j,&g)==1);unsigned q=0x11e8+76*j;lng(world_ram,q+18,0xdead);put(world_ram,q+32,3400);put(world_ram,q+34,3200);assert(zt_mp_pool_refresh(world_ram,&life));}
        ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[1]=(ZtMpCombatMember){target_ram,NULL,1};ZtMpCommand cmd[36]={0};cmd[0].pad=16;ZtMpActorClock clock={0};ZtMpCombatResult e={0};ZtMpActorLife saved=life;memcpy(old_world,world_ram,65536);memcpy(old_member,private_ram,65536);memcpy(ref,target_ram,65536);
        int rc=zt_mp_gameplay_armed_tick(world_ram,&life,&clock,1,3,m,cmd,rom,sizeof rom,zt_mp_combat_native_hit,NULL,zt_mp_weapon_step,0,&e);printf("npc mode=%u rc=%d hp=%u hit=%u\n",mode,rc,w(world_ram,p+54),e.weapons[0].hit);fflush(stdout);
        if(mode){assert(rc==0&&!memcmp(old_world,world_ram,65536)&&!memcmp(old_member,private_ram,65536)&&!memcmp(ref,target_ram,65536)&&!memcmp(&saved,&life,sizeof life)&&!clock.initialized);}
        else{assert(rc==1&&e.weapons[0].hit&&e.weapons[0].slot==slot&&w(world_ram,p+54)<2000&&w(private_ram,0x1038)<0x1000&&e.weapon_listeners[0]==1&&w(target_ram,0xde4)==100);}
    }
    puts("PASS native NPC injury via participant weapon, other-floor exclusion and late scheduler rollback");
}
static const ZTR158Game *real_source;
static uint32_t real_pixels[4][256*80];
static int real_render(void *u,void *wld,unsigned id,void *p,unsigned viewer,ZtMpFrame *out){(void)u;(void)id;return viewer<4&&zt_mp_native_view(real_source,wld,p,real_pixels[viewer],out);}
static void real_views(const char *path){
    ZTR158Game *boot=calloc(1,sizeof *boot),*g=calloc(1,sizeof *g);assert(boot&&g&&!zt_r164_game_init_boot(boot,rom,sizeof rom));assert(zt_r158_game_start(boot)==ZT_R158_AT_VBLANK);assert(!zt_r325_prepare(boot,g,path));assert(zt_r158_game_start(g)==ZT_R158_AT_VBLANK);zt_r158_game_stop(boot);free(boot);
    for(unsigned i=0;i<120;i++)assert(zt_r158_game_vblank(g,0,0)==ZT_R158_AT_VBLANK);
    assert(g->head_valid);memcpy(world_ram,g->head_ram,65536);memcpy(private_ram,world_ram,65536);memcpy(target_ram,world_ram,65536);put(target_ram,0xe04,(w(private_ram,0xe04)+128)&511);memcpy(old_world,world_ram,65536);
    ZtMpCombatWorld world={.ram=world_ram};ZtMpCombatMember a={private_ram,NULL,1},b={target_ram,NULL,1};static uint32_t px[2][256*80],combined[512*80];ZtMpFrame frames[2]={0};
    int rc=zt_mp_native_view(g,&world,&a,px[0],&frames[0]);printf("real native view level=%u floor=%u rc=%d\n",world_ram[0x28fc],world_ram[0x1029],rc);fflush(stdout);assert(rc&&zt_mp_native_view(g,&world,&b,px[1],&frames[1]));assert(memcmp(px[0],px[1],sizeof px[0])&&zt_mp_compose(2,frames,combined,512,80,512));assert(!memcmp(world_ram,old_world,65536)&&!memcmp(g->head_ram,old_world,65536));
    for(unsigned y=0;y<80;y++){assert(!memcmp(combined+y*512,px[0]+y*256,256*4));assert(!memcmp(combined+y*512+256,px[1]+y*256,256*4));}
    real_source=g;ZtMpSession session={0};session.running=1;session.setup.humans=2;session.setup.spycam=1;session.ops.render=real_render;session.actors[0]=&a;session.actors[1]=&b;session.level[0]=session.level[1]=world_ram[0x28fc];session.worlds[session.level[0]].context=&world;session.spy[0]=0;session.spy[1]=1;
    assert(zt_mp_render(&session,combined,512,80,512));assert(zt_mp_spy(&session,0,1)&&zt_mp_render(&session,combined,512,80,512));for(unsigned y=0;y<80;y++)assert(!memcmp(combined+y*512,combined+y*512+256,256*4));
    /* Observe the real saved world's current supported-branch coverage. */
    ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));printf("real save actors=%u selected=%u phase=%u pending=%u\n",life.snapshot.count,w(private_ram,0x1036+4*private_ram[0x104a]),w(private_ram,0x105a),private_ram[0x1051]);
    ZtMpCombatMember members[36]={{0}};members[0]=a;members[1]=b;ZtMpCommand idle[36]={0};ZtMpActorClock clock={0};ZtMpCombatResult result={0};int tick=zt_mp_gameplay_armed_tick(world_ram,&life,&clock,1,3,members,idle,rom,sizeof rom,zt_mp_combat_native_hit,NULL,zt_mp_weapon_step,0,&result);printf("real saved world armed idle tick result=%d (diagnostic, not playthrough)\n",tick);if(tick!=1){assert(!memcmp(old_world,world_ram,65536));ZtMpTileResult tile;ZtMpWeaponEvent e;int movement=zt_mp_gameplay_move(world_ram,private_ram,rom,sizeof rom,0,0,&tile);int weapon=zt_mp_weapon_step(world_ram,&life,&a,0,3,members,0,0,0,rom,sizeof rom,&e);printf("real idle diagnostic movement=%d weapon=%d selected_reg=%u cooldown=%u busy=%u queue=%04x%04x\n",movement,weapon,private_ram[0x1050],w(private_ram,0x1058),w(private_ram,0x8002),w(world_ram,0xec2),w(world_ram,0xec4));memcpy(world_ram,old_world,65536);}

    target_ram[0x1029]=(target_ram[0x1029]+1)%16;assert(!zt_mp_native_view(g,&world,&b,px[1],&frames[1]));zt_r158_game_stop(g);free(g);
    puts("PASS two distinct native real-save views, split composition, nonmutation, unsupported-floor guard");
}
int main(int argc,char**argv){assert(argc==2||argc==3);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    for(unsigned k=8;k<=14;k+=2){
        init_world(world_ram,16);armed(private_ram,16,0,k,3200,3200);armed(target_ram,16,0,k,3500,3200);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));
        ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[1]=(ZtMpCombatMember){target_ram,NULL,1};ZtMpWeaponEvent e={0};
        int rc=zt_mp_weapon_step(world_ram,&life,&m[0],0,3,m,1,16,0,rom,sizeof rom,&e);
        printf("k=%u rc=%d kind=%u sound=%u hit=%u target=%u mag=%u ammo=%04x phase=%u heading=%u dx=%04x dy=%04x\n",k,rc,e.kind,e.sounds[0],e.hit,e.peer,e.magnitude,w(private_ram,0x1038),w(private_ram,0x105a),w(private_ram,0xe04),w(private_ram,0xe00),w(private_ram,0xe02));fflush(stdout);assert(rc==1&&e.hit&&e.peer==1&&w(private_ram,0x1038)<0x1000);
    }
    integrated();npc_and_rollback();if(argc==3)real_views(argv[2]);
    return 0;
}
