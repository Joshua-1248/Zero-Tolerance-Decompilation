#include "bzt/bzt_automap_draw_r533.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../verification/r533/retail_automap_draw_reference.inc"
typedef struct { unsigned n; uint32_t addr[128]; uint16_t data[128]; } Trace;
static void io(ZTCpu*c,uint32_t a,uint32_t v,unsigned size){Trace*t=c->user;assert(size==2&&t->n<128);t->addr[t->n]=a;t->data[t->n++]=(uint16_t)v;}
static unsigned getw(const uint8_t*p){return p[0]*256u+p[1];}
static unsigned getl(const uint8_t*p){return (getw(p)<<16)|getw(p+2);}
static void putw(uint8_t*p,unsigned v){p[0]=(uint8_t)(v>>8);p[1]=(uint8_t)v;}
static void putl(uint8_t*p,unsigned v){putw(p,v>>16);putw(p+2,v);}
static uint32_t rng=0x537bc5u;
static uint32_t random32(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static uint8_t* load(const char*p,size_t*n){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long l=ftell(f);assert(l>0);*n=(size_t)l;rewind(f);uint8_t*r=malloc(*n);assert(r&&fread(r,1,*n,f)==*n);fclose(f);return r;}
static void same(ZTCpu*a,ZTCpu*b,Trace*t,Trace*u){assert(!a->fault&&!b->fault);assert(!memcmp(a->d,b->d,sizeof a->d)&&!memcmp(a->a,b->a,sizeof a->a));assert(a->x==b->x&&a->n==b->n&&a->z==b->z&&a->v==b->v&&a->cf==b->cf&&a->steps==b->steps&&a->cycles==b->cycles&&a->last_pc==b->last_pc);assert(t->n==u->n&&!memcmp(t->addr,u->addr,t->n*sizeof t->addr[0])&&!memcmp(t->data,u->data,t->n*sizeof t->data[0]));}
int main(int argc,char**argv){assert(argc==3);size_t rn,bn;uint8_t*ret=load(argv[1],&rn),*bzt=load(argv[2],&bn),*ram=calloc(1,65536);assert(ram&&rn==2097152&&bn==3145728);
 /* Exact opcode spans for the common row setup and lookup; tile-base
  * immediate differs, remaining code is identical. */
 assert(!memcmp(ret+0xe8ee,bzt+0xf446,30));
 assert(!memcmp(ret+0xe238,bzt+0xec66,6));
 assert(!memcmp(ret+0xe922,bzt+0xf50e,6));
 for(unsigned i=0;i<65536;i++){
  Trace t={0},u={0};ZTCpu a={0};a.ram=ram;a.rom=ret;a.rom_len=(uint32_t)rn;a.step_limit=64;a.io_write=io;a.user=&t;
  for(unsigned j=0;j<8;j++){a.d[j]=random32();a.a[j]=random32();}a.d[2]=(a.d[2]&0xffff0000u)|i;a.d[3]=(a.d[3]&0xffff0000u)|(i&255u);a.x=i&1u;a.n=(i>>1)&1u;a.z=(i>>2)&1u;a.v=(i>>3)&1u;a.cf=(i>>4)&1u;
  ZTCpu b=a;b.user=&u;ref_row(&a);zt_automap_row_control(&b,0xe8ee);same(&a,&b,&t,&u);
  ref_lookup(&a);zt_automap_tile_class(&b,0xe238,0xe23e);same(&a,&b,&t,&u);
  ref_write(&a);zt_automap_tile_write(&b,0xe91e,0xe347);same(&a,&b,&t,&u);
  Trace v={0};ZTCpu c={0};c.ram=ram;c.rom=bzt;c.rom_len=(uint32_t)bn;c.io_write=io;c.user=&v;c.step_limit=64;c.d[2]=i;c.d[3]=i&15u;
  zt_automap_row_control(&c,0xf446);zt_automap_tile_class(&c,0xec66,0xec6c);zt_automap_tile_write(&c,0xf50a,0xe2ea);
  unsigned row=(i+128)&65535u;assert(!c.fault&&v.n==3&&v.addr[0]==0xc00004&&v.addr[1]==0xc00006&&v.addr[2]==0xc00000&&v.data[0]==(0x4000|(row&16383))&&v.data[1]==row/16384&&v.data[2]==0xe2ea+bzt[0xec6c+(i&15u)]);
 }
 unsigned long queued=0;
 for(unsigned k=0;k<2048;k++){
  memset(ram,0,65536);unsigned width=20+(k%31),height=29,base=k%19,x=random32()%(width-9),y=random32()%(height-9),scanner=k&1,heading=(k>>1)&7;
  putw(ram+0x5eb6,65535);putw(ram+0x3c7c,width);putw(ram+0x3c7e,height);putw(ram+0x3c7a,base);putw(ram+0xdf6,(x+5)*256+17);putw(ram+0xdf8,(y+5)*256+99);putw(ram+0x1098,scanner?6:65535);putw(ram+0xee0,heading);putl(ram+0x36,0xff0544);putl(ram+0x3e,0xff0044);putw(ram+0x42,1);
  for(unsigned j=0;j<8192;j++)ram[0x3d9eu+j]=(uint8_t)random32();
  static const unsigned props[]={0,1,40,41,42,43,44,100,101,105,107,108,133,134};
  for(unsigned j=0;j<sizeof props/sizeof *props;j++)ram[0xa4ea+j]=(uint8_t)props[j];
  for(unsigned j=0;j<width*height+base;j++)ram[0xb9fc+j]=(uint8_t)(random32()%(sizeof props/sizeof *props));
  Trace trace={0};ZTCpu c={0};c.ram=ram;c.rom=bzt;c.rom_len=(uint32_t)bn;c.step_limit=4096;c.io_write=io;c.user=&trace;BZTAutomapDraw out={0};uint32_t pc=0xf3dc;
  assert(!bzt_automap_draw_cold(&c,&pc,&out)&&pc==0xf520&&out.tiles==100&&trace.n==120);
  unsigned q=0;unsigned marker=getw(bzt+0xf532+2*heading);assert(out.marker_word==marker+5);
  for(unsigned r=0;r<10;r++){
   unsigned address=0xc89a+128*r,j=r*12;assert(trace.addr[j]==0xc00004&&trace.addr[j+1]==0xc00006&&trace.data[j]==(0x4000|(address&0x3fff))&&trace.data[j+1]==address/16384);
   for(unsigned col=0;col<10;col++){
    unsigned visidx=(x%2)+col,packed=ram[0x3d9eu+base/2+x/2+(y*width)/2+r*(width/2)+visidx/2];unsigned nibble=visidx%2?packed%16:packed/16;
    assert(trace.addr[j+2+col]==0xc00000&&trace.data[j+2+col]==0xe2ea+bzt[0xec6c+nibble]);
    unsigned prop=ram[0xa4ea+ram[0xb9fc+base+(y+r)*width+x+col]];
    if(prop==133||(scanner&&((prop>=41&&prop<=43)||(prop>=101&&prop<=107)))){
     const uint8_t*p=ram+0x44+8*q;assert(getw(p)==266+8*r&&getw(p+2)==1+q&&getw(p+4)==marker+(prop==133?10u:5u)&&getw(p+6)==234+8*col);q++;
    }
   }
  }
  assert(out.markers==q&&getw(ram+0x42)==1+q&&out.queue_end==0xff0044+8*q&&getl(ram+0x3e)==0xff0044&&ram[0x3d5c]==x%2);queued+=q;
  /* Rejection must not write to RAM or VDP. */
  putw(ram+0x5eb6,0);trace.n=0;pc=0xf3dc;assert(bzt_automap_draw_cold(&c,&pc,&out)==-2&&trace.n==0&&pc==0xf3dc);
  putw(ram+0x5eb6,65535);putw(ram+0x3c7c,0);assert(bzt_automap_draw_cold(&c,&pc,&out)==-2&&trace.n==0);
  putw(ram+0x3c7c,width);putl(ram+0x3e,0xff0546);assert(bzt_automap_draw_cold(&c,&pc,&out)==-2&&trace.n==0);
 }
 printf("PASS 65536 retail row/class/write state comparisons; 65536 relocated row/class/write cases; 2048 packed automap grids (204800 tile words, %lu sprite records); 6144 invalid-state checks\n",queued);free(ret);free(bzt);free(ram);return 0;
}
