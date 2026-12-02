#ifndef ZT_NATIVE_SHARED_DISPATCH_R524_H
#define ZT_NATIVE_SHARED_DISPATCH_R524_H
#include "native_m68k_rt_r158.h"
/* CE28..CEB3 / July D652..D6DD. Preserve interior retail entries,
 * original stack/flags/timing, and the caller's guarded indirect JSR. */
enum {ZT_SPAN_NORMAL, ZT_SPAN_CULLED, ZT_SPAN_CLOSE};
static inline uint32_t zt_dispatch_pc_r524(uint32_t pc,int july){return pc+(july?0x82au:0u);}
static inline void zt_shared_dispatch_prefix_r524(ZTCpu*c,int july){
    { STEP(c,zt_dispatch_pc_r524(0xCE28U,july),12);
    uint32_t t1=0xA0U;
    c->a[5]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CE2C: cmpal #16736806,%a5 */
    { STEP(c,zt_dispatch_pc_r524(0xCE2CU,july),14);
    uint32_t t1=(july?0xFF8B4AU:0xFF6226U);
    (void)SUB_FLAGS(c,c->a[5],t1,4,0);
    }
}
static inline void zt_shared_dispatch_prepare_r524(ZTCpu*c,int july ,unsigned *path){
    *path=ZT_SPAN_NORMAL;
    /* 00CE32: beqs 0xce38 */
    { STEP(c,zt_dispatch_pc_r524(0xCE32U,july),10);
    if(CC_EQ(c)) goto L_00CE38;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CE34: addaw #160,%a5 */
    { STEP(c,zt_dispatch_pc_r524(0xCE34U,july),12);
    uint32_t t1=0xA0U;
    c->a[5]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00CE38: /* moveml %d0/%d5,%sp@- */
    { STEP(c,zt_dispatch_pc_r524(0xCE38U,july),8);
    c->cycles+=16; /* MOVEM per-register transfers */
    c->a[7]-=4; WR32(c,c->a[7],c->d[5]);
    c->a[7]-=4; WR32(c,c->a[7],c->d[0]);
    }
    /* 00CE3C: movel %d2,%d0 */
    { STEP(c,zt_dispatch_pc_r524(0xCE3CU,july),4);
    uint32_t t1=c->d[2];
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CE3E: asrl #8,%d0 */
    { STEP(c,zt_dispatch_pc_r524(0xCE3EU,july),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CE40: cmpw %a4@,%d0 */
    { STEP(c,zt_dispatch_pc_r524(0xCE40U,july),8);
    uint32_t t1=RD16(c,c->a[4]);
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00CE42: bcsw 0xce6a */
    { STEP(c,zt_dispatch_pc_r524(0xCE42U,july),10);
    if(CC_CS(c)) {*path=ZT_SPAN_CULLED;return;}
    c->cycles+=2; /* branch not taken */
    }
    /* 00CE46: movew %d0,%a4@ */
    { STEP(c,zt_dispatch_pc_r524(0xCE46U,july),8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    WR16(c,c->a[4],t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CE48: cmpiw #80,%d0 */
    { STEP(c,zt_dispatch_pc_r524(0xCE48U,july),8);
    uint32_t t1=0x50U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00CE4C: bhis 0xce74 */
    { STEP(c,zt_dispatch_pc_r524(0xCE4CU,july),10);
    if(CC_HI(c)) {*path=ZT_SPAN_CLOSE;return;}
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CE4E: moveal %fp@(-29014),%a3 */
    { STEP(c,zt_dispatch_pc_r524(0xCE4EU,july),16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29014+(july?42:0))));
    c->a[3]=(uint32_t)(t1);
    }
    /* 00CE52: bclr #0,%d0 */
    { STEP(c,zt_dispatch_pc_r524(0xCE52U,july),12);
    {unsigned b=(0x0U&31U); c->z=((c->d[0]>>b)&1U)==0;
    c->d[0]&=~(1U<<b);
    }
    }
    /* 00CE56: lslw #1,%d0 */
    { STEP(c,zt_dispatch_pc_r524(0xCE56U,july),6);
    uint32_t t1=SHIFT_LSL(c,(c->d[0]&0xFFFFU),1U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CE58: addaw %d0,%a3 */
    { STEP(c,zt_dispatch_pc_r524(0xCE58U,july),8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->a[3]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CE5A: movel %a3@(328),%sp@- */
    { STEP(c,zt_dispatch_pc_r524(0xCE5AU,july),24);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(328)));
    c->a[7]-=4;
    uint32_t t2=c->a[7];
    WR32(c,t2,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CE5E: movel %a3@(328),%sp@- */
    { STEP(c,zt_dispatch_pc_r524(0xCE5EU,july),24);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(328)));
    c->a[7]-=4;
    uint32_t t2=c->a[7];
    WR32(c,t2,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CE62: moveal %a3@,%a3 */
    { STEP(c,zt_dispatch_pc_r524(0xCE62U,july),12);
    uint32_t t1=RD32(c,c->a[3]);
    c->a[3]=(uint32_t)(t1);
    }
}
static inline void zt_shared_dispatch_normal_return_r524(ZTCpu*c,int july){
    /* 00CE66: addqw #8,%sp */
    { STEP(c,zt_dispatch_pc_r524(0xCE66U,july),8);
    uint32_t t1=0x8U;
    c->a[7]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CE68: bras 0xceb0 */
    { STEP(c,zt_dispatch_pc_r524(0xCE68U,july),10);
    return;
    }
}
static inline void zt_shared_dispatch_culled_r524(ZTCpu*c,int july){
    { STEP(c,zt_dispatch_pc_r524(0xCE6AU,july),8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(80)));
    }
    /* 00CE6E: addaw #320,%a0 */
    { STEP(c,zt_dispatch_pc_r524(0xCE6EU,july),12);
    uint32_t t1=0x140U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CE72: bras 0xceb0 */
    { STEP(c,zt_dispatch_pc_r524(0xCE72U,july),10);
    return;
    }
}
static inline void zt_shared_dispatch_close_r524(ZTCpu*c,int july){
    { STEP(c,zt_dispatch_pc_r524(0xCE74U,july),8);
    c->cycles+=24; /* MOVEM per-register transfers */
    c->a[7]-=4; WR32(c,c->a[7],c->a[5]);
    c->a[7]-=4; WR32(c,c->a[7],c->a[4]);
    c->a[7]-=4; WR32(c,c->a[7],c->d[6]);
    }
    /* 00CE78: lea %a0@(160),%a0 */
    { STEP(c,zt_dispatch_pc_r524(0xCE78U,july),8);
    c->a[0]=(uint32_t)((c->a[0]+(uint32_t)(160)));
    }
    /* 00CE7C: moveal %a0,%a3 */
    { STEP(c,zt_dispatch_pc_r524(0xCE7CU,july),4);
    uint32_t t1=c->a[0];
    c->a[3]=(uint32_t)(t1);
    }
    /* 00CE7E: lea %a1@(32),%a4 */
    { STEP(c,zt_dispatch_pc_r524(0xCE7EU,july),8);
    c->a[4]=(uint32_t)((c->a[1]+(uint32_t)(32)));
    }
    /* 00CE82: movew #64,%d4 */
    { STEP(c,zt_dispatch_pc_r524(0xCE82U,july),8);
    uint32_t t1=0x40U;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CE86: movew %d0,%d3 */
    { STEP(c,zt_dispatch_pc_r524(0xCE86U,july),4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CE88: movew #39,%d7 */
    { STEP(c,zt_dispatch_pc_r524(0xCE88U,july),8);
    uint32_t t1=0x27U;
    c->d[7]=(c->d[7]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CE8C: moveb %a4@-,%d5 */
    { STEP(c,zt_dispatch_pc_r524(0xCE8CU,july),10);
    c->a[4]-=1;
    uint32_t t1=c->a[4];
    uint32_t t2=RD8(c,t1);
    c->d[5]=(c->d[5]&0xFFFFFF00U)|((t2)&0xFFU);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00CE8E: moveal %a2,%a5 */
    { STEP(c,zt_dispatch_pc_r524(0xCE8EU,july),4);
    uint32_t t1=c->a[2];
    c->a[5]=(uint32_t)(t1);
    }
    /* 00CE90: moveb %a5@+,%d6 */
    { STEP(c,zt_dispatch_pc_r524(0xCE90U,july),8);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    c->d[6]=(c->d[6]&0xFFFFFF00U)|((t2)&0xFFU);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
L_00CE92: /* subqw #4,%a3 */
    { STEP(c,zt_dispatch_pc_r524(0xCE92U,july),8);
    uint32_t t1=0x4U;
    c->a[3]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CE94: moveb %d5,%a3@ */
    { STEP(c,zt_dispatch_pc_r524(0xCE94U,july),8);
    uint32_t t1=(c->d[5]&0xFFU);
    WR8(c,c->a[3],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00CE96: moveb %d6,%a0@ */
    { STEP(c,zt_dispatch_pc_r524(0xCE96U,july),8);
    uint32_t t1=(c->d[6]&0xFFU);
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00CE98: addqw #4,%a0 */
    { STEP(c,zt_dispatch_pc_r524(0xCE98U,july),8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CE9A: subw %d4,%d3 */
    { STEP(c,zt_dispatch_pc_r524(0xCE9AU,july),4);
    uint32_t t1=(c->d[4]&0xFFFFU);
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CE9C: bpls 0xcea4 */
    { STEP(c,zt_dispatch_pc_r524(0xCE9CU,july),10);
    if(CC_PL(c)) goto L_00CEA4;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CE9E: moveb %a4@-,%d5 */
    { STEP(c,zt_dispatch_pc_r524(0xCE9EU,july),10);
    c->a[4]-=1;
    uint32_t t1=c->a[4];
    uint32_t t2=RD8(c,t1);
    c->d[5]=(c->d[5]&0xFFFFFF00U)|((t2)&0xFFU);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00CEA0: moveb %a5@+,%d6 */
    { STEP(c,zt_dispatch_pc_r524(0xCEA0U,july),8);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    c->d[6]=(c->d[6]&0xFFFFFF00U)|((t2)&0xFFU);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00CEA2: addw %d0,%d3 */
    { STEP(c,zt_dispatch_pc_r524(0xCEA2U,july),4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_00CEA4: /* dbf %d7,0xce92 */
    { STEP(c,zt_dispatch_pc_r524(0xCEA4U,july),12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[7]-1); c->d[7]=(c->d[7]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_00CE92; c->cycles+=4; } else c->cycles+=2;
    }
    /* 00CEA8: moveml %sp@+,%d6/%a4-%a5 */
    { STEP(c,zt_dispatch_pc_r524(0xCEA8U,july),12);
    c->cycles+=24; /* MOVEM per-register transfers */
    c->d[6]=RD32(c,c->a[7]); c->a[7]+=4;
    c->a[4]=RD32(c,c->a[7]); c->a[7]+=4;
    c->a[5]=RD32(c,c->a[7]); c->a[7]+=4;
    }
    /* 00CEAC: lea %a5@(80),%a5 */
    { STEP(c,zt_dispatch_pc_r524(0xCEACU,july),8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(80)));
    }
}
static inline void zt_shared_dispatch_restore_r524(ZTCpu*c,int july){
    { STEP(c,zt_dispatch_pc_r524(0xCEB0U,july),12);
    c->cycles+=16; /* MOVEM per-register transfers */
    c->d[0]=RD32(c,c->a[7]); c->a[7]+=4;
    c->d[5]=RD32(c,c->a[7]); c->a[7]+=4;
    }
}

#endif
