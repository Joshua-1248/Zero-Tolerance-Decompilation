#include "bzt/bzt_impact_render_r554.h"
#include "bzt/bzt_enemy_sprite_r564.h"
#include "bzt/bzt_renderer_setup.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Detached production-renderer test: 2 wall enemies, 1 impact, 1 tile.
 * Separate reference invokes the individual recovered draw leaves in
 * depth order; does not use production queue/merge. */
static unsigned setup(ZTCpu*c,unsigned kind,unsigned x,unsigned y){
 uint32_t a;assert(bzt_r552_actor_allocate(c,&a)==1);
 WR16(c,a+4,0xdd);WR32(c,a+0x16,kind?0x16194:0x15624);WR32(c,a+0x12,kind?0x164d8:0x15962);WR32(c,a+0x46,kind?0x1848e2:0x164820);
 WR16(c,a+0x24,x);WR16(c,a+0x26,y);WR16(c,a+0x28,(uint16_t)-32);WR8(c,a+0x38,0);WR16(c,a+0x3a,600);WR16(c,a+0x2e,32);WR16(c,a+0x30,16);return a;
}
typedef struct {unsigned a,scale;int center;} Entry;
static void render_one(ZTCpu*c,const BZTProfile*p,Entry e){
 uint32_t shade=RD32(c,0xff3d48);ZTDirectSpriteLayout l={0x101fc,0x10fea,0x624a,0x8a4a};
 if(!e.a){int dim=e.scale/4;int y=40+(32*(int)e.scale>>6)-dim;assert(zt_shared_direct_sprite_r548(c->rom,c->rom_len,c->ram,l,RD32(c,0xff3d44)+0x1c00,shade,e.center-dim/2,y,dim,dim,e.scale)>=0);}
 else if(RD16(c,e.a+4)==1){BZTImpactSprite554 g;assert(!bzt_r554_impact_sprite(c,e.a,(BZTActorProjection553){e.scale,e.center},&g));assert(zt_shared_direct_sprite_r548(c->rom,c->rom_len,c->ram,l,g.source,shade,g.x,g.y,g.width,g.height,g.scale)>=0);}
 else assert(bzt_july_draw_wall_enemy_r564(p,c->rom,c->rom_len,c->ram,e.a,e.scale,e.center)==1);
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t*rom=malloc(3145728),*ram=malloc(65536),*want=malloc(65536),*before=malloc(65536),*reverse=malloc(65536);assert(rom&&ram&&want&&before&&reverse&&fread(rom,1,3145728,f)==3145728);fclose(f);ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=3145728;const BZTProfile*p=bzt_profile(BZT_PROTOTYPE_3M);unsigned cases=0,sensitive=0,large=0,unknown=0;unsigned d[3]={54,90,140};
 for(unsigned region=0;region<4;region++)for(unsigned first=0;first<3;first++)for(unsigned second=0;second<3;second++)if(first!=second)for(int delta=-1;delta<=1;delta++)for(unsigned heading=0;heading<2;heading++){
  memset(ram,0,65536);memcpy(ram+0x3d10,rom+0x97a40+56*region,56);WR32(&c,0xff3d48,RD32(&c,0xff3d1c));WR16(&c,0xff1094,0xffff);WR16(&c,0xff1096,0xffff);WR32(&c,0xff11b0,0xff10f2);WR16(&c,0xff0dfa,0x1000);WR16(&c,0xff0dfc,0x1000);WR16(&c,0xff0e0e,heading?0:256);WR16(&c,0xff0e10,heading?256:0);unsigned rest=3-first-second;
  uint32_t a=setup(&c,0,0x1000+(heading?0:d[first]),0x1000+(heading?d[first]:0));uint32_t b=setup(&c,1,0x1000+(heading?0:d[second]),0x1000+(heading?d[second]:0));uint32_t impact;assert(bzt_r552_impact_record(&c,0x1000+(heading?0:d[rest]),0x1000+(heading?d[rest]:0),&impact)==1);WR16(&c,impact+0x28,(uint16_t)-32);
  Entry e[4];uint32_t list[]={a,b,impact};for(unsigned i=0;i<3;i++){BZTActorProjection553 pr;assert(bzt_r553_actor_project(&c,list[i],&pr)==1);e[i]=(Entry){list[i],pr.scale,pr.center};}
  if(e[1].scale>259)large++;
  e[3]=(Entry){0,e[1].scale+delta,64};WR16(&c,0xff10ec,0x20);WR16(&c,0xff10ee,e[3].scale);WR16(&c,0xff10f0,64);
  /* At equal actor and tile depth original BGE draws tile first. */
  for(unsigned i=0;i<4;i++)for(unsigned j=i+1;j<4;j++)if(e[i].scale>e[j].scale||(e[i].scale==e[j].scale&&e[j].a==0)){Entry t=e[i];e[i]=e[j];e[j]=t;}
  memset(ram+0x624a,0x5a,10240);for(unsigned i=0;i<128;i++)WR16(&c,0xff8a4a+2*i,i%5?0:300);
  memcpy(before,ram,65536);memcpy(want,ram,65536);memcpy(reverse,ram,65536);ZTCpu n=c;n.ram=want;for(unsigned i=0;i<4;i++)render_one(&n,p,e[i]);n.ram=reverse;for(int i=3;i>=0;i--)render_one(&n,p,e[i]);if(memcmp(want+0x624a,reverse+0x624a,10240))sensitive++;
  uint32_t pc=0x1bebe;assert(!bzt_july_render_actors_to(p,rom,3145728,ram,&pc,0x174a)&&pc==0x174a);assert(!memcmp(ram+0x624a,want+0x624a,10240));assert(!memcmp(ram+0x8a4a,want+0x8a4a,256));assert(RD16(&c,a+0x40)==zt_sprite_r548_w(want,(a+0x40)&65535));assert(RD16(&c,b+0x40)==zt_sprite_r548_w(want,(b+0x40)&65535));cases++;
  memcpy(ram,before,65536);WR32(&c,b+0x12,0x123456);memcpy(want,ram,65536);pc=0x1bebe;assert(bzt_july_render_actors_to(p,rom,3145728,ram,&pc,0x174a)==-2&&!memcmp(ram,want,65536));unknown++;
  memcpy(ram,before,65536);WR16(&c,0xff1094,0);memcpy(want,ram,65536);pc=0x1bebe;assert(bzt_july_render_actors_to(p,rom,3145728,ram,&pc,0x174a)==-2&&!memcmp(ram,want,65536));
 }
 assert(sensitive&&large);printf("PASS %u mixed 2-enemy/impact/tile draws, %u order-sensitive, %u close-range second-bank cases, %u unknown callback and shade rollback pairs\n",cases,sensitive,large,unknown);free(rom);free(ram);free(want);free(before);free(reverse);return 0;}
