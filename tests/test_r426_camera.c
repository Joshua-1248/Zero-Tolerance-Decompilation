#include "../src/multiplayer/zt_mp_gameplay.h"
#include "native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static unsigned word(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static unsigned sound;
static void trace(ZTCpu*c){if(c->last_pc==0xd760u)sound=c->d[0]&65535;}
static uint32_t rd(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void wr(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
int main(int argc,char**argv){assert(argc==2);uint8_t *rom=malloc(2097152),*r=calloc(1,65536),*s=malloc(65536),*before=malloc(65536);FILE*f=fopen(argv[1],"rb");assert(rom&&r&&s&&before&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 const int velocity[]={0,1,19,39,40,41,64,-40,-64,120,-120};unsigned cases=0,steps=0,bobs=0;
 for(unsigned phase=0;phase<512;phase+=16)for(unsigned v=0;v<sizeof velocity/sizeof *velocity;v++)for(unsigned d=0;d<2;d++){
  memset(r,0,65536);put(r,0xe26,phase);put(r,0xe82,d?0:velocity[v]);put(r,0xe86,d?velocity[v]:0);put(r,0xe04,511);put(r,0xe00,word(rom,0x8124+4*511));put(r,0xe02,word(rom,0x8126+4*511));put(r,0xe1a,64);r[0x2726]=101;memcpy(s,r,65536);memcpy(before,r,65536);
  ZTCpu c={0};c.ram=s;c.rom=rom;c.rom_len=2097152;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=rd;c.io_write=wr;c.raster_hook=trace;sound=0;module_dispatch(&c,0xec1c,0);assert(!c.fault&&c.a[7]==0xffef04);ZTR158Pose expected,actual;zt_r158_pose_from_ram(s,&expected);unsigned actualsound=0;assert(zt_mp_camera_begin(r,rom,2097152,&actualsound));zt_r158_pose_from_ram(r,&actual);assert(!memcmp(r+0xe00,s+0xe00,6)&&!memcmp(r+0xe1a,s+0xe1a,2));assert(expected.angle==actual.angle&&expected.vertical==actual.vertical);assert(actualsound==sound);if(sound)steps++;if(word(r,0xe28)||word(r,0xe2a))bobs++;
  c.a[7]=0xffef00;module_dispatch(&c,0xecc0,0);assert(!c.fault&&c.a[7]==0xffef04);assert(zt_mp_camera_end(r,rom,2097152));assert(!memcmp(r+0xe26,s+0xe26,14)&&r[0x2726]==s[0x2726]);memcpy(before+0xe26,r+0xe26,14);before[0x2726]=r[0x2726];assert(!memcmp(before,r,65536));cases++;
 }
 assert(steps&&bobs);printf("PASS %u native camera/restore comparisons, %u footstep events, %u displaced poses; no other RAM mutation\n",cases,steps,bobs);free(rom);free(r);free(s);free(before);return 0;}
