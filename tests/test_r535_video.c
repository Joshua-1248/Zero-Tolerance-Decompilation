#include "native_shared_video_transfer_r535.h"
#include "../verification/r535/retail_video_reference.inc"
#include "../verification/r535/retail_palette_reference.inc"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {unsigned count; uint32_t address[80],value[80],size[80];} Log;
static void log_write(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){Log*l=c->user;assert(l->count<80);unsigned i=l->count++;l->address[i]=a;l->value[i]=v;l->size[i]=n;}
static uint32_t rng=0x535535u;
static uint32_t random_word(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void fresh(ZTCpu*c,uint8_t*ram,Log*l){memset(c,0,sizeof *c);memset(l,0,sizeof *l);c->ram=ram;c->a[6]=0xff8000;c->a[7]=0xfffff0;c->a[0]=0xc00004;c->a[4]=0xc00000;c->step_limit=8192;c->io_write=log_write;c->user=l;for(unsigned i=0;i<8;i++)c->d[i]=random_word();SR_SET(c,random_word());}
static void equal(ZTCpu*a,ZTCpu*b,Log*l,Log*r){assert(!a->fault&&!b->fault);assert(!memcmp(a->ram,b->ram,65536));assert(!memcmp(l,r,sizeof *l));assert(!memcmp(a->d,b->d,sizeof a->d));assert(!memcmp(a->a,b->a,sizeof a->a));assert(SR_GET(a)==SR_GET(b));assert(a->steps==b->steps&&a->cycles==b->cycles&&a->last_pc==b->last_pc);}
static uint8_t *load(const char*path,size_t*n){FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));long size=ftell(f);assert(size>0&&!fseek(f,0,SEEK_SET));*n=(size_t)size;uint8_t*b=malloc(*n);assert(b&&fread(b,1,*n,f)==*n);fclose(f);return b;}
int main(int argc,char**argv){assert(argc==3);size_t nr,nb;uint8_t*rr=load(argv[1],&nr),*rb=load(argv[2],&nb);assert(nr==2097152&&nb==3145728);assert(!memcmp(rr+0x1402,rb+0x13a0,32));assert(!memcmp(rr+0x1a0c,rb+0x1a50,40));assert(!memcmp(rr+0x1a34,rb+0x1a78,12));assert(!memcmp(rr+0xc5bb6,rb+0x7a79a,62));
 uint8_t*a=malloc(65536),*b=malloc(65536);assert(a&&b);memset(a,0,65536);Log l,r;ZTCpu x,y;
 for(unsigned i=0;i<4096;i++){
  for(unsigned j=0;j<128;j++){a[0x6f6+j]=(uint8_t)random_word();}memcpy(b,a,65536);fresh(&x,a,&l);y=x;y.ram=b;y.user=&r;memset(&r,0,sizeof r);ref_clear(&x);zt_video_clear_request(&y,0x1402);equal(&x,&y,&l,&r);
  fresh(&x,a,&l);y=x;y.ram=b;y.user=&r;memset(&r,0,sizeof r);ref_scroll(&x,0x1a0c);zt_video_clear_scroll(&y,0x1a12);equal(&x,&y,&l,&r);
  fresh(&x,a,&l);y=x;y.ram=b;y.user=&r;memset(&r,0,sizeof r);ref_upload(&x);zt_video_palette_upload(&y,0x1c82,-30986);equal(&x,&y,&l,&r);
  fresh(&x,a,&l);x.rom=rr;x.rom_len=(uint32_t)nr;x.d[7]=(x.d[7]&0xffff0000u)|63;WR32(&x,0xff07f8,0x20f2);WR16(&x,0xff07f6,i%21);WR8(&x,0xff07fc,i%3);WR8(&x,0xff07fd,i&2);for(unsigned j=0;j<64;j++)WR16(&x,0xff06f6+2*j,(i&4)?(RD16(&x,0x20f2+2*j)&0xeee):(random_word()&0xeee));memcpy(b,a,65536);y=x;y.ram=b;y.user=&r;memset(&r,0,sizeof r);ref_palette_step(&x);zt_video_palette_step(&y,0x1cc04,0);equal(&x,&y,&l,&r);
  /* Actual BZT RAM layout with all inputs relocated by two. Same
   * algorithm on a different cartridge source; normalize PC and A0. */
  fresh(&x,a,&l);x.rom=rb;x.rom_len=(uint32_t)nb;x.d[7]=(x.d[7]&0xffff0000u)|63;WR32(&x,0xff07f8,0x97ba0);WR16(&x,0xff07f6,i%21);WR8(&x,0xff07fc,i%3);WR8(&x,0xff07fd,i&2);for(unsigned j=0;j<64;j++)WR16(&x,0xff06f6+2*j,(i&4)?(RD16(&x,0x97ba0+2*j)&0xeee):(random_word()&0xeee));memcpy(b,a,65536);memmove(b+0x6f8,b+0x6f6,0x108);y=x;y.ram=b;y.user=&r;memset(&r,0,sizeof r);ref_palette_step(&x);zt_video_palette_step(&y,0x22628,2);assert(!x.fault&&!y.fault);assert(!memcmp(a+0x6f6,b+0x6f8,0x108));assert(!memcmp(x.d,y.d,sizeof x.d));if(x.a[0]>=0xff06f6&&x.a[0]<=0xff0776)assert(y.a[0]==x.a[0]+2);else assert(y.a[0]==x.a[0]);assert(x.a[1]==y.a[1]&&x.a[7]==y.a[7]&&SR_GET(&x)==SR_GET(&y)&&x.steps==y.steps&&x.cycles==y.cycles&&y.last_pc-x.last_pc==0x5a24);
 }
 for(unsigned game=0;game<2;game++)for(unsigned half=0;half<2;half++)for(unsigned split=0;split<8;split++){
  const uint8_t*rom=game?rb:rr;unsigned pc=game?(half?0xb94:0xb0e):(half?0xb74:0xaee);unsigned source=(game?0xff624a:0xff3926)+5120*half;fresh(&x,a,&l);zt_video_raster_dma_commands(&x,pc,source,half,0,split);zt_video_raster_dma_commands(&x,pc,source,half,split,7);assert(!x.fault&&l.count==7&&x.steps==7&&x.cycles==84);for(unsigned j=0;j<7;j++){assert(rom[pc+4*j]==0x30&&rom[pc+4*j+1]==0xbc);assert(l.address[j]==0xc00004&&l.size[j]==2&&l.value[j]==(unsigned)(rom[pc+4*j+2]*256+rom[pc+4*j+3]));}
 }
 puts("PASS 4096 CRAM clears, 4096 scroll clears, 4096 palette uploads, 4096 retail palette-state comparisons, 4096 relocated BZT palette-state comparisons, 32 split DMA command sequences verified against genuine ROM words");free(a);free(b);free(rr);free(rb);return 0;
}
