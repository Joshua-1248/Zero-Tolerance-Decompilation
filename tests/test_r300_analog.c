#include "native_game_r158.h"
#include "native_controls_r159.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int word(const ZTCpu *c,unsigned o){return (int16_t)((c->ram[o]<<8)|c->ram[o+1]);}
static void setword(ZTCpu *c,unsigned o,int v){c->ram[o]=(uint16_t)v>>8;c->ram[o+1]=(uint8_t)v;}
static int expected(int v,int dz){int a=v<0?-v:v,t=dz*32767/100;if(a<=t)return 0;if(a>32767)a=32767;int n=(a-t)*32767/(32767-t);int q=n*16/32767;if(!q&&n)q=1;return v<0?-q:q;}
int main(void){
 ZTR158Game *g=calloc(1,sizeof *g);assert(g);g->cpu.user=g;g->cpu.ram=g->ram;
 ZTR159Controls cfg;zt_r159_controls_defaults(&cfg);ZTHostGamepadR151 pad;zt_host_pad_init(&pad);pad.enabled=1;pad.fd=0;pad.axis_count=4;
 unsigned char keys[ZT_R159_ACTIONS]={0};uint8_t bits;unsigned count=0;
 for(int dz=10;dz<=60;dz+=10){cfg.deadzone_percent=dz;int last=-16;
  for(int raw=-32768;raw<=32767;raw++){
   pad.axes[3]=(int16_t)raw;zt_r160_modern_sample(&cfg,keys,&pad,&g->modern_motion,&bits);assert(!bits);
   int q=expected(raw,dz);assert(q>=last);last=q;
   if(q)setword(&g->cpu,0x0e7e,-q); /* oppose requested speed deliberately */
   zt_r160_apply_motion(&g->cpu);
   assert(word(&g->cpu,0x0e80)==q);assert(word(&g->cpu,0x0e7e)==q);count++;
  }
  pad.axes[3]=0;zt_r160_modern_sample(&cfg,keys,&pad,&g->modern_motion,&bits);zt_r160_apply_motion(&g->cpu);assert(!word(&g->cpu,0x0e7e));
 }
 /* Digital press and release must not bypass the native ramp, even with a gamepad present. */
 keys[ZT_R159_TURN_RIGHT]=1;setword(&g->cpu,0x0e7e,3);zt_r160_modern_sample(&cfg,keys,&pad,&g->modern_motion,&bits);zt_r160_apply_motion(&g->cpu);assert(word(&g->cpu,0x0e7e)==3&&word(&g->cpu,0x0e80)==16);
 keys[ZT_R159_TURN_RIGHT]=0;zt_r160_modern_sample(&cfg,keys,&pad,&g->modern_motion,&bits);zt_r160_apply_motion(&g->cpu);assert(word(&g->cpu,0x0e7e)==3&&!word(&g->cpu,0x0e80));
 pad.axes[3]=32767;zt_r160_modern_sample(&cfg,keys,&pad,&g->modern_motion,&bits);setword(&g->cpu,0x0de2,1);setword(&g->cpu,0x0e7e,-3);zt_r160_apply_motion(&g->cpu);assert(word(&g->cpu,0x0e7e)==-3&&!word(&g->cpu,0x0e80));
 setword(&g->cpu,0x0de2,0);g->modern_motion.enabled=0;zt_r160_apply_motion(&g->cpu);assert(word(&g->cpu,0x0e7e)==-3);
 free(g);printf("PASS %u raw axis/deadzone samples, immediate stop/reversal, monotonic response, digital and script gates\n",count);return 0;
}
