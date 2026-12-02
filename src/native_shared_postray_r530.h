#ifndef ZT_NATIVE_SHARED_POSTRAY_R530_H
#define ZT_NATIVE_SHARED_POSTRAY_R530_H
#include "native_m68k_rt_r158.h"
/* The original tile property chooses whether backdrop fill precedes the
 * queued special faces. Cartridge differences are layout data. */
typedef struct {uint32_t pc, table; int cell, property;} ZTPostRayLayout;
static inline void zt_postray_select(ZTCpu*c,ZTPostRayLayout l,int *first){
 *first=0;
 STEP(c,l.pc,16);c->a[0]=RD32(c,c->a[6]+(uint32_t)l.cell);
 STEP(c,l.pc+4,4);c->d[0]&=0xffff0000u;c->n=0;c->z=1;c->v=0;c->cf=0;
 STEP(c,l.pc+6,8);uint32_t v=RD8(c,c->a[0]);c->d[0]=(c->d[0]&0xffffff00u)|v;FLAGS_NZ(c,v,1);c->v=0;c->cf=0;
 STEP(c,l.pc+8,8);c->a[0]=c->a[6]+(uint32_t)l.property;
 STEP(c,l.pc+12,14);v=RD8(c,c->a[0]+(uint32_t)(int16_t)c->d[0]);c->d[0]=(c->d[0]&0xffffff00u)|v;FLAGS_NZ(c,v,1);c->v=0;c->cf=0;
 STEP(c,l.pc+16,14);v=RD8(c,l.table+(uint32_t)(int16_t)c->d[0]);c->d[0]=(c->d[0]&0xffffff00u)|v;FLAGS_NZ(c,v,1);c->v=0;c->cf=0;
 STEP(c,l.pc+20,10);*first=CC_NE(c);if(*first)c->cycles-=2;
}
static inline void zt_postray_restore(ZTCpu*c,uint32_t pc,int delta,int height){
 STEP(c,pc,12);uint32_t v=RD16(c,c->a[6]+(uint32_t)delta);c->d[0]=(c->d[0]&0xffff0000u)|v;FLAGS_NZ(c,v,2);c->v=0;c->cf=0;
 STEP(c,pc+4,16);v=ADD_FLAGS(c,RD16(c,c->a[6]+(uint32_t)height),c->d[0]&65535u,2);WR16(c,c->a[6]+(uint32_t)height,v);
}
typedef struct {uint32_t pc;int raster,depth,backdrop;} ZTBackdropLayout;
/* Original unrolled eighty-byte column copy, including pointer restoration. */
static inline void zt_backdrop_column(ZTCpu*c,uint32_t pc){
 for(unsigned i=0;i<80;i++){
  STEP(c,pc+4*i,12);uint32_t v=RD8(c,c->a[5]);c->a[5]++;WR8(c,c->a[0],v);FLAGS_NZ(c,v,1);c->v=0;c->cf=0;
  STEP(c,pc+4*i+2,8);c->a[0]+=4;
 }
 STEP(c,pc+320,8);c->a[5]-=80;
 STEP(c,pc+324,8);c->a[0]-=320;
 STEP(c,pc+328,16);c->a[7]+=4;
}
/* 32 groups of four columns. split enters at BNE after the second
 * depth test ($7FB4 retail), preserving the original internal entry. */
static inline void zt_backdrop_fill(ZTCpu*c,ZTBackdropLayout l,int split){
 if(!split){
  STEP(c,l.pc,8);c->a[0]=c->a[6]+(uint32_t)l.raster;
  STEP(c,l.pc+4,8);c->a[4]=c->a[6]+(uint32_t)l.depth;
  STEP(c,l.pc+8,8);c->d[1]=(c->d[1]&0xffff0000u)|31u;FLAGS_NZ(c,31,2);c->v=0;c->cf=0;
  STEP(c,l.pc+12,8);c->a[5]=c->a[6]+(uint32_t)l.backdrop;
 }
 do {
  for(unsigned j=split?1u:0u;j<4;j++){
   uint32_t pc=l.pc+16+12*j;
   if(!split){STEP(c,pc,8);c->a[5]+=(j&1)?(uint32_t)-80:80u;
    STEP(c,pc+4,8);FLAGS_NZ(c,RD16(c,c->a[4]),2);c->v=0;c->cf=0;c->a[4]+=2;}
   split=0;
   STEP(c,pc+6,10);
   if(CC_EQ(c)){c->cycles-=2;STEP(c,pc+8,18);PUSH32(c,pc+10);zt_backdrop_column(c,l.pc+72);if(c->fault)return;}
   if(j!=3){STEP(c,pc+10,8);c->a[0]++;}
  }
  STEP(c,l.pc+62,12);c->a[0]+=317;
  STEP(c,l.pc+66,12);uint16_t v=(uint16_t)(c->d[1]-1);c->d[1]=(c->d[1]&0xffff0000u)|v;if(v==65535u){c->cycles+=4;break;}
 }while(1);
 STEP(c,l.pc+70,16);c->a[7]+=4;
}
/* Camera wrapper always offsets its sampling origin, even when July's
 * optional 180-degree rotation flag is clear. */
static inline void zt_render_camera_offset(ZTCpu*c,uint32_t pc,int trig,int coord,int restore){
 for(unsigned i=0;i<2;i++){
  STEP(c,pc+10*i,12);uint32_t v=RD16(c,c->a[6]+(uint32_t)(trig+2*(int)i));c->d[0]=(c->d[0]&0xffff0000u)|v;FLAGS_NZ(c,v,2);c->v=0;c->cf=0;
  STEP(c,pc+10*i+4,6);v=SHIFT_ASR(c,c->d[0]&65535u,3,2);c->d[0]=(c->d[0]&0xffff0000u)|(v&65535u);
  STEP(c,pc+10*i+6,16);uint32_t ad=c->a[6]+(uint32_t)(coord+2*(int)i),prev=RD16(c,ad);v=restore?ADD_FLAGS(c,prev,v,2):SUB_FLAGS(c,prev,v,2,1);WR16(c,ad,v);
 }
}
/* Actor rendering's original empty-list checks, shared with the full retail
 * routine. These do not implement projection or drawing of nonempty actors. */
static inline void zt_actor_count(ZTCpu*c,uint32_t pc,int count,int*nonempty){
 *nonempty=0;STEP(c,pc,12);uint32_t v=RD16(c,c->a[6]+(uint32_t)count);c->d[7]=(c->d[7]&0xffff0000u)|v;FLAGS_NZ(c,v,2);c->v=0;c->cf=0;
 STEP(c,pc+4,10);*nonempty=CC_NE(c);if(!*nonempty)c->cycles-=2;
}
static inline void zt_actor_chain(ZTCpu*c,uint32_t pc,int chain,uint32_t sentinel,int*empty){
 *empty=0;STEP(c,pc,16);c->a[3]=RD32(c,c->a[6]+(uint32_t)chain);
 STEP(c,pc+4,14);(void)SUB_FLAGS(c,c->a[3],sentinel,4,0);
 STEP(c,pc+10,10);*empty=CC_EQ(c);if(!*empty)c->cycles-=2;
}
static inline void zt_actor_pending(ZTCpu*c,uint32_t pc,int count,int*nonempty){
 *nonempty=0;STEP(c,pc,12);FLAGS_NZ(c,RD16(c,c->a[6]+(uint32_t)count),2);c->v=0;c->cf=0;
 STEP(c,pc+4,10);*nonempty=CC_NE(c);if(!*nonempty)c->cycles-=2;
}
#endif
