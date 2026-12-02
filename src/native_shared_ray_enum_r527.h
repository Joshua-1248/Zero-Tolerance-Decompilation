#ifndef ZT_NATIVE_SHARED_RAY_ENUM_R527_H
#define ZT_NATIVE_SHARED_RAY_ENUM_R527_H
#include "native_m68k_rt_r158.h"
typedef struct { uint32_t pc, table; int counter, heading; } ZTRayEnumLayout;
static inline void zt_ray_enum_word(ZTCpu *c,unsigned reg,uint32_t value){
 c->d[reg]=(c->d[reg]&0xffff0000u)|(value&0xffffu); FLAGS_NZ(c,value,2); c->v=0;c->cf=0;
}
/* split=1 enters at ADDA.W (retail $BB30). */
static inline void zt_ray_enum_prepare(ZTCpu *c,ZTRayEnumLayout l,int split){
 uint32_t v;
 if(!split){ STEP(c,l.pc,12); zt_ray_enum_word(c,0,RD16(c,c->a[6]+(uint32_t)l.counter)); STEP(c,l.pc+4,8);c->a[0]=l.table; }
 STEP(c,l.pc+8,8);c->a[0]+=(uint32_t)(int32_t)(int16_t)c->d[0];
 STEP(c,l.pc+10,8);c->a[0]+=(uint32_t)(int32_t)(int16_t)c->d[0];
 STEP(c,l.pc+12,8);zt_ray_enum_word(c,0,RD16(c,c->a[0]));
 STEP(c,l.pc+14,12);v=RD16(c,c->a[6]+(uint32_t)l.heading);v=ADD_FLAGS(c,c->d[0]&0xffffu,v,2);c->d[0]=(c->d[0]&0xffff0000u)|(v&0xffffu);
 STEP(c,l.pc+18,8);zt_ray_enum_word(c,0,c->d[0]&511u);
}
static inline void zt_ray_enum_advance(ZTCpu *c,uint32_t pc,int counter,unsigned stride){
 STEP(c,pc,16);uint32_t v=RD16(c,c->a[6]+(uint32_t)counter);v=ADD_FLAGS(c,v,stride,2);WR16(c,c->a[6]+(uint32_t)counter,v);
}
static inline void zt_ray_enum_compare(ZTCpu *c,uint32_t pc,int counter){
 STEP(c,pc,16);(void)SUB_FLAGS(c,RD16(c,c->a[6]+(uint32_t)counter),128u,2,0);
}
/* The common post-ray sequence, including July's original MOVE.W stride
 * load. The split retail entry continues to use the individual primitives. */
static inline void zt_ray_enum_finish(ZTCpu *c,uint32_t pc,int counter,unsigned stride,int stride_displacement,int *more){
 *more=0;
 if(stride_displacement){
  STEP(c,pc,12);zt_ray_enum_word(c,3,RD16(c,c->a[6]+(uint32_t)stride_displacement));
  stride=c->d[3]&65535u;pc+=4;
 }
 zt_ray_enum_advance(c,pc,counter,stride);if(c->fault)return;
 zt_ray_enum_compare(c,pc+4,counter);if(c->fault)return;
 STEP(c,pc+10,10);*more=CC_LE(c);
 if(!*more)c->cycles-=2;
}
#endif
