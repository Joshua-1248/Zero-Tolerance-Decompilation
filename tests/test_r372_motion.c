/* Independent native context prerequisite, not a shared multiplayer backend. */
#include "native_game_r158.h"
#include "retail_rom_check.h"
#include "../src/multiplayer/zt_mp_motion.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152];
static void step(ZTR158Game*g,unsigned pad){assert(zt_r158_game_vblank(g,(uint8_t)pad,0)==ZT_R158_AT_VBLANK&&!g->cpu.fault);}
static ZTR158Game*boot(unsigned slot){ZTR158Game*g=calloc(1,sizeof *g);assert(g);assert(!zt_r164_game_init_boot(g,rom,sizeof rom));g->skip_intro_parts=1;assert(zt_r158_game_start(g)==ZT_R158_AT_VBLANK);for(unsigned i=0;i<1800&&zt_r165_game_intro_stage(g)!=5;i++)step(g,0);assert(zt_r165_game_intro_stage(g)==5);unsigned selected=0;for(unsigned i=0;i<2600&&!zt_r164_in_gameplay(g);i++){unsigned sp=g->cpu.a[7]&65535u;for(unsigned j=sp;j<65532u&&j<sp+160u;j+=2)if(RD32(&g->cpu,0xff0000u+j)==0xe10){g->ram[0x28fc]=(uint8_t)slot;selected=1;break;}step(g,i%68<8?128:0);}assert(selected&&zt_r164_in_gameplay(g)&&g->ram[0x28fc]==slot&&!g->cheats.no_clip);return g;}
extern void f_00DAB8(ZTCpu *);
static void boundary(ZTCpu*c){if(c->last_pc==0xa1d2u||c->last_pc==0xe1aeu)FAULT(c,c->last_pc,0x37200001u);}
static void compare(const ZtMpMotionActor*a,const ZtMpMotionActor*b){const ZTPlayerMotionR10*x=&a->motion.input_and_smoothing,*y=&b->motion.input_and_smoothing;const ZTPlayerDisplacementR11*d=&a->motion.displacement,*e=&b->motion.displacement;
 if(x->heading!=y->heading)fprintf(stderr,"mismatch heading %d != %d\n",(int)x->heading,(int)y->heading);
 if(x->direction_x!=y->direction_x)fprintf(stderr,"mismatch direction_x %d != %d\n",(int)x->direction_x,(int)y->direction_x);
 if(x->direction_y!=y->direction_y)fprintf(stderr,"mismatch direction_y %d != %d\n",(int)x->direction_y,(int)y->direction_y);
 if(x->turn_current!=y->turn_current)fprintf(stderr,"mismatch turn_current %d != %d\n",(int)x->turn_current,(int)y->turn_current);
 if(x->turn_target!=y->turn_target)fprintf(stderr,"mismatch turn_target %d != %d\n",(int)x->turn_target,(int)y->turn_target);
 if(x->forward_current!=y->forward_current)fprintf(stderr,"mismatch forward_current %d != %d\n",(int)x->forward_current,(int)y->forward_current);
 if(x->forward_target!=y->forward_target)fprintf(stderr,"mismatch forward_target %d != %d\n",(int)x->forward_target,(int)y->forward_target);
 if(x->lateral_current!=y->lateral_current)fprintf(stderr,"mismatch lateral_current %d != %d\n",(int)x->lateral_current,(int)y->lateral_current);
 if(x->lateral_target!=y->lateral_target)fprintf(stderr,"mismatch lateral_target %d != %d\n",(int)x->lateral_target,(int)y->lateral_target);
 if(x->vertical_motion!=y->vertical_motion)fprintf(stderr,"mismatch vertical_motion %d != %d\n",(int)x->vertical_motion,(int)y->vertical_motion);
 if(x->scripted_motion!=y->scripted_motion)fprintf(stderr,"mismatch scripted_motion %d != %d\n",(int)x->scripted_motion,(int)y->scripted_motion);
 if(x->scripted_timer!=y->scripted_timer)fprintf(stderr,"mismatch scripted_timer %d != %d\n",(int)x->scripted_timer,(int)y->scripted_timer);
 if(x->motion_acceleration!=y->motion_acceleration)fprintf(stderr,"mismatch motion_acceleration %d != %d\n",(int)x->motion_acceleration,(int)y->motion_acceleration);
 assert(x->heading==y->heading&&x->direction_x==y->direction_x&&x->direction_y==y->direction_y&&x->turn_current==y->turn_current&&x->turn_target==y->turn_target&&x->forward_current==y->forward_current&&x->forward_target==y->forward_target&&x->lateral_current==y->lateral_current&&x->lateral_target==y->lateral_target&&x->vertical_motion==y->vertical_motion&&x->scripted_motion==y->scripted_motion&&x->scripted_timer==y->scripted_timer&&x->motion_acceleration==y->motion_acceleration);assert(d->x==e->x&&d->y==e->y&&d->residual_x==e->residual_x&&d->residual_y==e->residual_y);}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));unsigned slots[]={0,0x10,0x20};unsigned total=0;
 for(unsigned i=0;i<3;i++){ZTR158Game*g=boot(slots[i]);for(unsigned t=0;t<120;t++)step(g,0);ZtMpMotionWorld world,unchanged;assert(zt_mp_motion_world(g->head_ram,rom,sizeof rom,&world));unchanged=world;ZtMpMotionActor initial,a[36];assert(zt_mp_motion_actor(g->head_ram,&initial));static const unsigned pads[]={0,1,2,4,8,5,9,6,10,64,65,66,68,72,0};uint8_t *ram=malloc(65536);assert(ram);unsigned count=0;
  uint8_t *reference=malloc(36u*65536u);assert(reference);
  for(unsigned j=0;j<36;j++){a[j]=initial;memcpy(reference+j*65536u,g->head_ram,65536);}
  for(unsigned tick=0;tick<16;tick++)for(unsigned j=0;j<36;j++){
   memcpy(ram,reference+j*65536u,65536);unsigned pad=pads[(j+tick*3u)%15];ram[0x2e]=(uint8_t)pad;ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000u;c.a[7]=0xfff000u;c.raster_hook=boundary;c.raster_at=0;c.irq_at=INT64_MAX;c.step_limit=100000;
   assert(zt_mp_motion_step(&world,&a[j],(uint8_t)pad));f_00DAB8(&c);assert(c.fault_info==0x37200001u);ZtMpMotionActor expected;assert(zt_mp_motion_actor(ram,&expected));compare(&a[j],&expected);ram[0x32]=(uint8_t)pad;memcpy(reference+j*65536u,ram,65536);count++;
  }
  free(reference);
  assert(!memcmp(&world,&unchanged,sizeof world));assert(!zt_mp_motion_step(&world,&a[0],16));assert(!memcmp(&world,&unchanged,sizeof world));free(ram);zt_r158_game_stop(g);free(g);printf("slot=%02x independent actors=%u original movement-stage comparisons=%u\n",slots[i],36u,count);total+=count;
 }printf("PASS %u scoped original movement comparisons, no shared map mutation\n",total);return 0;}
