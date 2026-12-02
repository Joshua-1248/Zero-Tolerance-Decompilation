#define _POSIX_C_SOURCE 200809L
#include "native_hud_hd_r274.h"
#include <assert.h>
#include <png.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
static uint32_t frame[320*224],out[1300*910];static unsigned char hits[1300*910];
static void put(void *ctx,unsigned x,unsigned y,uint32_t rgb){(void)ctx;assert(x<1300&&y<910);size_t i=y*1300+x;assert(!hits[i]++);out[i]=rgb;}
static void write_image(const char *path,unsigned w,unsigned h,uint32_t rgb){
    png_image im={.version=PNG_IMAGE_VERSION,.width=w,.height=h,.format=PNG_FORMAT_RGBA};uint8_t *p=malloc((size_t)w*h*4);assert(p);
    for(size_t i=0;i<(size_t)w*h;i++){p[i*4]=rgb>>16;p[i*4+1]=rgb>>8;p[i*4+2]=rgb;p[i*4+3]=255;}assert(png_image_write_to_file(&im,path,0,p,0,NULL));free(p);
}
int main(void){
    static unsigned char coverage[320*224];for(unsigned i=0;i<ZT_R274_COMPONENTS;i++){const ZTR274HudRegion *r=&zt_r274_regions[i];assert(r->w&&r->h&&r->x+r->w<=320&&r->y+r->h<=224);for(unsigned y=r->y;y<r->y+r->h;y++)for(unsigned x=r->x;x<r->x+r->w;x++)assert(!coverage[y*320+x]++);}
    char tmp[]="/tmp/zt_r274_XXXXXX";assert(mkdtemp(tmp));char pack[256],f[512];snprintf(pack,sizeof pack,"%s/hud",tmp);
    for(unsigned i=0;i<320*224;i++)frame[i]=0xff204060;
    assert(!zt_r274_hud_capture(pack,frame,32,40));assert(zt_r274_hud_capture(pack,frame,32,40));ZTR274Hud hud={0};assert(zt_r274_hud_load(&hud,pack));assert(!hud.loaded);
    snprintf(f,sizeof f,"%s/slot3_icon/replacement.png",pack);write_image(f,48*4,14*4,0xff00ff);
    snprintf(f,sizeof f,"%s/character_portrait/replacement.png",pack);write_image(f,1254,1254,0x00ff00);
    snprintf(f,sizeof f,"%s/slot3_icon/state01",pack);assert(!mkdir(f,0755));
    snprintf(f,sizeof f,"%s/slot3_icon/state01/reference.png",pack);write_image(f,48,14,0x123456);
    snprintf(f,sizeof f,"%s/slot3_icon/state01/replacement.png",pack);write_image(f,511,177,0xff0000);
    snprintf(f,sizeof f,"%s/frame_left_upper/replacement.png",pack);write_image(f,32*4,24*4,0x00ffff);
    snprintf(f,sizeof f,"%s/slot4_icon/replacement.png",pack);FILE *bad=fopen(f,"wb");assert(bad);fputs("not a PNG",bad);fclose(bad);
    assert(!zt_r274_hud_load(&hud,pack));assert(hud.loaded==4);
    size_t n=zt_r274_hud_draw(&hud,frame,32,40,0,0,1280,896,put,NULL);assert(n==(48*14+48*64+32*24)*16);assert(out[64*1300+544]==0xff00ff&&out[528*1300+784]==0x00ff00);assert(!hits[0]);
    frame[16*320+136]=0xff123456;memset(hits,0,sizeof hits);n=zt_r274_hud_draw(&hud,frame,32,40,0,0,1280,896,put,NULL);assert(n==(48*64+32*24)*16);assert(!hits[64*1300+544]);
    for(unsigned y=16;y<30;y++)for(unsigned x=136;x<184;x++)frame[y*320+x]=0xff123456;
    memset(hits,0,sizeof hits);n=zt_r274_hud_draw(&hud,frame,32,40,0,0,1280,896,put,NULL);assert(out[64*1300+544]==0xff0000&&n==(48*14+48*64+32*24)*16);
    memset(hits,0,sizeof hits);n=zt_r274_hud_draw(&hud,frame,0,40,3,5,1277,895,put,NULL);assert(n>0&&!hits[165*1300+3]);
    assert(!zt_r274_hud_draw(&hud,frame,65,40,0,0,1280,896,put,NULL));zt_r274_hud_free(&hud);assert(!hud.loaded);
    /* Test-owned temp directory only. */
    char cmd[512];snprintf(cmd,sizeof cmd,"rm -rf -- %s",tmp);assert(!system(cmd));puts("PASS R274 40 non-overlapping components, independent arbitrary-size PNGs, alternate states, atomic mismatch fallback, malformed sibling, native world mask, capture safety, odd sizes");return 0;
}
