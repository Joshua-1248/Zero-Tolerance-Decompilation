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
#include "../src/multiplayer/zt_mp_hud.h"
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    for(unsigned k=0;k<=14;k=k? k+2:8){
        init_world(world_ram,16);armed(private_ram,16,0,k,3200,3200);armed(target_ram,16,0,8,3320,3200);if(!k){put(private_ram,0x1038,0);put(private_ram,0x1030,3);}ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[1]=(ZtMpCombatMember){target_ram,NULL,1};
        unsigned sprites=0,hits=0,sounds=0;uint8_t prev=0;for(unsigned tick=0;tick<30;tick++){
            ZtMpWeaponEvent e={0};uint8_t pad=tick==2?16:0;int rc=zt_mp_weapon_step(world_ram,&life,&m[0],0,3,m,1,pad,prev,rom,sizeof rom,&e);prev=pad;assert(rc==1);hits+=e.hit;sounds+=e.sound_count;
            ZTNativeMenuVDP v={0};v.reg[5]=0x70;assert(zt_mp_hud_weapon_apply(&v,rom,sizeof rom,&e));if(!e.sprite_count)continue;sprites+=e.sprite_count;unsigned src=e.sprite_kind? (w(rom,0x11c98+4*e.sprite_kind)*65536u+w(rom,0x11c9a+4*e.sprite_kind)):e.sprite_source;
            assert(!memcmp(v.vram+0xa000,rom+src,672));for(unsigned i=0;i<e.sprite_count;i++){const uint8_t*d=v.vram+0xe000+8*(i+1);assert(!memcmp(d,e.sprite_sat[i],3)&&!memcmp(d+4,e.sprite_sat[i]+4,4)&&d[3]==(i+1<e.sprite_count?i+2:0));}
        }
        printf("weapon %u sprite_records=%u hits=%u sounds=%u\n",k,sprites,hits,sounds);fflush(stdout);assert(sprites&&sounds&&hits);
    }
    integrated();npc_and_rollback();puts("PASS native weapon descriptor/ROM art verification and combat regressions");return 0;
}
