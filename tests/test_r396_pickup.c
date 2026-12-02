#define main r374_main_unused
#include "test_r374_pickups.c"
#undef main
#include "../new/multiplayer/zt_mp_actor_pool.h"
extern void f_0131E8(ZTCpu *);
static uint8_t ref[65536],before[65536];
static unsigned at(unsigned i){return 0x11e8u+i*76u;}
static void init_actor(unsigned a,unsigned floor,unsigned x,unsigned y,unsigned state,unsigned timer){
    w(a+32,x);w(a+34,y);w(a+56,x+24);w(a+58,y);ram[a+50]=floor;ram[a+52]=state;ram[a+53]=timer;w(a+54,200);l(a+18,0x1a92a);l(a+6,0xff119c);l(a+22,0x13298);
}
#include "../new/multiplayer/zt_mp_combat.h"
extern void f_00D800(ZTCpu *);
extern void f_00D7DC(ZTCpu *);
static uint8_t players[3][65536],initial[3][65536];

static int injury(void *u,uint8_t *r,const uint8_t *cart,size_t len,unsigned fire,uint16_t mag,uint16_t dx,uint16_t dy){
    (void)u;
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
static unsigned pickup_sounds, pickup_amount;
static void pickup_hook(ZTCpu*c){if(c->last_pc==0x1af60&&(uint16_t)c->d[0]==105)pickup_sounds++;if(c->last_pc==0x11084)pickup_amount=get(c->ram,0x1034);}
static void compare_pickup(unsigned k,int rollback){
    unsigned level=k%48,floor=k%16,p=k%36,other=(p+1)%36,mode=(k/16)%4,shift=(k/64)%5;
    player(0,level,floor,k%5,100,0);player(1,level,floor,(k+1)%5,100,0);
    init(10,mode,0,shift);w(0xde4,100);w(0xde6,100);w(0x1030,k%5);ram[0x28fc]=level;ram[0x1029]=floor;w(0xdec,3200);w(0xdee,3200);w(0x90e,k%17);memcpy(players[0],ram,65536);memcpy(initial,players,sizeof initial);
    ZtMpActorLife life={0};world(level,floor,&life,rollback?2:1);unsigned a=at(life.snapshot.order[0]);init_actor(a,floor,3200+(k%48),3200,11,0);l(a+18,0x1aeb4);l(a+22,0x14454);l(6,0x1234abcd+k*7133u);
    if(rollback){unsigned b=at(life.snapshot.order[1]);init_actor(b,floor,3400,3200,0,0);l(b+18,0xdead);}
    assert(zt_mp_pool_refresh(ram,&life));memcpy(before,ram,65536);ZtMpActorLife old=life;
    memcpy(ref,ram,65536);memcpy(ref+0x1030,players[0]+0x1030,0x38);memcpy(ref+0x8ce,players[0]+0x8ce,0x42);pickup_sounds=pickup_amount=0;
    if(!rollback){ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.raster_hook=pickup_hook;f_0131E8(&c);assert(!c.fault&&c.a[7]==0xfff004);assert(pickup_amount==512||pickup_amount==768);}
    ZtMpCombatMember m[36]={0};m[p]=(ZtMpCombatMember){players[0],NULL,1};m[other]=(ZtMpCombatMember){players[1],NULL,1};ZtMpActorClock clock={0};ZtMpCombatResult result={0},empty={0};
    int rc=zt_mp_combat_tick(ram,&life,&clock,1,(UINT64_C(1)<<p)|(UINT64_C(1)<<other),m,rom,sizeof rom,injury,NULL,&result);
    if(rollback){assert(rc==0&&!memcmp(before,ram,65536)&&!memcmp(&life,&old,sizeof old)&&!memcmp(initial,players,sizeof initial)&&!clock.initialized&&!memcmp(&result,&empty,sizeof result));return;}
    assert(rc==1&&result.behavior.attack_count==1&&result.behavior.attack[0].kind==ZT_MP_ATTACK_PICKUP&&result.behavior.attack[0].peer==p&&result.behavior.attack[0].magnitude==pickup_amount);
    assert(ram[a+52]==ref[a+52]&&ram[a+52]==(mode<2?12:11));assert(!memcmp(ram+6,ref+6,4)&&!memcmp(ram+a,ref+a,76));
    assert(!memcmp(players[0]+0x1034,ref+0x1034,0x1c)&&!memcmp(players[0]+0x1051,ref+0x1051,6)&&!memcmp(players[0]+0x8ce,ref+0x8ce,0x42));assert(!memcmp(players[1],initial[1],65536));
    if(pickup_sounds!=(mode<2)||result.behavior.attack[0].sound!=(mode<2?105:0)||result.listeners[0]!=(mode<2?(UINT64_C(1)<<p):0)){fprintf(stderr,"k=%u mode=%u sounds=%u actual=%u listeners=%llx\n",k,mode,pickup_sounds,result.behavior.attack[0].sound,(unsigned long long)result.listeners[0]);}assert(pickup_sounds==(mode<2)&&result.behavior.attack[0].sound==(mode<2?105:0)&&result.listeners[0]==(mode<2?(UINT64_C(1)<<p):0));
    if(mode<2){uint8_t snapshot[65536];memcpy(snapshot,players[0],65536);assert(zt_mp_combat_tick(ram,&life,&clock,2,(UINT64_C(1)<<p)|(UINT64_C(1)<<other),m,rom,sizeof rom,injury,NULL,&result)==1&&!result.behavior.attack_count&&!memcmp(snapshot,players[0],65536));}
}
static void contention(unsigned k,int banked,int refuse){
    unsigned level=k%48,floor=k%16,p=k%35,q=p+1;
    for(unsigned j=0;j<2;j++){init(10,j==0&&refuse?2:0,0,k%5);w(0xde4,100);w(0xde6,100);w(0x1030,k%5);ram[0x28fc]=level;ram[0x1029]=floor;w(0xdec,3200);w(0xdee,3200);memcpy(players[j],ram,65536);}
    struct zt_native_bank bank={0};if(banked){assert(!zt_native_import(&bank,players[0],65536,rom,sizeof rom));assert(!zt_native_publish(&bank,players[0],65536,rom,sizeof rom));}
    memcpy(initial,players,sizeof initial);ZtMpActorLife life={0};world(level,floor,&life,1);unsigned a=at(life.snapshot.order[0]);init_actor(a,floor,3200,3200,11,0);l(a+18,0x1aeb4);l(a+22,0x14454);assert(zt_mp_pool_refresh(ram,&life));
    ZtMpCombatMember m[36]={0};m[p]=(ZtMpCombatMember){players[0],banked?&bank:NULL,1};m[q]=(ZtMpCombatMember){players[1],NULL,1};ZtMpActorClock clock={0};ZtMpCombatResult r={0};uint64_t mask=(UINT64_C(1)<<p)|(UINT64_C(1)<<q);
    assert(zt_mp_combat_tick(ram,&life,&clock,1,mask,m,rom,sizeof rom,injury,NULL,&r)==1);assert(r.behavior.attack_count==1&&r.behavior.attack[0].peer==p&&!memcmp(players[1],initial[1],65536));assert(ram[a+52]==(refuse?11:12));assert(r.listeners[0]==(refuse?0:UINT64_C(1)<<p));
    if(banked){unsigned found=0;for(unsigned i=0;i<15;i++)if(bank.bank.items[i].kind==10){assert(bank.bank.items[i].amount==(refuse?get(rom,0x11240+20):r.behavior.attack[0].magnitude));found++;}assert(found==1&&!zt_native_sync(&bank,players[0],65536));}
    if(refuse){players[0][0xdec]=0x17;players[0][0xded]=0x70;assert(zt_mp_combat_tick(ram,&life,&clock,2,mask,m,rom,sizeof rom,injury,NULL,&r)==1&&r.behavior.attack_count==1&&r.behavior.attack[0].peer==q&&ram[a+52]==12&&r.listeners[0]==(UINT64_C(1)<<q));}
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));for(unsigned i=0;i<1152;i++)compare_pickup(i,0);puts("PASS 1152 native corpse receipt comparisons (empty, partial, capped, full), all 36 participant IDs, 48 map identities, 16 floors");for(unsigned i=0;i<128;i++)compare_pickup(i,1);puts("PASS 128 late-callback atomic receipt rollbacks");for(unsigned i=0;i<72;i++)for(int b=0;b<2;b++)for(int r=0;r<2;r++)contention(i,b,r);puts("PASS 288 shared corpse contention and expanded-bank receipt fixtures");return 0;}
