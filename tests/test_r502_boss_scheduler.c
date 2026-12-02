/* Native scheduler reference for terminal boss states, on any actor floor.
 * Synthetic valid actor records, real retail ROM, no map or campaign claim. */
#define main old_journal_test
#include "test_r447_transition_journal.c"
#undef main
#include "retail_rom_check.h"
int main(int argc,char **argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 unsigned cases=0;const unsigned callbacks[]={0x18bc4,0x19060,0x1a324};
 for(unsigned k=0;k<3;k++)for(unsigned fl=0;fl<16;fl++)for(unsigned off=0;off<2;off++){
  unsigned pf=(fl+off)%16;memset(ram,0,sizeof ram);ram[0x28fc]=16;put(ram,0x1028,pf);lng(ram,0x1024,0xff7cd6+1024*pf);put(ram,0xdec,3200);put(ram,0xdee,3200);put(ram,0xe06,12);put(ram,0xe08,12);lng(ram,0xe12,0xff7cd6+1024*pf+396);put(ram,0x272c,225);
  ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));unsigned a=fixture(&life,fl,callbacks[k]);unsigned slot=(a-0x11e8)/76;memcpy(ref,ram,sizeof ref);ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=rd;c.io_write=wr;c.raster_hook=hook;observed=0;module_dispatch(&c,0x131e8,0);assert(!c.fault&&c.a[7]==0xffef04&&observed==1&&word(ref,0x2724)==15);
  ZtMpActorPeer peers[ZT_MP_ACTORS]={0};peers[0]=(ZtMpActorPeer){1,1,16,pf,3200,3200};ZtMpActorAttackPeer profiles[ZT_MP_ACTORS]={0};ZtMpActorClock clock={0};ZtMpActorBehaviorEffects effects={0};int accept=1;
  int rc=zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,peers,NULL,profiles,route,&accept,&effects);if(rc!=1||memcmp(ram+a,ref+a,76)||effects.transition_timer_writes!=1){fprintf(stderr,"k=%u floor=%u peerfloor=%u rc=%d timer=%u\n",k,fl,pf,rc,effects.transition_timer_writes);for(unsigned i=0;i<76;i++)if(ram[a+i]!=ref[a+i])fprintf(stderr,"%u %02x/%02x\n",i,ram[a+i],ref[a+i]);}assert(rc==1&&!memcmp(ram+a,ref+a,76)&&effects.transition_timer_writes==1&&effects.transition_timer==15&&word(ram,0x2724)==0);assert(life.snapshot.occupied&(UINT64_C(1)<<slot));cases++;
 }
 printf("PASS %u retail native scheduler terminal boss record/countdown comparisons across 16 floors (on/off-floor)\n",cases);return 0;
}
