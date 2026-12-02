#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../new/multiplayer/zt_mp_weapon.h"
static uint8_t target_ram[65536];
static void armed(uint8_t*r,unsigned level,unsigned floor,unsigned k,unsigned x,unsigned y){init_member(r,level,floor,0,x,y);put(r,0x1036,k);put(r,0x1038,0x1000);r[0x104f]=1;r[0x1050]=(uint8_t)k;r[0x1051]=255;}
static int accept_event(void*u,const ZtMpActorAttackEvent*e){unsigned*n=u;*n+=e->hit;return 1;}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom)&&zt_mp_native_effects_available());
const unsigned kinds[]={2,4,7,11,13};
for(unsigned i=0;i<5;i++){
 unsigned k=kinds[i];init_world(world_ram,16);armed(private_ram,16,0,k,3200,3200);armed(target_ram,16,1,8,3500,3200);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember m[36]={0};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[1]=(ZtMpCombatMember){target_ram,NULL,1};
 ZtMpActorPeer peers[36]={0};peers[0]=(ZtMpActorPeer){1,1,16,0,3200,3200};ZtMpActorAttackPeer profiles[36]={0};ZtMpActorClock clock={0};unsigned prev=0,spawned=0,hits=0,sounds=0,ticks=0;
 for(unsigned n=1;n<=160;n++){
  unsigned pad=n<=12?16:0;ZtMpWeaponEvent e={0};unsigned old=life.snapshot.count;
  int rc=zt_mp_weapon_step(world_ram,&life,&m[0],0,3,m,0,pad,prev,rom,sizeof rom,&e);prev=pad;
  if(rc!=1){printf("weapon kind=%u tick=%u fire-step=%d\n",k,n,rc);break;}
  if(life.snapshot.count>old)spawned+=life.snapshot.count-old;
  sounds+=e.sound_count;
  ZtMpActorBehaviorEffects out={0};rc=zt_mp_actor_behavior_pass_combat(world_ram,&life,&clock,n,rom,sizeof rom,peers,NULL,profiles,accept_event,&hits,&out);
  if(rc!=1){printf("weapon kind=%u tick=%u actor-step=%d\n",k,n,rc);break;}ticks++;
 }
 printf("kind=%u ticks=%u allocated=%u remaining=%u ammo=%04x hitcalls=%u sounds=%u\n",k,ticks,spawned,life.snapshot.count,w(private_ram,0x1038),hits,sounds);fflush(stdout);assert(ticks==160&&w(private_ram,0x1038)<0x1000&&sounds);if(k!=4)assert(spawned);
}
/* Real armed transaction: route native mine/grenade damage into the
 * participant injury routine, with a different-floor participant untouched. */
for(unsigned i=0;i<5;i++){
 unsigned k=kinds[i];init_world(world_ram,16);armed(private_ram,16,0,k,3200,3200);armed(target_ram,16,1,8,3500,3200);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember m[36]={0};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[1]=(ZtMpCombatMember){target_ram,NULL,1};ZtMpActorClock clock={0};unsigned ticks=0,injured=0;
 for(unsigned n=1;n<=160;n++){ZtMpCommand cmds[36]={0};cmds[0].pad=n<=12?16:0;ZtMpCombatResult out={0};int rc=zt_mp_gameplay_armed_tick(world_ram,&life,&clock,n,3,m,cmds,rom,sizeof rom,zt_mp_combat_native_hit,NULL,zt_mp_weapon_step,1,&out);if(rc!=1){printf("armed kind=%u tick=%u rc=%d\n",k,n,rc);break;}ticks++;injured|=(unsigned)out.injured;}
 printf("armed kind=%u ticks=%u health=%u other_floor=%u injured=%u\n",k,ticks,w(private_ram,0xde4),w(target_ram,0xde4),injured);fflush(stdout);assert(ticks==160&&w(target_ram,0xde4)==100);
}
/* Target-bearing effects: stationary native soldier hit record in open map
 * and wall beyond it. Keep health high enough to observe repeated injury. */
for(unsigned i=0;i<5;i++){
 unsigned k=kinds[i];init_world(world_ram,16);armed(private_ram,16,0,k,3200,3200);armed(target_ram,16,1,8,3500,3200);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(world_ram,&life,&slot,&gen)==1);unsigned a=0x11e8+76*slot;put(world_ram,a+4,0xdc);put(world_ram,a+32,3500);put(world_ram,a+34,3200);put(world_ram,a+54,8000);lng(world_ram,a+10,0x1afc6);world_ram[a+52]=8;assert(zt_mp_pool_refresh(world_ram,&life));world_ram[0x7cd6+12*32+15]=1;if(k==4){world_ram[0x7bc6+2]=24;world_ram[0x7cd6+12*32+12]=2;}
 ZtMpCombatMember m[36]={0};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[1]=(ZtMpCombatMember){target_ram,NULL,1};ZtMpActorClock clock={0};unsigned ticks=0,minhp=8000;
 for(unsigned n=1;n<=160;n++){ZtMpCommand cmds[36]={0};cmds[0].pad=n<=12?16:0;ZtMpCombatResult out={0};int rc=zt_mp_gameplay_armed_tick(world_ram,&life,&clock,n,3,m,cmds,rom,sizeof rom,zt_mp_combat_native_hit,NULL,zt_mp_weapon_step,1,&out);if(rc!=1){printf("target kind=%u tick=%u rc=%d\n",k,n,rc);break;}ticks++;if(life.snapshot.occupied&(UINT64_C(1)<<slot)){unsigned hp=w(life.snapshot.record[slot],54);if(hp<minhp)minhp=hp;}}
 printf("target kind=%u ticks=%u npc_min_hp=%u player_hp=%u other_floor=%u\n",k,ticks,minhp,w(private_ram,0xde4),w(target_ram,0xde4));fflush(stdout);assert(ticks==160&&w(target_ram,0xde4)==100);if(k==2||k==11||k==13)assert(minhp<8000);if(k==4){printf("extinguished tile=%u\n",world_ram[0x7cd6+12*32+12]);assert(!world_ram[0x7cd6+12*32+12]);}
}
/* The native rocket explosion frame is replayed for each local proxy.
 * Identical world write spans are required before either injury commits. */
init_world(world_ram,16);armed(private_ram,16,0,8,3200,3200);armed(target_ram,16,0,8,3250,3200);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(world_ram,&life,&slot,&gen)==1);unsigned a=0x11e8+76*slot;put(world_ram,a+32,3200);put(world_ram,a+34,3200);lng(world_ram,a+18,0x14196);world_ram[a+30]=1;assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember m[36]={0};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[1]=(ZtMpCombatMember){target_ram,NULL,1};ZtMpActorClock clock={0};ZtMpCommand cmds[36]={0};ZtMpCombatResult out={0};assert(zt_mp_gameplay_armed_tick(world_ram,&life,&clock,1,3,m,cmds,rom,sizeof rom,zt_mp_combat_native_hit,NULL,zt_mp_weapon_step,1,&out)==1);printf("area explosion hp=%u,%u injured=%llu events=%u\n",w(private_ram,0xde4),w(target_ram,0xde4),(unsigned long long)out.injured,out.behavior.attack_count);assert(out.injured==3);
return 0;}
