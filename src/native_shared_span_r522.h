#ifndef ZT_NATIVE_SHARED_SPAN_R522_H
#define ZT_NATIVE_SHARED_SPAN_R522_H
#include "native_m68k_rt_r158.h"
/* Retail CEB4..CF29 and July D6DE..D751: shared texture/depth/raster advance.
 * Three relocated FP fields, one atlas pointer load. Preserve native flags,
 * instruction boundaries and original retail dispatch splits. */
static inline uint32_t zt_span_pc_r522(uint32_t pc,int july){
 return pc+(july?(pc<0xcf00u?0x82au:0x828u):0u);
}
static inline void zt_shared_span_tail_r522(ZTCpu*c,unsigned start,unsigned stop,int july,unsigned*next){
 *next=0;
 switch(start){case 0xCEB4u:goto L_00CEB4;case 0xCEEEu:goto L_00CEEE;case 0xCF00u:goto L_00CF00;case 0xCF18u:goto L_00CF18;default:FAULT(c,start,0xbadu);return;}
L_00CEB4:
    /* 00CEB4: addl %d1,%d2 */
    { STEP(c,zt_span_pc_r522(0xCEB4U,july),8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[2];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[2]=(uint32_t)(t3);
    }
    /* 00CEB6: addqw #2,%a4 */
    { STEP(c,zt_span_pc_r522(0xCEB6U,july),8);
    uint32_t t1=0x2U;
    c->a[4]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CEB8: addw %d6,%fp@(-29092+(july?42:0)) */
    { STEP(c,zt_span_pc_r522(0xCEB8U,july),16);
    uint32_t t1=(c->d[6]&0xFFFFU);
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29092+(july?42:0))));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-29092+(july?42:0))),t3);
    }
    /* 00CEBC: tstb %fp@(-29092+(july?42:0)) */
    { STEP(c,zt_span_pc_r522(0xCEBCU,july),12);
    FLAGS_NZ(c,RD8(c,(c->a[6]+(uint32_t)(-29092+(july?42:0)))),1); c->v=0; c->cf=0;
    }
    /* 00CEC0: beqs 0xcf18 */
    { STEP(c,zt_span_pc_r522(0xCEC0U,july),10);
    if(CC_EQ(c)) goto L_00CF18;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CEC2: movew %fp@(-29092+(july?42:0)),%d4 */
    { STEP(c,zt_span_pc_r522(0xCEC2U,july),12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29092+(july?42:0))));
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CEC6: clrb %fp@(-29092+(july?42:0)) */
    { STEP(c,zt_span_pc_r522(0xCEC6U,july),16);
    WR8(c,(c->a[6]+(uint32_t)(-29092+(july?42:0))),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CECA: clrb %d4 */
    { STEP(c,zt_span_pc_r522(0xCECAU,july),4);
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((0U)&0xFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CECC: asrw #3,%d4 */
    { STEP(c,zt_span_pc_r522(0xCECCU,july),6);
    uint32_t t1=SHIFT_ASR(c,(c->d[4]&0xFFFFU),3U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CECE: addaw %d4,%a1 */
    { STEP(c,zt_span_pc_r522(0xCECEU,july),8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CED0: addaw %d4,%a2 */
    { STEP(c,zt_span_pc_r522(0xCED0U,july),8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[2]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CED2: asrw #1,%d4 */
    { STEP(c,zt_span_pc_r522(0xCED2U,july),6);
    uint32_t t1=SHIFT_ASR(c,(c->d[4]&0xFFFFU),1U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CED4: addw %d4,%fp@(-29088+(july?42:0)) */
    { STEP(c,zt_span_pc_r522(0xCED4U,july),16);
    uint32_t t1=(c->d[4]&0xFFFFU);
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29088+(july?42:0))));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-29088+(july?42:0))),t3);
    }
    /* 00CED8: tstb %fp@(-29088+(july?42:0)) */
    { STEP(c,zt_span_pc_r522(0xCED8U,july),12);
    FLAGS_NZ(c,RD8(c,(c->a[6]+(uint32_t)(-29088+(july?42:0)))),1); c->v=0; c->cf=0;
    }
    /* 00CEDC: beqs 0xcf18 */
    { STEP(c,zt_span_pc_r522(0xCEDCU,july),10);
    if(CC_EQ(c)) goto L_00CF18;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CEDE: clrl %d4 */
    { STEP(c,zt_span_pc_r522(0xCEDEU,july),6);
    c->d[4]=(uint32_t)(0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CEE0: moveb %fp@(-29088+(july?42:0)),%d4 */
    { STEP(c,zt_span_pc_r522(0xCEE0U,july),12);
    uint32_t t1=RD8(c,(c->a[6]+(uint32_t)(-29088+(july?42:0))));
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00CEE4: clrb %fp@(-29088+(july?42:0)) */
    { STEP(c,zt_span_pc_r522(0xCEE4U,july),16);
    WR8(c,(c->a[6]+(uint32_t)(-29088+(july?42:0))),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CEE8: lslb #2,%d4 */
    { STEP(c,zt_span_pc_r522(0xCEE8U,july),6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFU),2U,1);
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((t1)&0xFFU);
    }
    /* 00CEEA: addl %d4,%fp@(-29072+(july?42:0)) */
    { STEP(c,zt_span_pc_r522(0xCEEAU,july),24);
    uint32_t t1=c->d[4];
    uint32_t t2=RD32(c,(c->a[6]+(uint32_t)(-29072+(july?42:0))));
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    WR32(c,(c->a[6]+(uint32_t)(-29072+(july?42:0))),t3);
    }
L_00CEEE:
    if(stop==0xCEEEu){*next=0xCEEEu;return;}
    /* 00CEEE: moveal %fp@(-29072+(july?42:0)),%a3 */
    { STEP(c,zt_span_pc_r522(0xCEEEU,july),16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29072+(july?42:0))));
    c->a[3]=(uint32_t)(t1);
    if(july&&(t1<0xff0000u||t1>0xfffffcu||(t1&1u))){FAULT(c,c->last_pc,t1);return;}
    }
    /* 00CEF2: movew %a3@+,%d4 */
    { STEP(c,zt_span_pc_r522(0xCEF2U,july),8);
    uint32_t t1=c->a[3];
    uint32_t t2=RD16(c,t1);
    c->a[3]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 00CEF4: extl %d4 */
    { STEP(c,zt_span_pc_r522(0xCEF4U,july),4);
    c->d[4]=(uint32_t)(int32_t)(int16_t)(c->d[4]&0xFFFFU); FLAGS_NZ(c,c->d[4],4);
    c->v=0;c->cf=0;
    }
    /* 00CEF6: lsll #8,%d4 */
    { STEP(c,zt_span_pc_r522(0xCEF6U,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],8U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CEF8: lsll #1,%d4 */
    { STEP(c,zt_span_pc_r522(0xCEF8U,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],1U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CEFA: moveal #1240870,%a1 */
    { STEP(c,zt_span_pc_r522(0xCEFAU,july),july?16:12);
    uint32_t t1=july?RD32(c,c->a[6]+(uint32_t)(-17096)):0x12EF26U;
    c->a[1]=(uint32_t)(t1);
    }
L_00CF00:
    if(stop==0xCF00u){*next=0xCF00u;return;}
    /* 00CF00: moveal %a1,%a2 */
    { STEP(c,zt_span_pc_r522(0xCF00U,july),4);
    uint32_t t1=c->a[1];
    c->a[2]=(uint32_t)(t1);
    }
    /* 00CF02: addal %d4,%a1 */
    { STEP(c,zt_span_pc_r522(0xCF02U,july),8);
    uint32_t t1=c->d[4];
    c->a[1]+=t1;
    }
    /* 00CF04: movew %a3@+,%d4 */
    { STEP(c,zt_span_pc_r522(0xCF04U,july),8);
    uint32_t t1=c->a[3];
    uint32_t t2=RD16(c,t1);
    c->a[3]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 00CF06: extl %d4 */
    { STEP(c,zt_span_pc_r522(0xCF06U,july),4);
    c->d[4]=(uint32_t)(int32_t)(int16_t)(c->d[4]&0xFFFFU); FLAGS_NZ(c,c->d[4],4);
    c->v=0;c->cf=0;
    }
    /* 00CF08: lsll #8,%d4 */
    { STEP(c,zt_span_pc_r522(0xCF08U,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],8U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CF0A: lsll #1,%d4 */
    { STEP(c,zt_span_pc_r522(0xCF0AU,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],1U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CF0C: addal %d4,%a2 */
    { STEP(c,zt_span_pc_r522(0xCF0CU,july),8);
    uint32_t t1=c->d[4];
    c->a[2]+=t1;
    }
    /* 00CF0E: movew %fp@(-29088+(july?42:0)),%d4 */
    { STEP(c,zt_span_pc_r522(0xCF0EU,july),12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29088+(july?42:0))));
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CF12: lslw #1,%d4 */
    { STEP(c,zt_span_pc_r522(0xCF12U,july),6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFFFU),1U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CF14: addaw %d4,%a1 */
    { STEP(c,zt_span_pc_r522(0xCF14U,july),8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CF16: addaw %d4,%a2 */
    { STEP(c,zt_span_pc_r522(0xCF16U,july),8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[2]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00CF18: /* subaw #319,%a0 */
    { STEP(c,zt_span_pc_r522(0xCF18U,july),12);
    uint32_t t1=0x13FU;
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CF1C: subqw #1,%d0 */
    { STEP(c,zt_span_pc_r522(0xCF1CU,july),4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CF1E: bpls 0xcf28 */
    { STEP(c,zt_span_pc_r522(0xCF1EU,july),10);
    if(CC_PL(c)) goto L_00CF28;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CF20: movew #3,%d0 */
    { STEP(c,zt_span_pc_r522(0xCF20U,july),8);
    uint32_t t1=0x3U;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CF24: addaw #316,%a0 */
    { STEP(c,zt_span_pc_r522(0xCF24U,july),12);
    uint32_t t1=0x13CU;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00CF28: /* subqw #1,%d5 */
    { STEP(c,zt_span_pc_r522(0xCF28U,july),4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
}
#endif
