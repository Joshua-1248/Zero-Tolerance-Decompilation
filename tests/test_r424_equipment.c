#include "../src/multiplayer/zt_mp_mode.c"
#include "native_m68k_rt_r158.h"
#include <assert.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint32_t read_io(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void write_io(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
static void seed(uint8_t*r,unsigned mask,unsigned amount){
    const unsigned kinds[]={9,6,1};memset(r+0x1036,0,20);memset(r+0x1052,0,5);for(unsigned i=0;i<5;i++){r[0x104a+i]=(uint8_t)i;put(r,0x105eu+2*i,65535);}r[0x104f]=0;
    for(unsigned i=0;i<3;i++)if(mask&(1u<<i)){put(r,0x1036+4*i,kinds[i]);put(r,0x1038+4*i,amount);put(r,0x105eu+2*i,i);r[0x104f]++;}
    r[0x1050]=0;r[0x1051]=255;put(r,0x1058,0);put(r,0x105a,0);put(r,2,0);
}
static unsigned amount(const struct zt_native_bank*b,unsigned k){for(unsigned j=0;j<15;j++)if(b->bank.items[j].kind==k)return b->bank.items[j].amount;return 0;}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.humans=2;setup.bots=0;setup.level=0;setup.character[0]=setup.character[1]=0;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&setup,0,0,100,1);assert(m);ZtMpCombatMember *a=m->session.actors[0],*b=m->session.actors[1];uint8_t *r=malloc(65536),*ref=malloc(65536);assert(r&&ref);unsigned total=0;
 for(unsigned mask=1;mask<=7;mask++)for(unsigned q=1;q<=3;q++)for(unsigned phase=0;phase<128;phase++){
   memcpy(r,a->ram,65536);seed(r,mask,q*256);memcpy(ref,r,65536);put(ref,0xeb6,phase);
   ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=2097152;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=read_io;c.io_write=write_io;
   module_dispatch(&c,0x13182,0);assert(!c.fault&&c.a[7]==0xffef04);
   ZtMpCombatMember member={r,NULL,1};assert(zt_mp_equipment_tick(&member,rom,2097152,phase,0));assert(!memcmp(r+0x1036,ref+0x1036,0x1072-0x1036));assert(!memcmp(r+0xeaa,ref+0xeaa,0xeb6-0xeaa));total++;
 }
 printf("PASS %u original equipment phase, expiry and combination comparisons\n",total);fflush(stdout);
 for(unsigned i=0;i<3;i++)for(unsigned infinite=0;infinite<2;infinite++)for(unsigned q=1;q<=2;q++){
   const unsigned kinds[]={9,6,1},phases[]={0,112,80};memcpy(r,a->ram,65536);seed(r,1u<<i,q*256);struct zt_native_bank bank;assert(!zt_native_import(&bank,r,65536,rom,2097152));assert(!zt_scroll_init(&bank.bank.cursor,7,9));assert(!zt_native_publish(&bank,r,65536,rom,2097152));assert(word(r,0x105eu+2*i)==5);ZtMpCombatMember member={r,&bank,1};
   assert(zt_mp_equipment_tick(&member,rom,2097152,phases[i],infinite?ZT_MP_CHEAT_ITEMS:0));assert(amount(&bank,kinds[i])==(infinite?q*256:(q-1)*256));assert(word(r,0x105eu+2*i)==((infinite||q==2)?5:65535));
 }
 puts("PASS 12 hidden equipment debit, expiry and infinite-item tests");fflush(stdout);
 seed(a->ram,4,512);seed(b->ram,4,512);ZtMpCombatWorld*w=m->session.worlds[0].context;put(w->ram,0xeb6,79);assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_ITEMS));assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));assert(zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));ZtMpCommand cmd[36]={0};assert(zt_mp_mode_tick(m,cmd)==1);assert(word(a->ram,0x1040)==512&&word(b->ram,0x1040)==256);puts("PASS committed multiplayer tick, per-player cheat isolation");
 free(r);free(ref);zt_mp_mode_stop(m);free(rom);return 0;}
