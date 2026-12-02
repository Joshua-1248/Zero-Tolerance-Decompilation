#include "native_game_r158.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
static void pass(ZTCpu *c){c->a[7]+=4;}
int main(void){ZTR158Game *g=calloc(1,sizeof *g);assert(g);g->cpu.ram=g->ram;g->cpu.user=g;g->cpu.a[7]=0xfff000;g->smooth_enabled=g->cadence_armed=1;g->vblanks=19;for(unsigned i=0;i<5;i++)zt_r208_actor_call(&g->cpu,pass,0x16b6);printf("AI dispatch opportunities=%llu next=%llu (expected 4,24)\n",(unsigned long long)g->ai_ticks,(unsigned long long)g->ai_next);int ok=g->ai_ticks==4&&g->ai_next==24;free(g);return !ok;}
