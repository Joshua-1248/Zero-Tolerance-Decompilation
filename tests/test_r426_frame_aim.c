/* Exercise the actual armed transaction with a moving grenade user.
 * Original $11DC2..$11DE2 stores ASR.W #2 of the live direction words
 * in the new actor's +42/+44 and adds them to player X/Y for +32/+34.
 * Verify those words before any next-tick actor processing. */
#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../src/multiplayer/zt_mp_weapon.h"
static unsigned stage_seen,spawn_count,displaced_count,changed_projectiles;
static uint8_t live[65536];
static unsigned asr2(unsigned x){int n=(int16_t)x;return (uint16_t)(n>=0?n/4:-((-n+3)/4));}
static int discovery(ZtMpCombatWorld*wld,uint64_t mask,const ZtMpCombatMember m[36],const uint8_t*r,size_t n){
    (void)r;(void)n;assert(mask==1&&wld->clock.initialized&&wld->clock.last_tick>0);stage_seen=1;
    memcpy(live,m[0].ram,65536);return 1;
}
static int weapon(uint8_t*world,ZtMpActorLife*life,ZtMpCombatMember*m,unsigned i,uint64_t mask,const ZtMpCombatMember roster[36],unsigned dm,uint8_t pad,uint8_t prev,const uint8_t*r,size_t n,ZtMpWeaponEvent*e){
    assert(stage_seen&&i==0);stage_seen=0;
    assert(!memcmp(live+0xe00,m->ram+0xe00,6)&&!memcmp(live+0xe1a,m->ram+0xe1a,2));
    unsigned angle=w(live,0xe04);assert(w(live,0xe00)==w(r,0x8124+4*angle)&&w(live,0xe02)==w(r,0x8126+4*angle));
    if(w(live,0xe28))displaced_count++;
    uint64_t before=life->snapshot.occupied;
    int rc=zt_mp_weapon_step(world,life,m,i,mask,roster,dm,pad,prev,r,n,e);if(rc!=1)return rc;
    uint64_t added=life->snapshot.occupied&~before;
    if(added){
        assert(!(added&(added-1)));unsigned slot=0;while(!(added&(UINT64_C(1)<<slot)))slot++;
        const uint8_t*a=life->snapshot.record[slot];unsigned dx=asr2(w(live,0xe00)),dy=asr2(w(live,0xe02));
        assert(w(a,42)==dx&&w(a,44)==dy&&w(a,32)==(uint16_t)(w(live,0xdec)+dx)&&w(a,34)==(uint16_t)(w(live,0xdee)+dy));
        if(w(live,0xe28)&&(dx!=asr2(w(live,0xe2e))||dy!=asr2(w(live,0xe30))))changed_projectiles++;
        spawn_count++;
    }
    return rc;
}
int main(int argc,char**argv){
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    for(unsigned phase=0;phase<512;phase+=32){
        init_world(world_ram,16);init_member(private_ram,16,0,3,3200,3200);put(private_ram,0xe82,45);put(private_ram,0xe84,45);put(private_ram,0x1036,7);put(private_ram,0x1038,0x1000);private_ram[0x104f]=1;private_ram[0x1050]=7;private_ram[0x1051]=255;put(private_ram,0xe26,phase);
        ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpActorClock clock={0};ZtMpCombatMember m[36]={0};m[0]=(ZtMpCombatMember){private_ram,NULL,1};unsigned old=spawn_count;
        for(unsigned tick=1;tick<=20&&spawn_count==old;tick++){
            ZtMpCommand cmd[36]={0};cmd[0].pad=tick<=8?1:17;ZtMpCombatResult out={0};
            assert(zt_mp_gameplay_armed_tick_staged(world_ram,&life,&clock,tick,1,m,cmd,rom,sizeof rom,zt_mp_combat_native_hit,NULL,weapon,0,&out,discovery)==1);
            assert(!stage_seen&&w(private_ram,0xe04)==128&&w(private_ram,0xe00)==w(rom,0x8124+512)&&w(private_ram,0xe02)==w(rom,0x8126+512));
        }
        assert(spawn_count==old+1);
    }
    printf("observed before assert: %u %u %u\n",spawn_count,changed_projectiles,displaced_count);fflush(stdout);assert(displaced_count&&changed_projectiles);printf("PASS %u real grenade allocations, %u with changed projectile direction; %u displaced weapon calls; discovery before weapon and native pose restore\n",spawn_count,changed_projectiles,displaced_count);return 0;
}
