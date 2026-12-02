#ifndef ZT_BZT_ACTOR_POOL_R552_H
#define ZT_BZT_ACTOR_POOL_R552_H
#include "bzt_game_motion_r540.h"
/* July $1C090..$1C14F and retail $13466..$13525 use the same
 * first-free-slot/ordered insertion algorithm. Only the record stride,
 * offsets and callback addresses differ. Project the status/link fields
 * into the existing native retail allocator; never execute ROM opcodes. */
#define BZT_R552_POOL 0xff123au
#define BZT_R552_COUNT 0xff283au
#define BZT_R552_HEAD 0xff283cu
#define BZT_R552_STRIDE 88u
#define ZT_R552_POOL 0xff11e8u
#define ZT_R552_STRIDE 76u
static inline int bzt_r552_slot(uint32_t address,uint32_t base,unsigned stride){
 if(address<base||address>=base+64u*stride||(address-base)%stride)return -1;
 return (int)((address-base)/stride);
}
static inline uint32_t bzt_r552_pointer(uint32_t p,uint32_t from,unsigned stride,uint32_t to,unsigned new_stride){
 if(!p)return 0;
 int i=bzt_r552_slot(p,from,stride);return i<0?UINT32_MAX:to+(unsigned)i*new_stride;
}
/* Read-only validation before any mutation, including holes and malformed
 * list pointers. The original pool's list is in physical slot order. */
static inline int bzt_r552_pool_valid(ZTCpu*c){
 if(!c||!c->ram)return 0;
 unsigned count=RD16(c,BZT_R552_COUNT),n=0;uint32_t p=RD32(c,BZT_R552_HEAD);
 if(count>64)return 0;
 for(unsigned i=0;i<64;i++){
  uint32_t a=BZT_R552_POOL+i*BZT_R552_STRIDE;
  if(RD16(c,a+4)) {if(p!=a)return 0;p=RD32(c,a);n++;}
 }
 return !p&&n==count;
}
/* Project only validated list fields. Reused by the allocator and the
 * impact update leaf, which calls retail's original unlink when expired. */
static inline void bzt_r552_project_pool(ZTCpu*c,ZTCpu*native){
 WR16(native,0xff24e8u,RD16(c,BZT_R552_COUNT));
 WR32(native,0xff24eau,bzt_r552_pointer(RD32(c,BZT_R552_HEAD),BZT_R552_POOL,BZT_R552_STRIDE,ZT_R552_POOL,ZT_R552_STRIDE));
 WR8(native,0xff1029u,RD8(c,0xff1053u));
 for(unsigned i=0;i<64;i++){
  uint32_t a=BZT_R552_POOL+i*BZT_R552_STRIDE,b=ZT_R552_POOL+i*ZT_R552_STRIDE;
  unsigned status=RD16(c,a+4);WR16(native,b+4,status);
  if(status)WR32(native,b,bzt_r552_pointer(RD32(c,a),BZT_R552_POOL,BZT_R552_STRIDE,ZT_R552_POOL,ZT_R552_STRIDE));
 }
}
/* 1 allocated, 0 full, -1 malformed. No actor-specific initializer,
 * rendering, update callback, sound or link operation is performed here.
 * The existing native allocator determines the selected slot and insertion. */
static inline int bzt_r552_actor_allocate(ZTCpu*c,uint32_t*out){
 if(!out||!bzt_r552_pool_valid(c))return -1;
 uint8_t ram[65536]={0};ZTCpu native={0};native.ram=ram;
 unsigned count=RD16(c,BZT_R552_COUNT);bzt_r552_project_pool(c,&native);
 if(bzt_r540_native(&native,0x13466u))return -1;
 if(count==64)return native.a[0]==0&&native.z?0:-1;
 int i=bzt_r552_slot(native.a[0],ZT_R552_POOL,ZT_R552_STRIDE);
 if(i<0||RD16(&native,0xff24e8u)!=count+1u||RD16(c,BZT_R552_POOL+(unsigned)i*BZT_R552_STRIDE+4)||RD16(&native,native.a[0]+4)!=1u)return -1;
 uint32_t a=BZT_R552_POOL+(unsigned)i*BZT_R552_STRIDE;
 uint32_t next=bzt_r552_pointer(RD32(&native,native.a[0]),ZT_R552_POOL,ZT_R552_STRIDE,BZT_R552_POOL,BZT_R552_STRIDE);
 if(next==UINT32_MAX||RD8(&native,native.a[0]+62)!=(unsigned)i+1u)return -1;
 uint32_t prev=i?a-BZT_R552_STRIDE:BZT_R552_HEAD;
 if(bzt_r552_pointer(RD32(&native,i?native.a[0]-ZT_R552_STRIDE:0xff24eau),ZT_R552_POOL,ZT_R552_STRIDE,BZT_R552_POOL,BZT_R552_STRIDE)!=a)return -1;
 /* Publish only original allocator writes. Recycled payload is preserved. */
 WR32(c,a,next);WR32(c,prev,a);WR16(c,BZT_R552_COUNT,count+1u);
 WR32(c,a+0x16,0x1bebcu);WR32(c,a+0x0a,0x1bebcu);WR32(c,a+0x1e,0x1bebcu);WR32(c,a+0x1a,0x1c150u);WR32(c,a+0x12,0x1bebcu);
 WR8(c,a+0x34,0);WR8(c,a+0x23,0);WR8(c,a+0x36,RD8(&native,native.a[0]+50));WR8(c,a+0x42,RD8(&native,native.a[0]+62));WR16(c,a+4,1);
 *out=a;return c->fault?-1:1;
}
/* Detached, non-linked ordinary impact record initializer from $14238–
 * $1426D. The subsequent $14A10 special-wall callback is NOT modeled by
 * this leaf. Do not publish a live shot until that and the actor render/
 * update callbacks can run. X/Y are the last passable sample, not the hit. */
