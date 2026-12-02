#include "native_hud_assets_r275.h"
#include "native_quick_kick_r291.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152],cram[128];
static ZTR275Hud pack;
static uint8_t foreground[256*80];
static size_t protected_count,visible_count;
static uint32_t frame[1000*700];
static unsigned W=997,H=691;
static void pixel(void *ctx,unsigned x,unsigned y,uint32_t rgb){(void)ctx;assert(x<W&&y<H);frame[y*W+x]=rgb;}
static unsigned color(unsigned c){return (((c>>1)&7)*255/7)<<16|(((c>>5)&7)*255/7)<<8|(((c>>9)&7)*255/7);}
static void make_ref(ZTR282WeaponAsset *s){
 unsigned w=s->tw*8,h=s->th*8;s->image.w=w;s->image.h=h;s->image.art_w=1254;s->image.art_h=257;
 s->image.ref=calloc(w*h,4);s->image.art=malloc(1254*257*4);assert(s->image.ref&&s->image.art);
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
 unsigned at=s->bank+(s->tile+x/8*s->th+y/8)*32+y%8*4+x%8/2;
 unsigned ci=(rom[at]>>((x&1)?0:4))&15;unsigned col=color(zt_r292_be16(cram+s->palette*32+ci*2));
 uint8_t *p=s->image.ref+4*(y*w+x);p[0]=col>>16;p[1]=col>>8;p[2]=col;p[3]=ci?255:0;
 }
 for(unsigned y=0;y<257;y++)for(unsigned x=0;x<1254;x++){
 uint8_t *p=s->image.art+4*(y*1254+x);p[0]=x%251;p[1]=y%251;p[2]=0xb7;p[3]=255;
 }
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);
 for(unsigned i=0;i<64;i++){unsigned v=((i%8)<<1)|(((i/8)%8)<<5)|(((i+3)%8)<<9);cram[i*2]=v>>8;cram[i*2+1]=v;}
 pack.full_weapon_count=2;pack.full_weapons[0]=(ZTR282WeaponAsset){.bank=0x16c038,.tile=0,.tw=4,.th=4,.palette=1};pack.full_weapons[1]=(ZTR282WeaponAsset){.bank=0x16c038,.tile=16,.tw=4,.th=1,.palette=1};
 for(unsigned i=0;i<2;i++)make_ref(&pack.full_weapons[i]);
 size_t total=0;
 for(unsigned mask=0;mask<3;mask++)for(unsigned phase=2;phase<=4;phase++)for(unsigned mode=0;mode<3;mode++){
 for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++)foreground[y*256+x]=(uint8_t)(mask==2||(mask==1&&x>=124&&x<136&&y>=48));
 const uint8_t *d=rom+0x121b2+(phase-2)*8;unsigned sx=(zt_r292_be16(d+6)&511)-128,sy=(zt_r292_be16(d)&511)-128,sz=zt_r292_be16(d+2),attr=zt_r292_be16(d+4),rw=8*(((sz>>10)&3)+1),rh=8*(((sz>>8)&3)+1);
 unsigned source_x=sx; sx=32+(256-rw)/2; assert(sx+rw/2==160);
 ZTR282WeaponAsset *s=&pack.full_weapons[phase==3?0:1];
 unsigned off=0;while(!s->image.ref[off+3])off+=4;
 if(mode==2){s->image.ref[off]^=1;}
 for(unsigned i=0;i<W*H;i++)frame[i]=0xdeadbeef;
 size_t n=zt_r297_kick_draw(mode?&pack:NULL,rom,sizeof rom,cram,foreground,phase,32,40,0,0,W,H,pixel,NULL),expect=0;
 for(unsigned y=0;y<H;y++)for(unsigned x=0;x<W;x++){
 unsigned nx=(unsigned)((uint64_t)x*320/W),ny=(unsigned)((uint64_t)y*224/H);uint32_t c=0;
 if(nx>=sx&&nx<sx+rw&&ny>=40&&ny<120){c=zt_r292_boot_at(rom,sizeof rom,cram,phase,source_x+nx-sx,ny);if(c&&foreground[(ny-40)*256+nx-32]){protected_count++;c=0;}else if(c)visible_count++;}
 if(!c){assert(frame[y*W+x]==0xdeadbeef);continue;}
 if(mode!=1){assert(frame[y*W+x]==(c&0xffffff));continue;}
 unsigned ax=(unsigned)(((uint64_t)x*320-(uint64_t)sx*W)*1254/((uint64_t)W*rw)),ay=(unsigned)(((uint64_t)y*224-(uint64_t)sy*H)*257/((uint64_t)H*rh));
 if(attr&0x800)ax=1253-ax;
 if(attr&0x1000)ay=256-ay;
 assert(frame[y*W+x]==((ax%251)<<16|((ay%251)<<8)|0xb7));expect++;
 }
 assert(n==expect);total+=n;if(mode==2)s->image.ref[off]^=1;
 }
 assert(total>0&&protected_count&&visible_count);zt_r275_hud_free(&pack);printf("PASS centered three-stage kick: %zu HD samples, %zu protected foreground samples, %zu visible native/HD samples, native/invalid-reference fallback, clipping\n",total,protected_count,visible_count);return 0;}
