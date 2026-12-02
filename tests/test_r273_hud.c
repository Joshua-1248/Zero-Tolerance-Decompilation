#define _POSIX_C_SOURCE 200809L
#include "native_hud_hd_r273.h"
#include "native_enhancements_r160.h"
#include <assert.h>
#include <png.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
static uint32_t frame[320*224],saved[320*224],out[1300*910];
static unsigned hits[1300*910];
static void put(void *ctx,unsigned x,unsigned y,uint32_t rgb){(void)ctx;assert(x<1300&&y<910);size_t i=y*1300+x;assert(!hits[i]++);out[i]=rgb;}
int main(void){
    char tmp[]="/tmp/zt_r273_XXXXXX";assert(mkdtemp(tmp));char pack[256],f[256];snprintf(pack,sizeof pack,"%s/hud",tmp);
    for(unsigned i=0;i<320*224;i++)frame[i]=0xff204060;
    memcpy(saved,frame,sizeof frame);
    assert(!zt_r273_hud_capture(pack,frame,32,56));assert(zt_r273_hud_capture(pack,frame,32,56));
    ZTR273Hud unedited={0};assert(!zt_r273_hud_load(&unedited,pack));
    assert(!zt_r273_hud_draw(&unedited,frame,32,56,0,0,1280,896,put,NULL));zt_r273_hud_free(&unedited);
    snprintf(f,sizeof f,"%s/hud/replacement.png",tmp);
    png_image im={0};im.version=PNG_IMAGE_VERSION;assert(png_image_begin_read_from_file(&im,f));im.format=PNG_FORMAT_RGBA;
    assert(im.width==1280&&im.height==896);uint8_t *art=malloc(PNG_IMAGE_SIZE(im));assert(art);assert(png_image_finish_read(&im,NULL,art,0,NULL));png_image_free(&im);
    /* Three native cells: mixed alpha and true subpixel artwork; dynamic mismatch;
       transparent world pixel deliberately painted, but must never leak. */
    memset(art,0,1280*896*4u);
    for(unsigned y=0;y<32;y++)for(unsigned x=0;x<64;x++){
        uint8_t *p=art+4u*(y*1280+x);p[0]=x&1?255:0;p[1]=32;p[2]=80;p[3]=x&1?255:128;
    }
    for(unsigned y=224;y<256;y++)for(unsigned x=128;x<160;x++)memset(art+4u*(y*1280+x),255,4);
    im=(png_image){.version=PNG_IMAGE_VERSION,.width=1280,.height=896,.format=PNG_FORMAT_RGBA};assert(png_image_write_to_file(&im,f,0,art,0,NULL));free(art);
    ZTR273Hud hud={0};assert(!zt_r273_hud_load(&hud,pack));assert(hud.scale==4);
    frame[8]=0xff123456; /* invalidate entire second cell */
    size_t count=zt_r273_hud_draw(&hud,frame,32,56,10,7,1280,896,put,NULL);
    assert(count==1024);assert(out[7*1300+10]==0x102f58u||out[7*1300+10]==0x103058u);assert(out[7*1300+11]==0xff2050u);assert(!hits[7*1300+42]);assert(!hits[(7+224)*1300+10+128]);
    frame[8]=saved[8];assert(!memcmp(frame,saved,sizeof frame));
    memset(hits,0,sizeof hits);count=zt_r273_hud_draw(&hud,frame,32,56,9,5,1277,895,put,NULL);assert(count>0&&count<=2048);assert(!hits[0]);
    assert(!zt_r273_hud_draw(&hud,frame,65,56,0,0,1280,896,put,NULL));
    assert(!zt_r273_hud_draw(&hud,frame,32,56,0,0,0,896,put,NULL));
    FILE *bad=fopen(f,"wb");assert(bad);fputs("bad png",bad);fclose(bad);assert(zt_r273_hud_load(&hud,pack));assert(!hud.art);
    unlink(f);snprintf(f,sizeof f,"%s/hud/reference.png",tmp);unlink(f);rmdir(pack);
    ZTR160Enhancements e;zt_r160_enhancements_defaults(&e);assert(!e.high_resolution_hud);e.high_resolution_hud=1;
    snprintf(f,sizeof f,"%s/config",tmp);assert(!zt_r160_enhancements_save(&e,f));zt_r160_enhancements_defaults(&e);assert(!zt_r160_enhancements_load(&e,f));assert(e.high_resolution_hud);unlink(f);rmdir(tmp);
    puts("PASS R273 PNG dimensions, native matching, dynamic fallback, world mask, alpha, subpixel colors, odd sizing, invalid file, config, capture safety");
}