static inline int bzt_r552_impact_record(ZTCpu*c,unsigned x,unsigned y,uint32_t*out){
 if(!c||!c->ram||!out||x>=8192||y>=8192||RD16(c,0xff2c5cu))return -1;
 uint32_t a=0;int rc=bzt_r552_actor_allocate(c,&a);if(rc!=1)return rc;
 WR16(c,a+0x24,x);WR16(c,a+0x26,y);WR16(c,a+0x28,RD16(c,0xff0e28u)-RD16(c,0xff11b4u));
 WR8(c,a+0x23,0);WR8(c,a+0x38,3);WR32(c,a+0x16,0x1dc20u);WR32(c,a+0x12,0x1dc32u);
 *out=a;return c->fault?-1:1;
}
/* $1DC20..$1DC31 is retail $15AC4 with relocated actor fields and the
 * branch to the original non-linked unlink callback. Caller owns the
 * scheduler's SUBQ of the due counter; this leaf is only the due callback.
 * 1 retained, 0 expired, -1 unsupported/malformed; no rendering. */
static inline int bzt_r552_impact_update(ZTCpu*c,uint32_t a){
 if(!bzt_r552_pool_valid(c)||RD16(c,0xff2c5cu))return -1;
 int i=bzt_r552_slot(a,BZT_R552_POOL,BZT_R552_STRIDE);
 if(i<0||RD16(c,a+4)!=1||RD32(c,a+0x16)!=0x1dc20u||RD32(c,a+0x12)!=0x1dc32u||RD8(c,a+0x38)>3u)return -1;
 uint8_t ram[65536]={0};ZTCpu native={0};native.ram=ram;bzt_r552_project_pool(c,&native);
 uint32_t b=ZT_R552_POOL+(unsigned)i*ZT_R552_STRIDE;native.a[0]=b;
 unsigned count=RD16(c,BZT_R552_COUNT),phase=RD8(c,a+0x38);
 WR8(&native,b+31,RD8(c,a+0x23));WR8(&native,b+52,phase);WR16(&native,b+36,RD16(c,a+0x28));
 if(bzt_r540_native(&native,0x15ac4u))return -1;
 if(RD8(&native,b+31)!=0||RD8(&native,b+52)!=((phase-1u)&255u))return -1;
 if(phase){
  if(RD16(&native,0xff24e8u)!=count||RD16(&native,b+4)!=1)return -1;
  WR8(c,a+0x23,0);WR8(c,a+0x38,phase-1u);WR16(c,a+0x28,RD16(&native,b+36));return 1;
 }
 if(RD16(&native,0xff24e8u)!=count-1u||RD16(&native,b+4)||RD32(&native,b))return -1;
 uint32_t prev=BZT_R552_HEAD;
 for(int j=i-1;j>=0;j--){uint32_t p=BZT_R552_POOL+(unsigned)j*BZT_R552_STRIDE;if(RD16(c,p+4)){prev=p;break;}}
 uint32_t prev_retail=prev==BZT_R552_HEAD?0xff24eau:bzt_r552_pointer(prev,BZT_R552_POOL,BZT_R552_STRIDE,ZT_R552_POOL,ZT_R552_STRIDE);
 uint32_t next=bzt_r552_pointer(RD32(&native,prev_retail),ZT_R552_POOL,ZT_R552_STRIDE,BZT_R552_POOL,BZT_R552_STRIDE);
 if(next==UINT32_MAX||next!=RD32(c,a))return -1;
 WR8(c,a+0x23,0);WR8(c,a+0x38,255);WR32(c,prev,next);WR32(c,a,0);WR16(c,a+4,0);WR16(c,BZT_R552_COUNT,count-1u);return 0;
}
#endif
