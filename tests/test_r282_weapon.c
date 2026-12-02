#include "native_hud_assets_r275.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned char rom[2097152], layer[256*88*4], owners[256*88];
static uint32_t frame[320*224];static uint16_t raster_owner[320*224];
static ZTR275Hud hud;static ZTNativeMenuVDP v;static ZTR282WeaponRecord records[80];
static const ZTR282WeaponAsset *by_index[80];static const ZTR282WeaponRecord *rec_index[80];
static unsigned hits,mirrored,nonuniform;static const unsigned width=1366,height=901;
static unsigned ceil_at(unsigned x,unsigned w,unsigned n){return (unsigned)(((uint64_t)x*w+n-1)/n);}
static void wr(unsigned addr,unsigned a){v.vram[addr]=(uint8_t)(a>>8);v.vram[addr+1]=(uint8_t)a;}
static void get(FILE*f,void *p,size_t n){assert(fread(p,1,n,f)==n);}
static unsigned rgb(const unsigned char *p){return ((unsigned)p[0]<<16)|((unsigned)p[1]<<8)|p[2];}
static void pixel(void *unused,unsigned x,unsigned y,uint32_t c){
 (void)unused;assert(x>=7&&y>=9);x-=7;y-=9;unsigned nx=x*320/width,ny=y*224/height;
 assert(nx>=32&&nx<288&&ny>=40&&ny<128);unsigned idx=owners[(ny-40)*256+nx-32];assert(idx<80&&rec_index[idx]&&by_index[idx]);assert(raster_owner[ny*320+nx]==UINT16_MAX);
 const ZTR282WeaponRecord *r=rec_index[idx];const ZTR275Image *a=&by_index[idx]->image;
 unsigned sx=(unsigned)(((int64_t)x*320-(int64_t)r->x*width)*a->art_w/((uint64_t)width*a->w));
 unsigned sy=(unsigned)(((int64_t)y*224-(int64_t)r->y*height)*a->art_h/((uint64_t)height*a->h));
 assert(sx<a->art_w&&sy<a->art_h);
 if(r->attr&0x800){sx=a->art_w-1-sx;mirrored++;}if(r->attr&0x1000)sy=a->art_h-1-sy;
 assert(c==rgb(a->art+4*((size_t)sy*a->art_w+sx)));if(c!=0xff00ff)nonuniform++;hits++;
}
static size_t draw(void){hits=0;size_t n=zt_r282_weapon_draw(&hud,rom,sizeof rom,&v,layer,owners,frame,raster_owner,7,9,width,height,pixel,NULL);assert(n==hits);return n;}
static void index_records(unsigned n){memset(by_index,0,sizeof by_index);memset(rec_index,0,sizeof rec_index);
 for(unsigned i=0;i<n;i++){
  const ZTR282WeaponRecord *r=&records[i];assert(r->index<80);rec_index[r->index]=r;
  for(unsigned j=0;j<hud.full_weapon_count;j++){
   const ZTR282WeaponAsset *a=&hud.full_weapons[j];if(a->tile==r->tile&&a->tw==r->tw&&a->th==r->th&&a->palette==((r->attr>>13)&3)&&!memcmp(v.vram+0xa000,rom+a->bank,672)){by_index[r->index]=a;break;}
  }assert(by_index[r->index]);
 }
}
static size_t expected(void){size_t total=0;for(unsigned y=40;y<128;y++)for(unsigned x=32;x<288;x++){
 unsigned idx=owners[(y-40)*256+x-32];if(idx>=80||!by_index[idx]||raster_owner[y*320+x]!=UINT16_MAX)continue;
 assert(layer[4*((y-40)*256+x-32)+3]==255);total+=(ceil_at(x+1,width,320)-ceil_at(x,width,320))*(ceil_at(y+1,height,224)-ceil_at(y,height,224));
 }
 return total;}
