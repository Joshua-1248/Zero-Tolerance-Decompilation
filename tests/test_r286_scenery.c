#include "native_world_hd_r281.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <png.h>
#include <sys/stat.h>
static ZTNativeMenuVDP v;
static ZTR284Walls pack,plain;
static uint32_t raw[320*224],coord[320*224],color[320*224],map[512*256],out[768*240];
static uint8_t holes[768*240],ref[512*256*4],art[173*89*4];
static void word(unsigned a,unsigned b){v.vram[a]=b>>8;v.vram[a+1]=b;}
static void png(const char *path,unsigned w,unsigned h,const uint8_t *p){png_image im={.version=PNG_IMAGE_VERSION,.width=w,.height=h,.format=PNG_FORMAT_RGBA};assert(png_image_write_to_file(&im,path,0,p,0,NULL));}
int main(int argc,char **argv){assert(argc==2);char path[4096];
    v.reg[1]=64;v.reg[12]=1;v.reg[16]=1;v.reg[2]=0x30;v.reg[4]=7;v.reg[5]=0x6e;v.reg[13]=0x3e;
    v.cram[3]=14;v.cram[5]=14; /* same RGB for distinct planes */
    memset(v.vram+400*32,0x11,32);memset(v.vram+401*32,0x22,32);
    for(unsigned i=0;i<64*32;i++)word(0xc000+2*i,i%2?400:0);
    word(0xe000+2*(5*64+4),401); /* opaque B, same color as sky */
    unsigned mw,mh;uint64_t id=zt_r286_scenery_identity(&v,&mw,&mh),key=zt_r286_scenery_scroll_key(&v,id);assert(id&&mw==512&&mh==256);
    assert(!zt_r286_scenery_map(&v,map,512*256));
    for(unsigned i=0;i<512*256;i++){ref[4*i]=map[i]>>16;ref[4*i+1]=map[i]>>8;ref[4*i+2]=map[i];ref[4*i+3]=map[i]>>24;}
    snprintf(path,sizeof path,"%s/reference",argv[1]);mkdir(path,0700);snprintf(path,sizeof path,"%s/reference/scenery_%016llx.png",argv[1],(unsigned long long)id);png(path,512,256,ref);
    snprintf(path,sizeof path,"%s/scenery_%016llx.png",argv[1],(unsigned long long)id);png(path,512,256,ref);assert(!zt_r286_scenery_load(&plain,argv[1])&&!plain.count);
    for(unsigned i=0;i<173*89;i++){art[4*i]=0;art[4*i+1]=200;art[4*i+2]=90;art[4*i+3]=255;}
    png(path,173,89,art);assert(!zt_r286_scenery_load(&pack,argv[1])&&pack.count==1);
    unsigned long long total=0;
    for(unsigned phase=0;phase<4;phase++){
        word(0xf800,phase==1?7:phase==2?0xfff1:phase==3?511:0);v.vsram[1]=phase*7;
        assert(zt_r286_scenery_identity(&v,&mw,&mh)==id);if(phase)assert(zt_r286_scenery_scroll_key(&v,id)!=key);
        assert(!zt_native_menu_vdp_frame(&v,raw,320,320,224));assert(!zt_r286_scenery_visible(&v,coord,color,320,224));
        assert(coord[40*320+32]==UINT32_MAX);
        for(unsigned i=0;i<320*224;i++)if(coord[i]!=UINT32_MAX){assert(raw[i]==color[i]);unsigned c=coord[i];assert(c<mw*mh&&(!map[c]||map[c]==raw[i]));}
        for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++){unsigned i=y*768+x;out[i]=raw[(40+y/3)*320+32+x/3]&0xffffff;holes[i]=(i%17!=0);}
        unsigned n=zt_r286_scenery_draw(&pack,&v,id,raw,raw,holes,960,672,32,40,out,768*240,768),count=0;
        for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++){unsigned i=y*768+x,j=(40+y/3)*320+32+x/3;uint32_t old=raw[j]&0xffffff;if(out[i]!=old){assert(holes[i]&&coord[j]!=UINT32_MAX&&out[i]==0xc85a);count++;}else if(holes[i]&&coord[j]!=UINT32_MAX)assert(0);}
        assert(count==n&&n>100000);total+=n;
    }
    v.reg[1]=0;assert(!zt_r286_scenery_identity(&v,&mw,&mh));assert(!zt_r286_scenery_draw(&pack,&v,id,raw,raw,holes,960,672,32,40,out,768*240,768));
    zt_r284_wall_free(&pack);zt_r284_wall_free(&plain);printf("PASS R286 four scroll phases; %llu replacement writes; equal-color foreground, opaque overlay and blanking protected; unedited pack skipped\n",total);return 0;}
