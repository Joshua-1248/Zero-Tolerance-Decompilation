/* Private ROM reference preview. Never ships ROM bytes or snapshots.
 * Usage: test_r162_rom_scene ROM LIVE_RAM OUT.ppm width height */
#include "native_highres_world_r162.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint16_t be16(const uint8_t *p,unsigned i){return (uint16_t)((p[i]<<8)|p[i+1u]);}
static size_t read_file(const char *path,void *dst,size_t cap){
    FILE *f=fopen(path,"rb");size_t n;if(!f)return 0;n=fread(dst,1,cap,f);fclose(f);return n;
}
int main(int argc,char **argv){
    uint8_t *rom,*ram,cram[128];uint32_t *rgb;ZTR162WorldScene scene;ZTR162WorldStats stats;
    unsigned width,height;FILE *out;int r;
    if(argc!=6){fprintf(stderr,"Usage: %s ROM LIVE_RAM OUT.ppm width height\n",argv[0]);return 2;}
    width=(unsigned)atoi(argv[4]);height=(unsigned)atoi(argv[5]);
    if(width<16||width>4096||height<16||height>4096)return 2;
    rom=malloc(2097152u);ram=malloc(65536u);rgb=malloc((size_t)width*height*sizeof(*rgb));
    if(!rom||!ram||!rgb){fprintf(stderr,"allocation failed\n");return 2;}
    if(read_file(argv[1],rom,2097152u)!=2097152u||read_file(argv[2],ram,65536u)!=65536u){
        fprintf(stderr,"reference ROM/RAM size mismatch\n");return 2;}
    /* Diagnostic only: no VDP capture is available in the plain RAM dump.
     * Use a monotone blue-green palette, NOT a claim of original CRAM.
     * Live integration must supply g->vdp.cram instead. */
    for(unsigned i=0;i<64;i++){
        uint16_t v=(uint16_t)(((i&7u)<<1u)|(((i>>1u)&7u)<<5u)|(((i>>2u)&7u)<<9u));
        cram[i*2u]=(uint8_t)(v>>8u);cram[i*2u+1u]=(uint8_t)v;
    }
    scene=(ZTR162WorldScene){ram,65536u,rom,2097152u,cram,sizeof cram,
            be16(ram,0xdecu),be16(ram,0xdeeu),(int16_t)be16(ram,0xe00u),
            (int16_t)be16(ram,0xe02u),(int16_t)be16(ram,0xe1au)};
    r=zt_r162_world_render(&scene,rgb,(size_t)width*height,width,width,height,&stats);
    if(r){fprintf(stderr,"render error %d\n",r);return 1;}
    out=fopen(argv[3],"wb");if(!out)return 2;
    fprintf(out,"P6\n%u %u\n255\n",width,height);
    for(size_t i=0;i<(size_t)width*height;i++){
        uint32_t v=rgb[i];uint8_t c[3]={(uint8_t)(v>>16),(uint8_t)(v>>8),(uint8_t)v};
        /* No wall means sky/floor transparency; dark grey diagnostic. */
        if(!(v&0xff000000u))c[0]=c[1]=c[2]=30;
        fwrite(c,1,3,out);
    }
    fclose(out);
    printf("R162 private scene rays=%u hits=%u diagonal=%u opaque_texels=%u transparent=%u\n",
           stats.rays,stats.wall_hits,stats.diagonal_hits,stats.drawn_pixels,stats.transparent_texels);
    free(rom);free(ram);free(rgb);return 0;
}
