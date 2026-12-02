/* R463: execute the original full patrol callback at both detection edges. */
#include "../new/multiplayer/zt_mp_actor_pool.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],ref[65536],rom[2097152];
static unsigned alerts,sounds,muted,saved_floor;
static void w(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void l(uint8_t*r,unsigned a,unsigned v){w(r,a,v>>16);w(r,a+2,v);}
static void hook(ZTCpu*c){
 if(c->last_pc==0x1ab6c)alerts++;
 if(c->last_pc==0xd740){assert((c->d[0]&65535u)==113&&!muted);sounds++;saved_floor=c->ram[0x1029];c->ram[0x1029]=(saved_floor+1)%16;muted=1;}
 if(c->last_pc==0xd75c&&muted){c->ram[0x1029]=saved_floor;muted=0;}
}
static int accept(void*u,const ZtMpActorAttackEvent*e){(void)u;assert(e->kind==ZT_MP_ATTACK_ALERT&&e->sound==113);return 1;}
int main(void){unsigned cases=0,total_alerts=0;
 static const int dx[]={0,-16,0,16},dy[]={-16,0,16,0};
 for(unsigned f=0;f<16;f++)for(unsigned swap=0;swap<2;swap++)for(unsigned axis=0;axis<4;axis++)for(unsigned seed=0;seed<4;seed++)for(unsigned kind=0;kind<2;kind++)for(int delta=-1;delta<=1;delta++){
  memset(ram,0,sizeof ram);ram[0x28fc]=16;l(ram,6,0x12345678u+seed*777777u);
  ZtMpActorLife life={0};unsigned slot;uint64_t gen;assert(zt_mp_pool_refresh(ram,&life)&&zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);
  unsigned a=0x11e8+76*slot;w(ram,a+32,3200);w(ram,a+34,3200);w(ram,a+38,3200);w(ram,a+40,3200);w(ram,a+54,100);ram[a+50]=f;ram[a+52]=axis*2;l(ram,a+18,0x1a92a);l(ram,a+22,0x13298);l(ram,a+6,0xff119c);w(ram,0xeb6,(uint16_t)(1-ram[a+62]));
  unsigned peer=swap?35:0;int edge=kind?384:300;int displacement=kind?(528+edge+delta):-(edge+delta);
  unsigned x=3200+dx[axis]/16*displacement,y=3200+dy[axis]/16*displacement;
  ZtMpActorPeer p[36]={{0}};ZtMpActorPeerVelocity v[36]={{0}};ZtMpActorAttackPeer prof[36]={{0}};p[peer]=(ZtMpActorPeer){1,1,16,f,x,y};v[peer]=(ZtMpActorPeerVelocity){16,32};
  assert(zt_mp_pool_refresh(ram,&life));life.owner_peer[slot]=(uint8_t)(peer+1);life.owner_generation[slot]=gen;
  memcpy(ref,ram,sizeof ram);w(ref,0x1028,f);l(ref,0x1024,0xff7cd6+1024*f);w(ref,0xdec,x);w(ref,0xdee,y);w(ref,0xe06,x>>8);w(ref,0xe08,y>>8);l(ref,0xe12,0xff7cd6+1024*f+(y>>8)*32+(x>>8));w(ref,0x119c+32,x);w(ref,0x119c+34,y);w(ref,0x119c+42,v[peer].dx);w(ref,0x119c+44,v[peer].dy);ref[0x119c+50]=f;l(ref,0x119c+10,0xd800);
  alerts=sounds=muted=0;ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff0000+a;c.irq_at=INT64_MAX;c.step_limit=500000;c.raster_hook=hook;
  module_dispatch(&c,0x1a92a,0);assert(!c.fault&&c.a[7]==0xffef04&&!muted);assert(alerts==(unsigned)(delta<=0)&&sounds==alerts);
  ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};int rc=zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,p,v,prof,accept,NULL,&e);
  if(rc!=1||e.attack_count!=alerts||memcmp(ram+a,ref+a,76)||memcmp(ram+6,ref+6,4)){
   fprintf(stderr,"kind=%u floor=%u axis=%u delta=%d rc=%d alerts=%u/%u\n",kind,f,axis,delta,rc,e.attack_count,alerts);
   for(unsigned i=0;i<76;i++)if(ram[a+i]!=ref[a+i])fprintf(stderr,"record %u %02x/%02x\n",i,ram[a+i],ref[a+i]);
   assert(0);
  }
  assert(!!e.alerted==!!alerts&&life.owner_peer[slot]==peer+1);cases++;total_alerts+=alerts;
 }
 printf("PASS %u full native patrol detection comparisons, %u alerts; 299/300/301 and 383/384/385 edges; 16 floors, 4 directions, 2 peer slots, 4 RNG seeds\n",cases,total_alerts);return 0;
}
