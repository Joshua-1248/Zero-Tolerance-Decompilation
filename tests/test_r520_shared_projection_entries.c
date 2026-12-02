#include "native_shared_projection_r520.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
uint32_t r520_old_projection(ZTCpu*,uint32_t);
static uint32_t rng=0x520ca4cu;
static uint32_t rand32(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void run_shared(ZTCpu*c,uint32_t pc,uint32_t*continuation){
 if(pc==0xca3a){ {STEP(c,0xca3a,8);c->a[5]=0xd5ce;} {STEP(c,0xca3e,10);}pc=0xca4c;}
 else if(pc==0xca40){ {STEP(c,0xca40,8);c->a[5]=0xca46;} {STEP(c,0xca44,10);}pc=0xca4c;}
 else if(pc==0xca48){ {STEP(c,0xca48,8);c->a[5]=0xccb6;}pc=0xca4c;}
 zt_shared_projection_r520(c,pc,0,0,continuation);
 if(c->fault||!*continuation)return;
 if(*continuation==0xca46){ {STEP(c,0xca46,16);c->a[7]+=4;}*continuation=0;}
 else if(*continuation!=0xccb6&&*continuation!=0xd5ce){FAULT(c,c->last_pc,*continuation);*continuation=0;}
}
int main(void){static const unsigned entries[]={0xca3a,0xca40,0xca48,0xcaaa,0xcb00,0xcbac,0xcbc0,0xcbcc,0xcc00,0xccaa};static const unsigned targets[]={0xccb6,0xd5ce,0xca46,0,0x1234};uint8_t *a=malloc(65536),*b=malloc(65536);assert(a&&b);unsigned n=0;
 for(unsigned i=0;i<sizeof(entries)/sizeof(entries[0]);i++){for(unsigned j=0;j<4096;j++){
  memset(a,0xa5,65536);ZTCpu c={0};for(unsigned k=0;k<8;k++){c.d[k]=rand32();c.a[k]=rand32();}c.ram=a;c.step_limit=1000;c.irq_at=INT64_MAX;c.raster_at=INT64_MAX;c.a[2]=0xff0e3c;c.a[3]=0xff0e4c;c.a[6]=0xff8000;c.a[7]=0xff7ffc;c.a[5]=targets[j%5];c.x=rand32()&1;c.n=rand32()&1;c.z=rand32()&1;c.v=rand32()&1;c.cf=rand32()&1;
  for(unsigned k=0xe3c;k<0xe66;k+=2){uint16_t z=(uint16_t)rand32();a[k]=z>>8;a[k+1]=z;}
  memcpy(b,a,65536);ZTCpu d=c;d.ram=b;unsigned old=r520_old_projection(&c,entries[i]),new=0;run_shared(&d,entries[i],&new);d.ram=a;
  if(old!=new||memcmp(a,b,65536)||memcmp(&c,&d,sizeof c)){fprintf(stderr,"entry %x sample %u: old cont=%x new=%x old pc=%x new=%x old fault=%d new=%d old cycles=%lld new=%lld old steps=%llu new=%llu\n",entries[i],j,old,new,c.last_pc,d.last_pc,c.fault,d.fault,(long long)c.cycles,(long long)d.cycles,(unsigned long long)c.steps,(unsigned long long)d.steps);return 1;}n++;
 }}
 printf("PASS %u original retail projection entry comparisons, full registers/flags/cycles/RAM and continuation (%zu entries)\n",n,sizeof entries/sizeof entries[0]);free(a);free(b);return 0;}
