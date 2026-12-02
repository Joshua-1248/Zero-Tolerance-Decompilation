#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../src/native_m68k_rt_r158.h"
#include "../src/multiplayer/zt_mp_weapon.h"
extern void f_011AB4(ZTCpu *);
static uint8_t ref[65536],other_ram[65536];
static uint32_t rd0(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void wr0(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
static void native(uint8_t*r,unsigned cell,unsigned prop){ZTCpu c={0};c.ram=r;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[0]=0xff0000+cell;c.d[3]=prop;c.step_limit=500000;c.irq_at=INT64_MAX;c.io_read=rd0;c.io_write=wr0;f_011AB4(&c);assert(!c.fault&&c.a[7]==0xfff004);}
/* Observe the real staged transaction at its geometry/automap boundary.
 * The marker and inventory must still be untouched when discovery runs. */
static unsigned stage_cell,stage_calls,stage_reject;
static int observe_before_contact(ZtMpCombatWorld *world,uint64_t mask,const ZtMpCombatMember roster[36],const uint8_t *data,size_t len){
    (void)data;(void)len;assert(mask==3&&world->ram[stage_cell]==201);
    assert(roster[0].ram[0x104f]==1&&roster[1].ram[0x104f]==0);
    assert(!world->result.pickup_sound[0]);stage_calls++;return !stage_reject;
}
static unsigned sound_positions[2],sound_index;
static int observe_audio(void *u,const ZtMpCombatSound *events,size_t count){
    (void)u;for(size_t i=0;i<count;i++){
        if(events[i].sound==138)sound_positions[0]=++sound_index;
        else if(events[i].sound==106)sound_positions[1]=++sound_index;
    }
    return 1;
}
/* At full health, a health tile would be refused before the actor scheduler.
 * A native explosion first makes the same pickup eligible in the real order. */
static void injury_before_pickup(void){
    unsigned cell=0x7cd6+12*32+12;
    init_world(world_ram,16);init_member(private_ram,16,0,0,3200,3200);
    private_ram[0x1051]=255;world_ram[cell]=201;world_ram[0x7bc6+201]=0x25;
    ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));
    unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(world_ram,&life,&slot,&gen)==1);
    unsigned a=0x11e8+76*slot;put(world_ram,a+32,3200);put(world_ram,a+34,3200);world_ram[a+50]=0;world_ram[a+52]=1;lng(world_ram,a+18,0x13e42);assert(zt_mp_pool_refresh(world_ram,&life));
    ZtMpCombatMember roster[36]={{0}};roster[0]=(ZtMpCombatMember){private_ram,NULL,1};ZtMpActorClock clock={0};ZtMpCombatResult result={0};ZtMpCommand commands[36]={0};
    assert(zt_mp_gameplay_armed_tick(world_ram,&life,&clock,1,1,roster,commands,rom,sizeof rom,zt_mp_combat_native_hit,NULL,zt_mp_weapon_step,0,&result)==1);
    assert(result.injured==1&&result.pickup_sound[0]==106&&result.pickup_address[0]==0xff0000u+cell&&!world_ram[cell]);
    ZtMpCombatWorld view={.ram=world_ram,.life=life,.clock=clock,.result=result};ZtMpCombatAudioCursor cursor={0};
    sound_index=0;memset(sound_positions,0,sizeof sound_positions);assert(zt_mp_combat_audio(&view,0,&cursor,observe_audio,NULL)==1);
    assert(sound_positions[0]==1&&sound_positions[1]==2);
    puts("PASS original actor injury makes full-health pickup eligible in the same tick; actor sound precedes pickup sound");
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));unsigned cases=0;
 for(unsigned k=1;k<=15;k++)for(unsigned character=0;character<5;character++)for(unsigned floor=0;floor<16;floor++){
  unsigned prop=k<=12?k+0x18:k==13?0x82:k==14?0x36:0x25;init_world(world_ram,16);init_member(private_ram,16,floor,character,3200,3200);unsigned cell=0x7cd6+floor*1024+12*32+12;world_ram[cell]=201;world_ram[0x7bc6+201]=prop;put(private_ram,0xde4,85);put(private_ram,0x1034,0);memcpy(ref,private_ram,65536);ref[cell]=201;ref[0x7bc6+201]=prop;
  native(ref,cell,prop);ZtMpCombatMember m={private_ram,NULL,1};unsigned address,sound;int rc=zt_mp_ground_contact(world_ram,&m,0,rom,sizeof rom,&address,&sound);
  if(rc!=1||world_ram[cell]!=ref[cell]||memcmp(private_ram+0x1036,ref+0x1036,26)||memcmp(private_ram+0x1051,ref+0x1051,6)||memcmp(private_ram+0x105e,ref+0x105e,10)||w(private_ram,0xde4)!=w(ref,0xde4)||memcmp(private_ram+0x8ce,ref+0x8ce,66))fprintf(stderr,"k=%u c=%u f=%u rc=%d map=%u/%u health=%u/%u q=%u/%u\n",k,character,floor,rc,world_ram[cell],ref[cell],w(private_ram,0xde4),w(ref,0xde4),w(private_ram,0x90e),w(ref,0x90e));
  assert(rc==1&&world_ram[cell]==ref[cell]&&!memcmp(private_ram+0x1036,ref+0x1036,26)&&!memcmp(private_ram+0x1051,ref+0x1051,6)&&!memcmp(private_ram+0x105e,ref+0x105e,10)&&w(private_ram,0xde4)==w(ref,0xde4)&&!memcmp(private_ram+0x8ce,ref+0x8ce,66));assert(address==0xff0000+cell&&sound==(k==15?106:105));
  init_member(other_ram,16,floor,character,3200,3200);ZtMpCombatMember other={other_ram,NULL,1};assert(zt_mp_ground_contact(world_ram,&other,1,rom,sizeof rom,&address,&sound)==0);cases++;
 }
 /* All kinds can occupy a single bank, including hidden passive references. */
 init_world(world_ram,16);init_member(private_ram,16,0,0,3200,3200);put(private_ram,0x1036,8);put(private_ram,0x1038,0x1000);private_ram[0x104f]=1;private_ram[0x1050]=8;private_ram[0x1051]=255;struct zt_native_bank bank;assert(!zt_native_import(&bank,private_ram,65536,rom,sizeof rom));bank.bank.cursor.first=(bank.bank.cursor.selected+13)%15;assert(!zt_native_publish(&bank,private_ram,65536,rom,sizeof rom));private_ram[0x1051]=255;ZtMpCombatMember m={private_ram,&bank,1};unsigned cell=0x7cd6+12*32+12,address,sound;
 for(unsigned k=1;k<=14;k++)if(k!=8){unsigned prop=k<=12?k+0x18:k==13?0x82:0x36;world_ram[cell]=201;world_ram[0x7bc6+201]=prop;put(private_ram,0x2728,1);int rc=zt_mp_ground_contact(world_ram,&m,0,rom,sizeof rom,&address,&sound);if(rc!=1)fprintf(stderr,"expanded pickup k=%u rc=%d\n",k,rc);assert(rc==1);unsigned found=0;for(unsigned j=0;j<15;j++)if(bank.bank.items[j].kind==k){found++;assert(bank.bank.items[j].amount==w(rom,0x11222+2*k));}assert(found==1&&!zt_native_sync(&bank,private_ram,65536));}
 unsigned all=0;for(unsigned j=0;j<15;j++)if(bank.bank.items[j].kind)all|=1u<<bank.bank.items[j].kind;assert(all==0x7ffe);puts("PASS all 14 kinds collected into live bank, hidden passive routing retained");
 /* Native refusal retains marker and grants nothing to first participant. */
 init_world(world_ram,16);init_member(private_ram,16,0,0,3200,3200);put(private_ram,0x1036,8);put(private_ram,0x1038,w(rom,0x11240+16));private_ram[0x104f]=1;world_ram[cell]=201;world_ram[0x7bc6+201]=0x20;m=(ZtMpCombatMember){private_ram,NULL,1};assert(!zt_mp_ground_contact(world_ram,&m,0,rom,sizeof rom,&address,&sound)&&world_ram[cell]==201);
 init_member(other_ram,16,0,0,3200,3200);ZtMpCombatMember other={other_ram,NULL,1};assert(zt_mp_ground_contact(world_ram,&other,1,rom,sizeof rom,&address,&sound)==1&&!world_ram[cell]);
 world_ram[cell]=201;world_ram[0x7bc6+201]=0x25;put(private_ram,0x2728,1);assert(!zt_mp_ground_contact(world_ram,&m,0,rom,sizeof rom,&address,&sound)&&world_ram[cell]==201);puts("PASS capped ammo and full health refusal; second participant may collect");
 /* Real armed coordinator stage: pickup and weapon/actor ticks commit together. */
 init_world(world_ram,16);init_member(private_ram,16,0,0,3200,3200);init_member(other_ram,16,0,1,3200,3200);put(private_ram,0x1036,8);put(private_ram,0x1038,0x1000);private_ram[0x104f]=1;private_ram[0x1050]=8;private_ram[0x1051]=255;other_ram[0x1051]=255;
 world_ram[cell]=201;world_ram[0x7bc6+201]=0x22;ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpActorClock clock={0};ZtMpCombatResult result={0};ZtMpCombatMember roster[36]={{0}};roster[0]=(ZtMpCombatMember){private_ram,NULL,1};roster[1]=(ZtMpCombatMember){other_ram,NULL,1};ZtMpCommand commands[36]={0};
 stage_cell=cell;stage_reject=1;
 memcpy(old_world,world_ram,65536);memcpy(old_member,private_ram,65536);memcpy(ref,other_ram,65536);
 assert(zt_mp_gameplay_armed_tick_staged(world_ram,&life,&clock,1,3,roster,commands,rom,sizeof rom,zt_mp_combat_native_hit,NULL,zt_mp_weapon_step,1,&result,observe_before_contact)==0);
 assert(stage_calls==1&&!memcmp(world_ram,old_world,65536)&&!memcmp(private_ram,old_member,65536)&&!memcmp(other_ram,ref,65536));
 stage_reject=0;
 assert(zt_mp_gameplay_armed_tick_staged(world_ram,&life,&clock,1,3,roster,commands,rom,sizeof rom,zt_mp_combat_native_hit,NULL,zt_mp_weapon_step,1,&result,observe_before_contact)==1);assert(stage_calls==2&&!world_ram[cell]&&result.tile_changed==1&&result.pickup_sound[0]==105&&result.pickup_address[0]==0xff0000u+cell&&private_ram[0x104f]==2&&other_ram[0x104f]==0);
 puts("PASS pickup remains pending through geometry stage, commits afterward; rejected geometry rolls back before pickup");
 world_ram[cell]=201;put(private_ram,0x2728,1);put(other_ram,0x2728,1);unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(world_ram,&life,&slot,&gen)==1);unsigned p=0x11e8+76*slot;put(world_ram,p+32,3200);put(world_ram,p+34,3200);lng(world_ram,p+18,0xdead);assert(zt_mp_pool_refresh(world_ram,&life));memcpy(old_world,world_ram,65536);memcpy(old_member,private_ram,65536);memcpy(ref,other_ram,65536);ZtMpActorLife oldlife=life;ZtMpActorClock oldclock=clock;ZtMpCombatResult oldresult=result;
 assert(zt_mp_gameplay_armed_tick(world_ram,&life,&clock,2,3,roster,commands,rom,sizeof rom,zt_mp_combat_native_hit,NULL,zt_mp_weapon_step,1,&result)==0);assert(!memcmp(world_ram,old_world,65536)&&!memcmp(private_ram,old_member,65536)&&!memcmp(other_ram,ref,65536)&&!memcmp(&life,&oldlife,sizeof life)&&!memcmp(&clock,&oldclock,sizeof clock)&&!memcmp(&result,&oldresult,sizeof result));puts("PASS armed transaction pickup, listener isolation and late-callback rollback");
 injury_before_pickup();
 printf("PASS %u original $11AB4 comparisons (14 items + health, 5 characters, 16 floors), no duplicate collection\n",cases);return 0;}
