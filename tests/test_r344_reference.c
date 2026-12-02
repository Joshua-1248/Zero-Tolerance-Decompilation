#define zt_r342_automap zt_r344_reference
#include "r344_reference_r343.h"
/* External adapter for the unchanged R343 inline implementation. */
int r344_reference(const uint8_t *ram,const uint8_t *rom,size_t len,const ZTNativeMenuVDP *v,const uint32_t *frame,size_t stride,unsigned px,unsigned py,int zoom,uint32_t out[6400]){
 return zt_r344_reference(ram,rom,len,v,frame,stride,px,py,zoom,out);
}
