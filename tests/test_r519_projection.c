#include "../src/bzt/bzt_renderer_setup.h"
#include "native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void r519_reference_projection(ZTCpu*);
static uint32_t rng=0x519d276;static uint32_t rand32(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void sw(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void sl(uint8_t*r,unsigned a,uint32_t v){sw(r,a,v>>16);sw(r,a+2,v);}
int main(void){const BZTProfile*p=bzt_profile(BZT_PROTOTYPE_3M);uint8_t*r=malloc(65536),*e=malloc(65536);assert(r&&e);unsigned branches[4]={0},ready=0,rejected=0;
 for(unsigned i=0;i<32768;i++){
  memset(r,0xa5,65536);unsigned mode=i&3;int32_t z0=64+(int)(rand32()%0x200000),z1=64+(int)(rand32()%0x200000);int32_t x0=(mode&1)?-z0-(int32_t)(rand32()%0x100000):-(int32_t)(rand32()%(unsigned)z0);int32_t x1=(mode&2)?z1+(int32_t)(rand32()%0x100000):(int32_t)(rand32()%(unsigned)z1);
  if(i&0x1000){z0=(int32_t)(rand32()&0xffffu)-32768;z1=(int32_t)(rand32()&0xffffu)-32768;x0=(int32_t)(rand32()&0xffffu)-32768;x1=(int32_t)(rand32()&0xffffu)-32768;}
  if(i&0x2000){z0=(int32_t)rand32();z1=(int32_t)rand32();x0=(int32_t)rand32();x1=(int32_t)rand32();}
  sw(r,0xe66,i&4?0xff00:0);sl(r,0xe6a,(uint32_t)z0);sl(r,0xe6e,(uint32_t)x0);sl(r,0xe76,0x12345678);sl(r,0xe7a,(uint32_t)z1);sl(r,0xe7e,(uint32_t)x1);memcpy(e,r,65536);
  ZTCpu c={0};c.a[6]=0xff802a;c.a[7]=0xff7ffc;c.ram=e;c.step_limit=1000;r519_reference_projection(&c);assert(!c.fault);
  uint32_t next=0;assert(!bzt_july_project(p,r,&next));assert(next==(c.last_pc==0xd5ce?0xd4e4u:0xd4e2u));if(memcmp(r,e,65536)){fprintf(stderr,"mismatch %u mode %u next %x reference %x\n",i,mode,next,c.last_pc);for(unsigned j=0xe60;j<0xea0;j++)if(r[j]!=e[j])fprintf(stderr,"%x=%x expected %x\n",j,r[j],e[j]);abort();}
  branches[mode]++;if(next==0xd4e4)ready++;else rejected++;
 }
 printf("PASS %u full-RAM differential projection comparisons, %u projected, %u original early RTS; four branch fixtures %u/%u/%u/%u\n",32768u,ready,rejected,branches[0],branches[1],branches[2],branches[3]);free(e);free(r);return 0;}