int main(int argc,char **argv){assert(argc==4||(argc==5&&!strcmp(argv[4],"--sustained")));FILE*f=fopen(argv[1],"rb");assert(f);get(f,rom,sizeof rom);fclose(f);assert(!zt_r275_hud_load(&hud,argv[2]));assert(hud.full_weapon_count==19&&hud.weapon_count==0);
 unsigned states[]={0,2,4,7,8,10,11,12,13,14},counts[]={380,200,50,200,200,200,200,200,54,200};unsigned samples=0,blank=0,active=0;if(argc==5){counts[2]=200;counts[8]=200;}size_t total=0;char path[1024];
 for(unsigned k=0;k<10;k++)for(unsigned i=0;i<counts[k];i++){
  unsigned n;snprintf(path,sizeof path,"%s/state%02u_%03u.bin",argv[3],states[k],i);f=fopen(path,"rb");assert(f);get(f,&n,4);assert(n<=80);get(f,records,n*sizeof records[0]);memset(&v,0,sizeof v);v.reg[1]=0x40;v.reg[12]=1;v.reg[5]=0x5c;get(f,v.vram+0xa000,672);get(f,v.cram,128);get(f,layer,sizeof layer);get(f,owners,sizeof owners);assert(fgetc(f)==EOF);fclose(f);
  if(n&&records[0].index!=0)wr(0xb802,records[0].index);
  for(unsigned j=0;j<n;j++){const ZTR282WeaponRecord *r=&records[j];unsigned at=0xb800+r->index*8;wr(at,(unsigned)(r->y+128)&1023);wr(at+2,((r->tw-1)<<10)|((r->th-1)<<8)|(j+1<n?records[j+1].index:0));wr(at+4,r->attr);wr(at+6,(unsigned)(r->x+128)&511);}
  if(!i){ZTNativeMenuVDP real;uint8_t check[sizeof layer],check_owner[sizeof owners];ZTR282WeaponRecord rec[80];snprintf(path,sizeof path,"%s/state%02u.vdp",argv[3],states[k]);f=fopen(path,"rb");assert(f);get(f,&real,sizeof real);fclose(f);assert(zt_r282_weapon_records(&real,rec)==n&&!memcmp(rec,records,n*sizeof rec[0]));assert(!zt_r282_weapon_layer(&real,check,check_owner)&&!memcmp(check,layer,sizeof layer)&&!memcmp(check_owner,owners,sizeof owners));assert(!zt_r279_weapon_layer(&real,check)&&!memcmp(check,layer,sizeof layer));v=real;}
  for(unsigned p=0;p<320*224;p++){frame[p]=0xff123456;raster_owner[p]=UINT16_MAX;}
  for(unsigned y=40;y<128;y++)for(unsigned x=32;x<288;x++){const unsigned char *p=layer+4*((y-40)*256+x-32);if(p[3])frame[y*320+x]=0xff000000u|rgb(p);}
  if(!i)assert(!zt_native_menu_vdp_frame(&v,frame,320,320,224));
  index_records(n);size_t exp=expected(),got=draw();assert(got==exp);total+=got;samples++;if(got)active++;else blank++;
  if(k==4&&i==0){unsigned p=0;for(unsigned y=40;y<128&&!p;y++)for(unsigned x=32;x<288;x++){unsigned id=owners[(y-40)*256+x-32];if(id<80&&by_index[id]){p=y*320+x;break;}}assert(p);raster_owner[p]=0;assert(draw()==expected()&&hits<got);raster_owner[p]=UINT16_MAX;frame[p]^=1;assert(draw()<got);frame[p]^=1;v.vram[0xa000]^=1;assert(!draw());v.vram[0xa000]^=1;}
 }
 assert(mirrored&&nonuniform);zt_r275_hud_free(&hud);assert(!hud.full_weapon_count);printf("PASS R282 %u retail snapshots, %u with replacement writes, %u blank/clipped, %zu exact host pixels, %u mirrored writes, %u nonuniform writes\n",samples,active,blank,total,mirrored,nonuniform);return 0;
}
