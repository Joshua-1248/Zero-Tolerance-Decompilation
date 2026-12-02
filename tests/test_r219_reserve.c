#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stdio.h>
#include <time.h>
#include "../src/native_menu_vdp.c"
static uint64_t slow(const ZTNativeMenuVDP *v,uint64_t c,unsigned n,unsigned loss){while(n--)c=zt_fifo_next_slot_kind(v,c,loss);return c;}
static double now(void){struct timespec t;assert(!clock_gettime(CLOCK_MONOTONIC,&t));return t.tv_sec+t.tv_nsec/1e9;}
int main(void){
 static ZTNativeMenuVDP v;uint32_t rng=1;unsigned checks=0;
 unsigned counts[]={0,1,2,15,16,17,18,19,160,161,162,165,166,167,197,198,199,203,204,205,2560,5120,65536,131072};
 for(unsigned mode=0;mode<32;mode++){
  v.reg[12]=mode&1;v.reg[1]=(mode&2?0x40:0)|(mode&4?8:0);v.fifo_vblank_origin=!!(mode&8);unsigned loss=!!(mode&16);
  for(unsigned i=0;i<sizeof counts/sizeof *counts;i++)for(unsigned k=0;k<12;k++){
   rng=rng*1664525u+1013904223u;uint64_t c=(uint64_t)rng+UINT64_C(90000000000);
   assert(zt_fifo_reserve(&v,c,counts[i],loss)==slow(&v,c,counts[i],loss));checks++;
  }
 }
 printf("PASS R219 %u burst endpoint comparisons including maximum length and all mode combinations\n",checks);
 v.reg[12]=1;v.reg[1]=0x74;v.fifo_vblank_origin=1;
 uint64_t a=0,b=0;double t=now();for(unsigned i=0;i<240;i++)a+=slow(&v,i*ZT_R172_FRAME_MCLK,5120,0);double old=now()-t;
 t=now();for(unsigned i=0;i<240;i++)b+=zt_fifo_reserve(&v,i*ZT_R172_FRAME_MCLK,5120,0);double fast=now()-t;
 assert(a==b);printf("PASS R219 240 x 2560-word reservation only: %.3f ms -> %.3f ms (%.2fx), endpoint checksum %llu\n",1000*old,1000*fast,old/fast,(unsigned long long)a);
}
