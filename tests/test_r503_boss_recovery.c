/* Exact native scheduler comparison for first Sub-Basement defeat/recovery.
 * Valid synthetic actor records, retail ROM, on/off-floor local projection. */
#define main old_journal_test
#include "test_r447_transition_journal.c"
#undef main
#include "retail_rom_check.h"
int main(int argc,char **argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 unsigned cases=0,ticks=0;
 for(unsigned fl=0;fl<16;fl++)for(unsigned off=0;off<2;off++)for(unsigned own=0;own<2;own++){
  unsigned pf=(fl+off)%16;memset(ram,0,sizeof ram);ram[0x28fc]=16;put(ram,0x1028,pf);lng(ram,0x1024,0xff7cd6+1024*pf);put(ram,0xdec,3200);put(ram,0xdee,3200);put(ram,0xe06,12);put(ram,0xe08,12);lng(ram,0xe12,0xff7cd6+1024*pf+396);put(ram,0x272c,225);
  ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned a=fixture(&life,fl,0x1a324);ram[a+65]=0;ram[a+53]=0;if(own)lng(ram,a+6,0xff119c);assert(zt_mp_pool_refresh(ram,&life));memcpy(ref,ram,sizeof ref);
  ZtMpActorPeer peers[ZT_MP_ACTORS]={0};peers[0]=(ZtMpActorPeer){1,1,16,pf,3200,3200};ZtMpActorAttackPeer profiles[ZT_MP_ACTORS]={0};ZtMpActorClock clock={0};int accept=1;
  for(unsigned t=1;t<=26;t++){
   ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=rd;c.io_write=wr;c.raster_hook=hook;observed=0;module_dispatch(&c,0x131e8,0);assert(!c.fault&&c.a[7]==0xffef04&&!observed&&!word(ref,0x2724));
   ZtMpActorBehaviorEffects effects={0};int rc=zt_mp_actor_behavior_pass_live(ram,&life,&clock,t,rom,sizeof rom,peers,NULL,profiles,route,&accept,&effects);
   if(rc!=1||memcmp(ram+a,ref+a,76)){fprintf(stderr,"floor=%u peerfloor=%u owner=%u tick=%u rc=%d phase=%u/%u timer=%u/%u HP=%u/%u\n",fl,pf,own,t,rc,ram[a+52],ref[a+52],ram[a+53],ref[a+53],word(ram,a+54),word(ref,a+54));for(unsigned i=0;i<76;i++)if(ram[a+i]!=ref[a+i])fprintf(stderr,"%u %02x/%02x\n",i,ram[a+i],ref[a+i]);}
   assert(rc==1&&!memcmp(ram+a,ref+a,76)&&!effects.transition_timer_writes&&!word(ram,0x2724));assert(!effects.attack_count);ticks++;
   if(t<26){assert(ram[a+52]==6&&ram[a+53]==26-t&&word(ram,a+54)==0xffff&&!ram[a+65]);}else{assert(word(ram,a+54)==1000&&ram[a+65]==1);}
  }cases++;
 }
 printf("PASS %u first-defeat/recovery sequences, %u exact native actor-record comparisons, no injury/transition events\n",cases,ticks);return 0;
}
