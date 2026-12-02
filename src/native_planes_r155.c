#include "native_planes_r155.h"
#include <stdint.h>

static const uint8_t bayer4[4][4] = {
    { 0u, 8u, 2u,10u },
    {12u, 4u,14u, 6u },
    { 3u,11u, 1u, 9u },
    {15u, 7u,13u, 5u }
};

int zt_r155_original_fallback(const uint8_t *rom,size_t rom_len,
                              unsigned row,unsigned half,uint8_t *out){
    uint8_t pair;
    if(!rom || !out || row>=ZT_R155_FALLBACK_BYTES || half>1u ||
       rom_len<ZT_R155_FALLBACK_ROM+ZT_R155_FALLBACK_BYTES)return -1;
    pair=rom[ZT_R155_FALLBACK_ROM+row];
    *out=(uint8_t)((half!=0u)?(pair&15u):(pair>>4u));
    return 0;
}

/* Limit the screen's planes to the recovered scene's 16-color budget.
 * The progression and Bayer mask are R155 provisional -- the original
 * $D0C4..$D73E raster is not fully connected to the PC frame loop. */
static uint8_t band(unsigned y,unsigned x,uint8_t fallback){
    unsigned delta,span,progress;
    uint8_t low,high;
    unsigned threshold=bayer4[y&3u][x&3u];
    if(y<40u){
        delta=40u-y;
        if(delta<4u){ low=0u;high=fallback;span=4u;progress=delta; }
        else if(delta<16u){low=fallback;high=2u;span=12u;progress=delta-4u;}
        else if(delta<28u){low=2u;high=3u;span=12u;progress=delta-16u;}
        else {low=3u;high=4u;span=12u;progress=delta-28u;}
    }else{
        delta=y-40u;
        if(delta<4u){low=0u;high=8u;span=4u;progress=delta;}
        else if(delta<16u){low=8u;high=9u;span=12u;progress=delta-4u;}
        else if(delta<32u){low=9u;high=11u;span=16u;progress=delta-16u;}
        else {return 11u;}
    }
    /* Integer-only interpolation over a 4x4 ordered palette-index dither. */
    return (progress*16u > threshold*span)?high:low;
}

int zt_r155_plane_index(const uint8_t *rom,size_t rom_len,
                         unsigned x,unsigned y,uint8_t *index){
    uint8_t fallback;
    if(!index||x>=ZT_R155_RASTER_WIDTH||y>=ZT_R155_RASTER_HEIGHT||
       zt_r155_original_fallback(rom,rom_len,0u,0u,&fallback))return -1;
    *index=band(y,x,fallback);
    return 0;
}

int zt_r155_render_planes(const uint8_t *rom,size_t rom_len,
                           const uint32_t palette[16],uint32_t *pixels,
                           size_t capacity,unsigned width,unsigned height){
    uint8_t fallback;
    if(!palette||!pixels||!width||!height||width>4096u||height>4096u||
       (size_t)width>SIZE_MAX/(size_t)height ||
       capacity<(size_t)width*(size_t)height ||
       zt_r155_original_fallback(rom,rom_len,0u,0u,&fallback))return -1;
    for(unsigned y=0;y<height;y++){
        unsigned ly=(unsigned)(((uint64_t)y*ZT_R155_RASTER_HEIGHT)/height);
        for(unsigned x=0;x<width;x++){
            unsigned lx=(unsigned)(((uint64_t)x*ZT_R155_RASTER_WIDTH)/width);
            pixels[(size_t)y*width+x]=palette[band(ly,lx,fallback)];
        }
    }
    return 0;
}
