#include "../src/bzt/bzt_map.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned r16(const uint8_t*p){return p[0]*256u+p[1];}
static uint32_t r32(const uint8_t*p){return (uint32_t)r16(p)*65536u+r16(p+2);}
static void w16(uint8_t*p,unsigned v){p[0]=(uint8_t)(v>>8);p[1]=(uint8_t)v;}
static void w32(uint8_t*p,uint32_t v){w16(p,v>>16);w16(p+2,v);}
static unsigned by_prop(const uint8_t*r,const unsigned *hist,unsigned prop){
 const uint8_t *p=memchr(r+0xa4ea,(int)prop,256);
 return p&&p!=r+0xa5e9?hist[p-(r+0xa4ea)]:0;
}
int main(int argc,char**argv){
 assert(argc==2);const BZTProfile*p=bzt_identify_file(argv[1]);assert(p==bzt_profile(BZT_PROTOTYPE_3M));
 uint8_t *rom=malloc(p->size),*ram=malloc(65536),*before=malloc(65536),*expect=malloc(65536);assert(rom&&ram&&before&&expect);
 FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,p->size,f)==p->size);fclose(f);
 unsigned floors=0,scenarios=0,cells=0,rejections=0,records=0;
 for(unsigned region=0;region<4;region++){
  BZTMap m;memset(ram,0,65536);assert(!bzt_map_load_prefix(p,rom,p->size,region,ram,&m));
  assert(!bzt_july_region_resources(p,rom,p->size,region,ram));assert(!memcmp(ram+0x3d10,rom+0x97a40+56*region,56));
  for(unsigned floor=0;floor<m.floor_count;floor++){
   floors++;
   for(unsigned mode=0;mode<3;mode++){
    memset(ram,0,65536);assert(!bzt_map_load_prefix(p,rom,p->size,region,ram,&m));
    BZTFloorState s;assert(!bzt_floor_select_prefix(p,&m,floor,ram,&s));
    /* Test cold operands, one-axis backwards motion, and word wrap. */
    unsigned d2=mode==0?s.local_x_q8:mode==1?s.window_x-1:0xffff;
    unsigned d3=mode==0?s.local_y_q8:mode==1?s.window_y+1:0x8000;
    for(unsigned i=0;i<224;i++)ram[0xef0+i]=(uint8_t)(i*7+floor);
    for(unsigned i=0;i<240;i++)ram[0x5da4+i]=(uint8_t)(i*13+region);
    w16(ram+0x283a,3);w32(ram+0x283c,0xff123a);
    for(unsigned i=0;i<3;i++){unsigned a=0x123a+64*i;w32(ram+a,0xff123a+64*(i+1));w16(ram+a+36,0xffff-i);w16(ram+a+38,1+i);}
    w16(ram+0xe46,0xfff0);memcpy(before,ram,65536);memcpy(expect,ram,65536);
    unsigned dx=(d2+65536u-s.window_x)%65536u,dy=(d3+65536u-s.window_y)%65536u;
    unsigned grid=(32*dy+dx)%65536u;uint32_t delta=grid>=32768?grid-65536u:grid;
    for(unsigned i=0;i<16;i++){uint8_t *a=expect+0xef0+i*14;w32(a,r32(a)+delta);w16(a+8,r16(a+8)+256*dx);w16(a+10,r16(a+10)+256*dy);records++;}
    for(unsigned i=0;i<3;i++){uint8_t*a=expect+0x123a+i*64;w16(a+36,r16(a+36)+256*dx);w16(a+38,r16(a+38)+256*dy);records++;}
    if(!region)for(unsigned i=0;i<30;i++){uint8_t*a=expect+0x5da4+i*8;w32(a,r32(a)+delta);a[6]=(uint8_t)(a[6]+dx);a[7]=(uint8_t)(a[7]+dy);records++;}
    unsigned start=0xb9fc+s.packed_offset+s.window_y*s.width+s.window_x;
    for(unsigned y=0;y<32;y++)for(unsigned x=0;x<32;x++)expect[0xa5fa+32*y+x]=before[start+y*s.width+x];
    unsigned hist[256]={0};for(unsigned i=0;i<16384;i++)hist[before[0xb9fc+i]]++;
    const uint8_t *found=memchr(before+0xa4ea,0x79,256);expect[0xe48]=found?(uint8_t)(found-(before+0xa4ea)):255;
    w16(expect+0xe40,by_prop(before,hist,0x79));unsigned total=0;
    for(unsigned prop=0x29;prop<=0x2c;prop++)total+=by_prop(before,hist,prop);
    for(unsigned prop=0x65;prop<=0x6b;prop++)total+=by_prop(before,hist,prop);
    for(unsigned prop=8;prop<=10;prop++)total+=by_prop(before,hist,prop);
    total+=by_prop(before,hist,0x27);for(unsigned id=0xec;id<=0xef;id++)total+=2*hist[id]+2*hist[id+8];
    w16(expect+0xe42,total);w16(expect+0xe46,0xfff0+by_prop(before,hist,0x25));
    assert(!bzt_july_floor_finish(p,&m,&s,(uint16_t)d2,(uint16_t)d3,ram));assert(!memcmp(expect,ram,65536));scenarios++;
    for(unsigned i=0;i<1024;i++){
     unsigned index=start-0xb9fc+i/32*s.width+i%32,packed=0,meta=0;int rc=bzt_july_window_cell(ram,i,&packed,&meta);
     if(index>=16384){assert(rc==-2);rejections++;continue;}
     assert(!rc&&packed==0xb9fc+index&&meta==0x3d9eu+index/2);uint8_t old=ram[packed],newv=(uint8_t)(old^255u),oldlocal=ram[0xa5fa+i];ram[0xa5fa+i]=newv;
     assert(!bzt_july_store_window_cell(ram,i)&&ram[packed]==newv);ram[packed]=old;ram[0xa5fa+i]=oldlocal;cells++;
    }
    memcpy(ram,before,65536);w32(ram+0x283c,0x123456);memcpy(expect,ram,65536);assert(bzt_july_floor_finish(p,&m,&s,(uint16_t)d2,(uint16_t)d3,ram)==-2);assert(!memcmp(expect,ram,65536));rejections++;
   }
  }
 }
 printf("PASS July %u regions / %u floors / %u full 64KiB RAM comparisons / %u record updates / %u cell mappings and writes / %u guard rejections\n",4u,floors,scenarios,records,cells,rejections);
 free(rom);free(ram);free(before);free(expect);return 0;
}
