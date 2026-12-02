#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void wr(ZTCpu*c,unsigned a,int v){c->ram[a]=(uint8_t)((uint16_t)v>>8);c->ram[a+1]=(uint8_t)v;}
static int rd(ZTCpu*c,unsigned a){return (int16_t)((c->ram[a]<<8)|c->ram[a+1]);}
int main(void){ZTR158Game*g=calloc(1,sizeof *g);assert(g);ZTCpu*c=&g->cpu;c->user=g;c->ram=g->ram;g->head_valid=1;g->r315_real_campaign=1;g->r315_responsive_movement=1;
 unsigned cases=0;
 for(int v=-35;v<=45;v++)for(int t=-35;t<=45;t++){
  wr(c,0xe82,v);wr(c,0xe84,t);zt_r160_apply_motion(c);int d=t-v;
  assert(rd(c,0xe82)==v+(d>0?(d+1)/2:d<0?(d-1)/2:0));assert(rd(c,0xe84)==t);cases++;
 }
 for(int v=-40;v<=40;v++)for(int t=-40;t<=40;t++){
  wr(c,0xe86,v);wr(c,0xe88,t);zt_r160_apply_motion(c);int d=t-v;
  assert(rd(c,0xe86)==v+(d>0?(d+1)/2:d<0?(d-1)/2:0));assert(rd(c,0xe88)==t);cases++;
 }
 wr(c,0xe82,0);wr(c,0xe84,40);wr(c,0xe86,0);wr(c,0xe88,-40);
 for(unsigned gate=0;gate<10;gate++){
  g->r315_responsive_movement=gate!=0;g->r315_real_campaign=gate!=1;g->head_valid=gate!=2;g->vblanks=gate==3?90:0;wr(c,0xde2,gate==4?1:0);wr(c,0xe1a,gate==5?1:gate==8?-1:0);wr(c,0xe20,gate==6?9:0);c->in_irq=gate==7;wr(c,0xe1c,gate==9?-16:0);
  uint8_t before[65536];memcpy(before,g->ram,sizeof before);zt_r160_apply_motion(c);assert(!memcmp(before,g->ram,sizeof before));
 }
 g->r315_responsive_movement=g->r315_real_campaign=g->head_valid=1;g->vblanks=0;c->in_irq=0;
 wr(c,0xe1c,0);wr(c,0xe82,0);wr(c,0xe86,0);g->modern_motion=(ZTR160Motion){.enabled=1,.forward=16384,.lateral=-8192};zt_r160_apply_motion(c);assert(rd(c,0xe84)==20&&rd(c,0xe82)==10&&rd(c,0xe88)==-10&&rd(c,0xe86)==-5);
 wr(c,0xe82,0);wr(c,0xe86,0);g->modern_motion.jump=1;zt_r160_apply_motion(c);assert(rd(c,0xe20)==9&&rd(c,0xe82)==0&&rd(c,0xe86)==0);
 free(g);printf("PASS %u signed velocity/target combinations; 10 disabled/script/airborne/crouch gates; proportional analog and jump edge\n",cases);
}
