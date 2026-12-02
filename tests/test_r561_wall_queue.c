#include "bzt/bzt_wall_queue_r561.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t*rom=malloc(3145728),*ram=calloc(1,65536),*before=malloc(65536);assert(rom&&ram&&before&&fread(rom,1,3145728,f)==3145728);fclose(f);
 ZTCpu c={0};c.rom=rom;c.rom_len=3145728;c.ram=ram;BZTWallPlan561 p;unsigned transitions=0,spawns=0;
 for(unsigned k=0;k<8;k++)for(unsigned index=0;index<30;index++){
  memset(ram,0,65536);for(unsigned i=0;i<30;i++)WR8(&c,BZT_R561_WALL_QUEUE+i*8+4,255);WR8(&c,0xff5da2,index);
  unsigned cell=32*(2+k)+3+index%20;uint32_t a=BZT_R561_WALL_MAP+cell,q=BZT_R561_WALL_QUEUE+8*index;WR8(&c,a,rom[0x149f0+k]);
  assert(bzt_r561_wall_enqueue(&c,cell)==1&&RD32(&c,q)==a&&RD8(&c,q+4)==0&&RD8(&c,q+5)==0&&RD8(&c,q+6)==cell%32&&RD8(&c,q+7)==cell/32&&RD8(&c,0xff5da2)==(index+1)%30);
  for(unsigned t=1;t<=24;t++){
   assert(!bzt_r561_wall_tick(&c,&p));assert(p.count==(t%8==0));assert(RD8(&c,a)==rom[0x149f0+8*(t/8)+k]);assert(RD8(&c,q+4)==(t==24?255:t%8));
   if(p.count){assert(p.change[0].address==a&&p.change[0].old_tile==rom[0x149f0+8*(t/8-1)+k]&&p.change[0].new_tile==RD8(&c,a)&&p.change[0].spawn==(t==24)&&p.change[0].x==cell%32&&p.change[0].y==cell/32);transitions++;spawns+=p.change[0].spawn;
    if(t==24){BZTWallRelease561 r=p.change[0].release;unsigned x=(cell%32)*256,y=(cell/32)*256;
     unsigned d0[]={x+64,x+64,x+272,x-16},d1[]={y-16,y+272,y+64,y+64};
     unsigned d3[]={x+196,x+196,x+272,x-16},d4[]={y-16,y+272,y+196,y+196};
     assert(r.d0==d0[k%4]&&r.d1==d1[k%4]&&r.d3==d3[k%4]&&r.d4==d4[k%4]);
     assert(r.descriptor==(k<4?0xa628u:0xa64eu)&&r.d2==rom[k<4?0xa640u:0xa666u]);
    }}
  }
  assert(!bzt_r561_wall_tick(&c,&p)&&!p.count&&RD8(&c,0xff5da3)==25);
 }
 memset(ram,0,65536);for(unsigned i=0;i<30;i++)WR8(&c,BZT_R561_WALL_QUEUE+8*i+4,255);
 for(unsigned i=0;i<30;i++){WR8(&c,BZT_R561_WALL_MAP+i,rom[0x149f0+i%8]);assert(bzt_r561_wall_enqueue(&c,i)==1);}
 memcpy(before,ram,65536);assert(bzt_r561_wall_enqueue(&c,0)==-2&&!memcmp(before,ram,65536));
 for(unsigned t=1;t<=24;t++){assert(!bzt_r561_wall_tick(&c,&p));assert(p.count==(t%8==0?30u:0u));for(unsigned i=0;i<p.count;i++)assert(p.change[i].address==BZT_R561_WALL_MAP+i&&p.change[i].spawn==(t==24));}
 WR16(&c,0xff3c70,1);memcpy(before,ram,65536);assert(!bzt_r561_wall_tick(&c,&p)&&!p.count&&!bzt_r561_wall_enqueue(&c,0)&&!memcmp(before,ram,65536));
 WR16(&c,0xff3c70,0);WR8(&c,BZT_R561_WALL_QUEUE+4,0);WR32(&c,BZT_R561_WALL_QUEUE,0x123456);memcpy(before,ram,65536);assert(bzt_r561_wall_tick(&c,&p)==-2&&!memcmp(before,ram,65536));
 printf("PASS 240 wall type/queue-index fixtures, %u transitions, %u deferred release requests, 30 simultaneous records, wrap, region and pointer guards\n",transitions,spawns);free(rom);free(ram);free(before);return 0;}
