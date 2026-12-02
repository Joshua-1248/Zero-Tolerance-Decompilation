#include "bzt/bzt_impact_render_r554.h"
#include "bzt/bzt_actor_scheduler_r553.h"
#include "bzt/bzt_renderer_setup.h"
#include "native_shared_automap_r531.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void pixel_reference(const uint8_t*rom,uint8_t*r,BZTImpactSprite554 g,uint32_t shade){
 if(!g.height||!g.width)return;
 uint32_t rows=zt_sprite_r548_l(rom,0x101fc+4*g.height);
 unsigned off=0;
 for(unsigned i=0;i<g.width;i++){
  if(g.width<16)off+=zt_sprite_r548_w(rom,0x10fea+32*g.width+2*i);else off=32*(16*i/g.width);
  int x=g.x+(int)i;if(x<0||x>=128||g.scale<zt_sprite_r548_w(r,0x8a4a+2*x))continue;
  for(unsigned j=0;j<g.height;j++){
   int y=g.y+(int)j;if(y<0||y>=80)continue;
   unsigned v=rom[g.source+off+rom[rows+j]];
   if(v)r[0x624a+80*((unsigned)x&~3u)+((unsigned)x&3u)+4*(unsigned)y]=rom[shade+v];
  }
 }
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t*rom=malloc(3145728),*ram=calloc(65536,1),*expected=malloc(65536);assert(rom&&ram&&expected&&fread(rom,1,3145728,f)==3145728);fclose(f);
 ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=3145728;
 /* Original heap insertion retains an equal parent. Removal chooses the
  * left child on equal keys and retains the last entry on equal depth. */
 unsigned passes=0;for(unsigned pattern=0;pattern<8;pattern++){
  BZTActorQueue554 q={0},ref={0};
  for(unsigned i=0;i<64;i++){
   unsigned scale=pattern==0?100:pattern==1?i+1:pattern==2?64-i:1+((i*37+pattern*17)%19);
   BZTActorQueueEntry554 e={(uint16_t)scale,(int16_t)(i-32),(uint32_t)(i+1)};
   unsigned pos=ref.count++;while(pos){unsigned parent=(pos-1)/2;if(e.scale>=ref.entry[parent].scale)break;ref.entry[pos]=ref.entry[parent];pos=parent;}ref.entry[pos]=e;
   assert(!bzt_r554_heap_leaf(&q,1,e)&&q.count==ref.count);for(unsigned j=0;j<q.count;j++)assert(q.entry[j].actor==ref.entry[j].actor&&q.entry[j].scale==ref.entry[j].scale&&q.entry[j].center==ref.entry[j].center);passes++;
  }
  while(ref.count){BZTActorQueueEntry554 tail=ref.entry[--ref.count];unsigned pos=0;while(2*pos+1<ref.count){unsigned child=2*pos+1;if(child+1<ref.count&&ref.entry[child+1].scale<ref.entry[child].scale)child++;if(tail.scale<=ref.entry[child].scale)break;ref.entry[pos]=ref.entry[child];pos=child;}ref.entry[pos]=tail;
   assert(!bzt_r554_heap_leaf(&q,0,(BZTActorQueueEntry554){0})&&q.count==ref.count);for(unsigned j=0;j<q.count;j++)assert(q.entry[j].actor==ref.entry[j].actor&&q.entry[j].scale==ref.entry[j].scale&&q.entry[j].center==ref.entry[j].center);passes++;
  }
 }
 printf("PASS %u native heap insert/remove operations against independent tie-sensitive reference\n",passes);
 const BZTProfile*p=bzt_profile(BZT_PROTOTYPE_3M);unsigned fixtures=0,drawn=0;
 for(unsigned region=0;region<4;region++)for(unsigned phase=0;phase<4;phase++)for(unsigned depth=64;depth<=512;depth*=2){
  memset(ram,0,65536);memcpy(ram+0x3d10,rom+0x97a40+56*region,56);WR32(&c,0xff3d48,RD32(&c,0xff3d1c));WR16(&c,0xff1094,0xffff);WR16(&c,0xff1096,0xffff);WR32(&c,0xff11b0,0xff10e8);WR16(&c,0xff0dfa,0x1000);WR16(&c,0xff0dfc,0x1000);WR16(&c,0xff0e0e,256);
  uint32_t a=0;assert(bzt_r552_impact_record(&c,0x1000+depth,0x1000,&a)==1);WR8(&c,a+0x38,phase);WR16(&c,a+0x28,4);
  BZTActorProjection553 pr;assert(bzt_r553_actor_project(&c,a,&pr)==1);BZTImpactSprite554 g;assert(!bzt_r554_impact_sprite(&c,a,pr,&g));assert(g.source==RD32(&c,0xff3d44)+0x7e00+512*(2-(int)phase));assert(g.height==pr.scale/4&&g.width==pr.scale/8&&g.x==64-g.width/2&&g.y==40-(int)((4*pr.scale+63)/64)-g.width);
  memset(ram+0x624a,0x5a,10240);for(unsigned k=0;k<128;k++)WR16(&c,0xff8a4a+2*k,k%3?0:300);memcpy(expected,ram,65536);pixel_reference(rom,expected,g,RD32(&c,0xff3d48));
  uint32_t pc=0x1bebe;assert(!bzt_july_render_actors_to(p,rom,3145728,ram,&pc,0x174a)&&pc==0x174a);assert(!memcmp(ram+0x624a,expected+0x624a,10240));
  for(unsigned i=0;i<10240;i++)if(ram[0x624a+i]!=0x5a)drawn++;
  /* Unknown actor types must leave RAM untouched. */
  WR32(&c,a+0x12,0x123456);memcpy(expected,ram,65536);pc=0x1bebe;assert(bzt_july_render_actors_to(p,rom,3145728,ram,&pc,0x174a)==-2&&!memcmp(ram,expected,65536));fixtures++;
 }
 assert(drawn);printf("PASS %u original-ROM impact render fixtures, %u changed raster pixels, unknown callback guard\n",fixtures,drawn);
 /* Tile/actor merge: test both depth branches, including equality.
  * Use original property $20 callback and its bank data. */
 unsigned ordered=0,order_sensitive=0;
 for(unsigned phase=0;phase<4;phase++)for(int delta=-1;delta<=1;delta++){
  memset(ram,0,65536);memcpy(ram+0x3d10,rom+0x97a40,56);WR32(&c,0xff3d48,RD32(&c,0xff3d1c));WR16(&c,0xff1094,0xffff);WR16(&c,0xff1096,0xffff);WR32(&c,0xff11b0,0xff10f2);WR16(&c,0xff0dfa,0x1000);WR16(&c,0xff0dfc,0x1000);WR16(&c,0xff0e0e,256);
  uint32_t a=0;assert(bzt_r552_impact_record(&c,0x1100,0x1000,&a)==1);WR8(&c,a+0x38,phase);WR16(&c,a+0x28,(uint16_t)-24);
  BZTActorProjection553 pr;assert(bzt_r553_actor_project(&c,a,&pr)==1);BZTImpactSprite554 g;assert(!bzt_r554_impact_sprite(&c,a,pr,&g));
  unsigned scale=pr.scale+delta,dim=scale/4;int center=64;
  /* Place the tile's bottom edge so the impact overlaps it. */
  BZTImpactSprite554 tile={RD32(&c,0xff3d44)+0x1c00,(int16_t)(center-(int)(dim/2)),(int16_t)(40+(32*(int)scale>>6)-(int)dim),(uint16_t)dim,(uint16_t)dim,(uint16_t)scale};
  WR16(&c,0xff10ec,0x20);WR16(&c,0xff10ee,scale);WR16(&c,0xff10f0,center);
  memset(ram+0x624a,0x5a,10240);memcpy(expected,ram,65536);uint32_t shade=RD32(&c,0xff3d48);
  if(pr.scale<scale){pixel_reference(rom,expected,g,shade);pixel_reference(rom,expected,tile,shade);}
  else{pixel_reference(rom,expected,tile,shade);pixel_reference(rom,expected,g,shade);}
  uint8_t reverse[65536];memcpy(reverse,ram,sizeof reverse);
  if(pr.scale<scale){pixel_reference(rom,reverse,tile,shade);pixel_reference(rom,reverse,g,shade);}
  else{pixel_reference(rom,reverse,g,shade);pixel_reference(rom,reverse,tile,shade);}
  if(memcmp(reverse+0x624a,expected+0x624a,10240))order_sensitive++;
  uint32_t pc=0x1bebe;assert(!bzt_july_render_actors_to(p,rom,3145728,ram,&pc,0x174a)&&pc==0x174a);assert(!memcmp(ram+0x624a,expected+0x624a,10240));ordered++;
 }
 assert(order_sensitive==ordered);printf("PASS %u actor/tile depth merge fixtures (%u order-sensitive)\n",ordered,order_sensitive);
 /* The original shared actor marker routine does not enqueue a marker
  * for ordinary impacts, even if they lie within the player map radius. */
 memset(ram,0,65536);WR16(&c,0xff0df6,0x1000);WR16(&c,0xff0df8,0x1000);
 for(unsigned i=0;i<64;i++){uint32_t a;assert(bzt_r552_impact_record(&c,0x1000+i,0x1000+i,&a)==1);}
 assert(bzt_r554_impact_context(&c));c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[2]=0xff0044;c.step_limit=4096;c.steps=0;
 zt_automap_actor_marker_r534(&c,0xf6b0,0,1);assert(!c.fault&&c.a[7]==0xfff004&&c.a[2]==0xff0044&&!RD16(&c,0xff0042));
 WR32(&c,BZT_R552_POOL+0x16,0x1cbee);assert(!bzt_r554_impact_context(&c));
 puts("PASS shared automap scan with 64 impact actors: no false markers; unclassified actor rejected");
 /* Exercise the scheduler and production renderer together for all four
  * ordinary impact lifetimes on detached original resource layouts. */
 unsigned live_calls=0;
 for(unsigned region=0;region<4;region++){
  memset(ram,0,65536);memcpy(ram+0x3d10,rom+0x97a40+56*region,56);WR32(&c,0xff3d48,RD32(&c,0xff3d1c));WR16(&c,0xff1094,0xffff);WR16(&c,0xff1096,0xffff);WR32(&c,0xff11b0,0xff10e8);WR16(&c,0xff0dfa,0x1000);WR16(&c,0xff0dfc,0x1000);WR16(&c,0xff0e0e,256);
  uint32_t a=0;assert(bzt_r552_impact_record(&c,0x1100,0x1000,&a)==1);
  for(unsigned tick=0;tick<4;tick++){
   assert(!bzt_r553_impact_scheduler(&c));assert(RD16(&c,BZT_R552_COUNT)==(tick<3));
   memset(ram+0x624a,0x5a,10240);memcpy(expected,ram,65536);
   if(tick<3){BZTActorProjection553 pr;BZTImpactSprite554 g;assert(RD8(&c,a+0x38)==2-tick&&bzt_r553_actor_project(&c,a,&pr)==1&&!bzt_r554_impact_sprite(&c,a,pr,&g));pixel_reference(rom,expected,g,RD32(&c,0xff3d48));}
   uint32_t pc=0x1bebe;assert(!bzt_july_render_actors_to(p,rom,3145728,ram,&pc,0x174a)&&pc==0x174a&&!memcmp(ram+0x624a,expected+0x624a,10240));live_calls++;
  }
  assert(!RD32(&c,BZT_R552_HEAD));
 }
 printf("PASS %u combined scheduler/render calls across four detached lifecycles\n",live_calls);
 free(expected);free(ram);free(rom);return 0;
}
