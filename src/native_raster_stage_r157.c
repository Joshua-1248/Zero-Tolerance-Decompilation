#include "native_raster_stage_r157.h"
#include <stdint.h>

size_t zt_r157_raster_offset(unsigned x,unsigned y){
    if(x>=ZT_R157_WIDTH || y>=ZT_R157_HEIGHT)return SIZE_MAX;
    /* $FF3926 + 80*(x&~3) + (x&3) + 4*y is the R59 address mapping. */
    return (size_t)80u*(size_t)(x&~3u)+(x&3u)+4u*(size_t)y;
}
int zt_r157_stage_set(uint8_t *stage,size_t length,
                      unsigned x,unsigned y,uint8_t index){
    size_t at=zt_r157_raster_offset(x,y);
    if(!stage||length<ZT_R157_BYTES||at>=ZT_R157_BYTES||index>=16u)return -1;
    stage[at]=index;
    return 0;
}
int zt_r157_stage_get(const uint8_t *stage,size_t length,
                      unsigned x,unsigned y,uint8_t *index){
    size_t at=zt_r157_raster_offset(x,y);
    if(!stage||!index||length<ZT_R157_BYTES||at>=ZT_R157_BYTES)return -1;
    *index=stage[at];
    return 0;
}
int zt_r157_stage_present(const uint8_t *stage,size_t length,
                          const uint32_t palette[16],
                          uint32_t *rgb,size_t capacity,
                          unsigned width,unsigned height){
    if(!stage||!palette||!rgb||length<ZT_R157_BYTES||
       width<16u||height<16u||width>4096u||height>4096u||
       (size_t)width>SIZE_MAX/(size_t)height||
       capacity<(size_t)width*(size_t)height)return -1;
    /* Validate every source index first so corrupt data cannot partially
     * modify the destination. The authentic raster is byte-addressed. */
    for(size_t i=0u;i<ZT_R157_BYTES;i++)if(stage[i]>=16u)return -2;
    for(unsigned y=0u;y<height;y++){
        unsigned sy=(unsigned)(((uint64_t)y*ZT_R157_HEIGHT)/height);
        for(unsigned x=0u;x<width;x++){
            unsigned sx=(unsigned)(((uint64_t)x*ZT_R157_WIDTH)/width);
            rgb[(size_t)y*width+x]=palette[
                stage[zt_r157_raster_offset(sx,sy)]];
        }
    }
    return 0;
}
