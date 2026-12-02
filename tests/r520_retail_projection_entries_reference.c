#include "native_m68k_rt_r158.h"
/* Independent R519 retail entry bodies, truncated only at the two external projection continuations. */
static uint32_t continuation;
static void f_00CCB6(ZTCpu*c){(void)c;continuation=0xccb6;}
static void f_00D5CE(ZTCpu*c){(void)c;continuation=0xd5ce;}
static void f_00CA3A(ZTCpu *c);
static void f_00CA40(ZTCpu *c);
static void f_00CA48(ZTCpu *c);
static void f_00CA46(ZTCpu *c);
static void f_00CAAA(ZTCpu *c);
static void f_00CB00(ZTCpu *c);
static void f_00CBAC(ZTCpu *c);
static void f_00CBC0(ZTCpu *c);
static void f_00CBCC(ZTCpu *c);
static void f_00CC00(ZTCpu *c);
static void f_00CCAA(ZTCpu *c);

static void f_00CA3A(ZTCpu *c) {
    goto L_00CA3A;
L_00CA3A: /* lea %pc@(0xd5ce),%a5 */
    { STEP(c,0xCA3AU,8);
    c->a[5]=(uint32_t)(0xD5CEU);
    }
    /* 00CA3E: bras 0xca4c */
    { STEP(c,0xCA3EU,10);
    goto L_00CA4C;
    }
L_00CA4C: /* lea %fp@(-29124),%a2 */
    { STEP(c,0xCA4CU,8);
    c->a[2]=(uint32_t)((c->a[6]+(uint32_t)(-29124)));
    }
    /* 00CA50: lea %fp@(-29108),%a3 */
    { STEP(c,0xCA50U,8);
    c->a[3]=(uint32_t)((c->a[6]+(uint32_t)(-29108)));
    }
    /* 00CA54: movel %a2@(8),%d0 */
    { STEP(c,0xCA54U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA58: negl %d0 */
    { STEP(c,0xCA58U,6);
    uint32_t t1=c->d[0];
    uint32_t t2=SUB_FLAGS(c,0U,t1,4,1);
    c->d[0]=(uint32_t)(t2);
    }
    /* 00CA5A: cmpl %a2@(4),%d0 */
    { STEP(c,0xCA5AU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    (void)SUB_FLAGS(c,t2,t1,4,0);
    }
    /* 00CA5E: bgew 0xcb6c */
    { STEP(c,0xCA5EU,10);
    if(CC_GE(c)) goto L_00CB6C;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA62: movel %a3@(8),%d0 */
    { STEP(c,0xCA62U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA66: cmpl %a3@(4),%d0 */
    { STEP(c,0xCA66U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    (void)SUB_FLAGS(c,t2,t1,4,0);
    }
    /* 00CA6A: bges 0xcad8 */
    { STEP(c,0xCA6AU,10);
    if(CC_GE(c)) goto L_00CAD8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CA6C: tstw %a2@ */
    { STEP(c,0xCA6CU,8);
    FLAGS_NZ(c,RD16(c,c->a[2]),2); c->v=0; c->cf=0;
    }
    /* 00CA6E: bnes 0xca9e */
    { STEP(c,0xCA6EU,10);
    if(CC_NE(c)) goto L_00CA9E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CA70: movel %a2@(4),%d0 */
    { STEP(c,0xCA70U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA74: movel %a2@(8),%d1 */
    { STEP(c,0xCA74U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA78: asrl #6,%d0 */
    { STEP(c,0xCA78U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CA7A: tstw %d0 */
    { STEP(c,0xCA7AU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CA7C: beqw 0xccb4 */
    { STEP(c,0xCA7CU,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA80: divsw %d0,%d1 */
    { STEP(c,0xCA80U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCA80U); if(c->fault) return;
    }
    /* 00CA82: bvsw 0xccb4 */
    { STEP(c,0xCA82U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA86: addiw #64,%d1 */
    { STEP(c,0xCA86U,8);
    uint32_t t1=0x40U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CA8A: movew %d1,%a2@(14) */
    { STEP(c,0xCA8AU,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CA8E: movel #65536,%d1 */
    { STEP(c,0xCA8EU,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA94: divsw %d0,%d1 */
    { STEP(c,0xCA94U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCA94U); if(c->fault) return;
    }
    /* 00CA96: bvsw 0xccb4 */
    { STEP(c,0xCA96U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA9A: movew %d1,%a2@(12) */
    { STEP(c,0xCA9AU,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00CA9E: /* movel %a3@(4),%d0 */
    { STEP(c,0xCA9EU,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAA2: movel %a3@(8),%d1 */
    { STEP(c,0xCAA2U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAA6: asrl #6,%d0 */
    { STEP(c,0xCAA6U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CAA8: tstw %d0 */
    { STEP(c,0xCAA8U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    f_00CAAA(c); return; /* flow continues into original entry 00CAAA */
L_00CAD8: /* movel #-1,%a3@ */
    { STEP(c,0xCAD8U,20);
    uint32_t t1=0xFFFFFFFFU;
    WR32(c,c->a[3],t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CADE: movel %a2@(4),%d0 */
    { STEP(c,0xCADEU,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAE2: subl %a2@(8),%d0 */
    { STEP(c,0xCAE2U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CAE6: movel %d0,%d6 */
    { STEP(c,0xCAE6U,4);
    uint32_t t1=c->d[0];
    c->d[6]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAE8: movel %a3@(4),%d1 */
    { STEP(c,0xCAE8U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAEC: subl %a3@(8),%d1 */
    { STEP(c,0xCAECU,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CAF0: subl %d1,%d0 */
    { STEP(c,0xCAF0U,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CAF2: asrl #8,%d0 */
    { STEP(c,0xCAF2U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CAF4: tstw %d0 */
    { STEP(c,0xCAF4U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CAF6: beqw 0xccb4 */
    { STEP(c,0xCAF6U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CAFA: divsw %d0,%d6 */
    { STEP(c,0xCAFAU,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[6],t1,0xCAFAU); if(c->fault) return;
    }
    /* 00CAFC: bvsw 0xccb4 */
    { STEP(c,0xCAFCU,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    f_00CB00(c); return; /* flow continues into original entry 00CB00 */
L_00CB6C: /* movel %a3@(8),%d0 */
    { STEP(c,0xCB6CU,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB70: cmpl %a3@(4),%d0 */
    { STEP(c,0xCB70U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    (void)SUB_FLAGS(c,t2,t1,4,0);
    }
    /* 00CB74: bgew 0xcc02 */
    { STEP(c,0xCB74U,10);
    if(CC_GE(c)) goto L_00CC02;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB78: movel %a2@(4),%d0 */
    { STEP(c,0xCB78U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB7C: addl %a2@(8),%d0 */
    { STEP(c,0xCB7CU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CB80: movel %d0,%d6 */
    { STEP(c,0xCB80U,4);
    uint32_t t1=c->d[0];
    c->d[6]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB82: movel %a3@(4),%d1 */
    { STEP(c,0xCB82U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB86: addl %a3@(8),%d1 */
    { STEP(c,0xCB86U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CB8A: subl %d1,%d0 */
    { STEP(c,0xCB8AU,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CB8C: asrl #8,%d0 */
    { STEP(c,0xCB8CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CB8E: tstw %d0 */
    { STEP(c,0xCB8EU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CB90: beqw 0xccb4 */
    { STEP(c,0xCB90U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB94: divsw %d0,%d6 */
    { STEP(c,0xCB94U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[6],t1,0xCB94U); if(c->fault) return;
    }
    /* 00CB96: bvsw 0xccb4 */
    { STEP(c,0xCB96U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB9A: clrw %a2@(14) */
    { STEP(c,0xCB9AU,16);
    WR16(c,(c->a[2]+(uint32_t)(14)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CB9E: movel %a3@(4),%d0 */
    { STEP(c,0xCB9EU,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CBA2: subl %a2@(4),%d0 */
    { STEP(c,0xCBA2U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CBA6: asrl #3,%d0 */
    { STEP(c,0xCBA6U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CBA8: mulsw %d6,%d0 */
    { STEP(c,0xCBA8U,54);
    uint32_t t1=(c->d[6]&0xFFFFU);
    MULS(c,&c->d[0],t1,0xCBA8U); if(c->fault) return;
    }
    /* 00CBAA: asrl #5,%d0 */
    { STEP(c,0xCBAAU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    f_00CBAC(c); return; /* flow continues into original entry 00CBAC */
L_00CC02: /* movel #-1,%a3@ */
    { STEP(c,0xCC02U,20);
    uint32_t t1=0xFFFFFFFFU;
    WR32(c,c->a[3],t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC08: movel %a2@(4),%d0 */
    { STEP(c,0xCC08U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC0C: addl %a2@(8),%d0 */
    { STEP(c,0xCC0CU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC10: movel %d0,%d6 */
    { STEP(c,0xCC10U,4);
    uint32_t t1=c->d[0];
    c->d[6]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC12: movel %a3@(4),%d1 */
    { STEP(c,0xCC12U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC16: addl %a3@(8),%d1 */
    { STEP(c,0xCC16U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CC1A: subl %d1,%d0 */
    { STEP(c,0xCC1AU,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC1C: asrl #8,%d0 */
    { STEP(c,0xCC1CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC1E: tstw %d0 */
    { STEP(c,0xCC1EU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC20: beqw 0xccb4 */
    { STEP(c,0xCC20U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC24: divsw %d0,%d6 */
    { STEP(c,0xCC24U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[6],t1,0xCC24U); if(c->fault) return;
    }
    /* 00CC26: bvsw 0xccb4 */
    { STEP(c,0xCC26U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC2A: movel %a2@(4),%d0 */
    { STEP(c,0xCC2AU,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC2E: subl %a2@(8),%d0 */
    { STEP(c,0xCC2EU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC32: movel %d0,%d5 */
    { STEP(c,0xCC32U,4);
    uint32_t t1=c->d[0];
    c->d[5]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC34: movel %a3@(4),%d1 */
    { STEP(c,0xCC34U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC38: subl %a3@(8),%d1 */
    { STEP(c,0xCC38U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CC3C: subl %d1,%d0 */
    { STEP(c,0xCC3CU,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC3E: asrl #8,%d0 */
    { STEP(c,0xCC3EU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC40: tstw %d0 */
    { STEP(c,0xCC40U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC42: beqw 0xccb4 */
    { STEP(c,0xCC42U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC46: divsw %d0,%d5 */
    { STEP(c,0xCC46U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[5],t1,0xCC46U); if(c->fault) return;
    }
    /* 00CC48: bvsw 0xccb4 */
    { STEP(c,0xCC48U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC4C: clrw %a2@(14) */
    { STEP(c,0xCC4CU,16);
    WR16(c,(c->a[2]+(uint32_t)(14)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CC50: movel %a3@(4),%d0 */
    { STEP(c,0xCC50U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC54: subl %a2@(4),%d0 */
    { STEP(c,0xCC54U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC58: asrl #3,%d0 */
    { STEP(c,0xCC58U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC5A: mulsw %d6,%d0 */
    { STEP(c,0xCC5AU,54);
    uint32_t t1=(c->d[6]&0xFFFFU);
    MULS(c,&c->d[0],t1,0xCC5AU); if(c->fault) return;
    }
    /* 00CC5C: asrl #5,%d0 */
    { STEP(c,0xCC5CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC5E: addl %a2@(4),%d0 */
    { STEP(c,0xCC5EU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC62: asrl #6,%d0 */
    { STEP(c,0xCC62U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC64: movel #65536,%d1 */
    { STEP(c,0xCC64U,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC6A: tstw %d0 */
    { STEP(c,0xCC6AU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC6C: beqw 0xccb4 */
    { STEP(c,0xCC6CU,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC70: divsw %d0,%d1 */
    { STEP(c,0xCC70U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCC70U); if(c->fault) return;
    }
    /* 00CC72: bvsw 0xccb4 */
    { STEP(c,0xCC72U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC76: movew %d1,%a2@(12) */
    { STEP(c,0xCC76U,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CC7A: movew #127,%a3@(14) */
    { STEP(c,0xCC7AU,16);
    uint32_t t1=0x7FU;
    WR16(c,(c->a[3]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CC80: movel %a3@(4),%d0 */
    { STEP(c,0xCC80U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC84: subl %a2@(4),%d0 */
    { STEP(c,0xCC84U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC88: asrl #3,%d0 */
    { STEP(c,0xCC88U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC8A: mulsw %d5,%d0 */
    { STEP(c,0xCC8AU,54);
    uint32_t t1=(c->d[5]&0xFFFFU);
    MULS(c,&c->d[0],t1,0xCC8AU); if(c->fault) return;
    }
    /* 00CC8C: asrl #5,%d0 */
    { STEP(c,0xCC8CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC8E: addl %a2@(4),%d0 */
    { STEP(c,0xCC8EU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC92: asrl #6,%d0 */
    { STEP(c,0xCC92U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC94: movel #65536,%d1 */
    { STEP(c,0xCC94U,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC9A: tstw %d0 */
    { STEP(c,0xCC9AU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC9C: beqw 0xccb4 */
    { STEP(c,0xCC9CU,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CCA0: divsw %d0,%d1 */
    { STEP(c,0xCCA0U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCCA0U); if(c->fault) return;
    }
    /* 00CCA2: bvsw 0xccb4 */
    { STEP(c,0xCCA2U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CCA6: movew %d1,%a3@(12) */
    { STEP(c,0xCCA6U,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    f_00CCAA(c); return; /* flow continues into original entry 00CCAA */
L_00CCB4: /* rts  */
    { STEP(c,0xCCB4U,16);
    c->a[7]+=4; return;
    }
}

static void f_00CA40(ZTCpu *c) {
    goto L_00CA40;
L_00CA40: /* lea %pc@(0xca46),%a5 */
    { STEP(c,0xCA40U,8);
    c->a[5]=(uint32_t)(0xCA46U);
    }
    /* 00CA44: bras 0xca4c */
    { STEP(c,0xCA44U,10);
    goto L_00CA4C;
    }
L_00CA4C: /* lea %fp@(-29124),%a2 */
    { STEP(c,0xCA4CU,8);
    c->a[2]=(uint32_t)((c->a[6]+(uint32_t)(-29124)));
    }
    /* 00CA50: lea %fp@(-29108),%a3 */
    { STEP(c,0xCA50U,8);
    c->a[3]=(uint32_t)((c->a[6]+(uint32_t)(-29108)));
    }
    /* 00CA54: movel %a2@(8),%d0 */
    { STEP(c,0xCA54U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA58: negl %d0 */
    { STEP(c,0xCA58U,6);
    uint32_t t1=c->d[0];
    uint32_t t2=SUB_FLAGS(c,0U,t1,4,1);
    c->d[0]=(uint32_t)(t2);
    }
    /* 00CA5A: cmpl %a2@(4),%d0 */
    { STEP(c,0xCA5AU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    (void)SUB_FLAGS(c,t2,t1,4,0);
    }
    /* 00CA5E: bgew 0xcb6c */
    { STEP(c,0xCA5EU,10);
    if(CC_GE(c)) goto L_00CB6C;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA62: movel %a3@(8),%d0 */
    { STEP(c,0xCA62U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA66: cmpl %a3@(4),%d0 */
    { STEP(c,0xCA66U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    (void)SUB_FLAGS(c,t2,t1,4,0);
    }
    /* 00CA6A: bges 0xcad8 */
    { STEP(c,0xCA6AU,10);
    if(CC_GE(c)) goto L_00CAD8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CA6C: tstw %a2@ */
    { STEP(c,0xCA6CU,8);
    FLAGS_NZ(c,RD16(c,c->a[2]),2); c->v=0; c->cf=0;
    }
    /* 00CA6E: bnes 0xca9e */
    { STEP(c,0xCA6EU,10);
    if(CC_NE(c)) goto L_00CA9E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CA70: movel %a2@(4),%d0 */
    { STEP(c,0xCA70U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA74: movel %a2@(8),%d1 */
    { STEP(c,0xCA74U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA78: asrl #6,%d0 */
    { STEP(c,0xCA78U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CA7A: tstw %d0 */
    { STEP(c,0xCA7AU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CA7C: beqw 0xccb4 */
    { STEP(c,0xCA7CU,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA80: divsw %d0,%d1 */
    { STEP(c,0xCA80U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCA80U); if(c->fault) return;
    }
    /* 00CA82: bvsw 0xccb4 */
    { STEP(c,0xCA82U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA86: addiw #64,%d1 */
    { STEP(c,0xCA86U,8);
    uint32_t t1=0x40U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CA8A: movew %d1,%a2@(14) */
    { STEP(c,0xCA8AU,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CA8E: movel #65536,%d1 */
    { STEP(c,0xCA8EU,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA94: divsw %d0,%d1 */
    { STEP(c,0xCA94U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCA94U); if(c->fault) return;
    }
    /* 00CA96: bvsw 0xccb4 */
    { STEP(c,0xCA96U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA9A: movew %d1,%a2@(12) */
    { STEP(c,0xCA9AU,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00CA9E: /* movel %a3@(4),%d0 */
    { STEP(c,0xCA9EU,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAA2: movel %a3@(8),%d1 */
    { STEP(c,0xCAA2U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAA6: asrl #6,%d0 */
    { STEP(c,0xCAA6U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CAA8: tstw %d0 */
    { STEP(c,0xCAA8U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    f_00CAAA(c); return; /* flow continues into original entry 00CAAA */
L_00CAD8: /* movel #-1,%a3@ */
    { STEP(c,0xCAD8U,20);
    uint32_t t1=0xFFFFFFFFU;
    WR32(c,c->a[3],t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CADE: movel %a2@(4),%d0 */
    { STEP(c,0xCADEU,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAE2: subl %a2@(8),%d0 */
    { STEP(c,0xCAE2U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CAE6: movel %d0,%d6 */
    { STEP(c,0xCAE6U,4);
    uint32_t t1=c->d[0];
    c->d[6]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAE8: movel %a3@(4),%d1 */
    { STEP(c,0xCAE8U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAEC: subl %a3@(8),%d1 */
    { STEP(c,0xCAECU,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CAF0: subl %d1,%d0 */
    { STEP(c,0xCAF0U,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CAF2: asrl #8,%d0 */
    { STEP(c,0xCAF2U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CAF4: tstw %d0 */
    { STEP(c,0xCAF4U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CAF6: beqw 0xccb4 */
    { STEP(c,0xCAF6U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CAFA: divsw %d0,%d6 */
    { STEP(c,0xCAFAU,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[6],t1,0xCAFAU); if(c->fault) return;
    }
    /* 00CAFC: bvsw 0xccb4 */
    { STEP(c,0xCAFCU,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    f_00CB00(c); return; /* flow continues into original entry 00CB00 */
L_00CB6C: /* movel %a3@(8),%d0 */
    { STEP(c,0xCB6CU,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB70: cmpl %a3@(4),%d0 */
    { STEP(c,0xCB70U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    (void)SUB_FLAGS(c,t2,t1,4,0);
    }
    /* 00CB74: bgew 0xcc02 */
    { STEP(c,0xCB74U,10);
    if(CC_GE(c)) goto L_00CC02;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB78: movel %a2@(4),%d0 */
    { STEP(c,0xCB78U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB7C: addl %a2@(8),%d0 */
    { STEP(c,0xCB7CU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CB80: movel %d0,%d6 */
    { STEP(c,0xCB80U,4);
    uint32_t t1=c->d[0];
    c->d[6]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB82: movel %a3@(4),%d1 */
    { STEP(c,0xCB82U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB86: addl %a3@(8),%d1 */
    { STEP(c,0xCB86U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CB8A: subl %d1,%d0 */
    { STEP(c,0xCB8AU,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CB8C: asrl #8,%d0 */
    { STEP(c,0xCB8CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CB8E: tstw %d0 */
    { STEP(c,0xCB8EU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CB90: beqw 0xccb4 */
    { STEP(c,0xCB90U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB94: divsw %d0,%d6 */
    { STEP(c,0xCB94U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[6],t1,0xCB94U); if(c->fault) return;
    }
    /* 00CB96: bvsw 0xccb4 */
    { STEP(c,0xCB96U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB9A: clrw %a2@(14) */
    { STEP(c,0xCB9AU,16);
    WR16(c,(c->a[2]+(uint32_t)(14)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CB9E: movel %a3@(4),%d0 */
    { STEP(c,0xCB9EU,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CBA2: subl %a2@(4),%d0 */
    { STEP(c,0xCBA2U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CBA6: asrl #3,%d0 */
    { STEP(c,0xCBA6U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CBA8: mulsw %d6,%d0 */
    { STEP(c,0xCBA8U,54);
    uint32_t t1=(c->d[6]&0xFFFFU);
    MULS(c,&c->d[0],t1,0xCBA8U); if(c->fault) return;
    }
    /* 00CBAA: asrl #5,%d0 */
    { STEP(c,0xCBAAU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    f_00CBAC(c); return; /* flow continues into original entry 00CBAC */
L_00CC02: /* movel #-1,%a3@ */
    { STEP(c,0xCC02U,20);
    uint32_t t1=0xFFFFFFFFU;
    WR32(c,c->a[3],t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC08: movel %a2@(4),%d0 */
    { STEP(c,0xCC08U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC0C: addl %a2@(8),%d0 */
    { STEP(c,0xCC0CU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC10: movel %d0,%d6 */
    { STEP(c,0xCC10U,4);
    uint32_t t1=c->d[0];
    c->d[6]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC12: movel %a3@(4),%d1 */
    { STEP(c,0xCC12U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC16: addl %a3@(8),%d1 */
    { STEP(c,0xCC16U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CC1A: subl %d1,%d0 */
    { STEP(c,0xCC1AU,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC1C: asrl #8,%d0 */
    { STEP(c,0xCC1CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC1E: tstw %d0 */
    { STEP(c,0xCC1EU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC20: beqw 0xccb4 */
    { STEP(c,0xCC20U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC24: divsw %d0,%d6 */
    { STEP(c,0xCC24U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[6],t1,0xCC24U); if(c->fault) return;
    }
    /* 00CC26: bvsw 0xccb4 */
    { STEP(c,0xCC26U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC2A: movel %a2@(4),%d0 */
    { STEP(c,0xCC2AU,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC2E: subl %a2@(8),%d0 */
    { STEP(c,0xCC2EU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC32: movel %d0,%d5 */
    { STEP(c,0xCC32U,4);
    uint32_t t1=c->d[0];
    c->d[5]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC34: movel %a3@(4),%d1 */
    { STEP(c,0xCC34U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC38: subl %a3@(8),%d1 */
    { STEP(c,0xCC38U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CC3C: subl %d1,%d0 */
    { STEP(c,0xCC3CU,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC3E: asrl #8,%d0 */
    { STEP(c,0xCC3EU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC40: tstw %d0 */
    { STEP(c,0xCC40U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC42: beqw 0xccb4 */
    { STEP(c,0xCC42U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC46: divsw %d0,%d5 */
    { STEP(c,0xCC46U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[5],t1,0xCC46U); if(c->fault) return;
    }
    /* 00CC48: bvsw 0xccb4 */
    { STEP(c,0xCC48U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC4C: clrw %a2@(14) */
    { STEP(c,0xCC4CU,16);
    WR16(c,(c->a[2]+(uint32_t)(14)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CC50: movel %a3@(4),%d0 */
    { STEP(c,0xCC50U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC54: subl %a2@(4),%d0 */
    { STEP(c,0xCC54U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC58: asrl #3,%d0 */
    { STEP(c,0xCC58U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC5A: mulsw %d6,%d0 */
    { STEP(c,0xCC5AU,54);
    uint32_t t1=(c->d[6]&0xFFFFU);
    MULS(c,&c->d[0],t1,0xCC5AU); if(c->fault) return;
    }
    /* 00CC5C: asrl #5,%d0 */
    { STEP(c,0xCC5CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC5E: addl %a2@(4),%d0 */
    { STEP(c,0xCC5EU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC62: asrl #6,%d0 */
    { STEP(c,0xCC62U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC64: movel #65536,%d1 */
    { STEP(c,0xCC64U,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC6A: tstw %d0 */
    { STEP(c,0xCC6AU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC6C: beqw 0xccb4 */
    { STEP(c,0xCC6CU,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC70: divsw %d0,%d1 */
    { STEP(c,0xCC70U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCC70U); if(c->fault) return;
    }
    /* 00CC72: bvsw 0xccb4 */
    { STEP(c,0xCC72U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC76: movew %d1,%a2@(12) */
    { STEP(c,0xCC76U,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CC7A: movew #127,%a3@(14) */
    { STEP(c,0xCC7AU,16);
    uint32_t t1=0x7FU;
    WR16(c,(c->a[3]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CC80: movel %a3@(4),%d0 */
    { STEP(c,0xCC80U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC84: subl %a2@(4),%d0 */
    { STEP(c,0xCC84U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC88: asrl #3,%d0 */
    { STEP(c,0xCC88U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC8A: mulsw %d5,%d0 */
    { STEP(c,0xCC8AU,54);
    uint32_t t1=(c->d[5]&0xFFFFU);
    MULS(c,&c->d[0],t1,0xCC8AU); if(c->fault) return;
    }
    /* 00CC8C: asrl #5,%d0 */
    { STEP(c,0xCC8CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC8E: addl %a2@(4),%d0 */
    { STEP(c,0xCC8EU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC92: asrl #6,%d0 */
    { STEP(c,0xCC92U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC94: movel #65536,%d1 */
    { STEP(c,0xCC94U,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC9A: tstw %d0 */
    { STEP(c,0xCC9AU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC9C: beqw 0xccb4 */
    { STEP(c,0xCC9CU,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CCA0: divsw %d0,%d1 */
    { STEP(c,0xCCA0U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCCA0U); if(c->fault) return;
    }
    /* 00CCA2: bvsw 0xccb4 */
    { STEP(c,0xCCA2U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CCA6: movew %d1,%a3@(12) */
    { STEP(c,0xCCA6U,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    f_00CCAA(c); return; /* flow continues into original entry 00CCAA */
L_00CCB4: /* rts  */
    { STEP(c,0xCCB4U,16);
    c->a[7]+=4; return;
    }
}

static void f_00CA48(ZTCpu *c) {
    goto L_00CA48;
L_00CA48: /* lea %pc@(0xccb6),%a5 */
    { STEP(c,0xCA48U,8);
    c->a[5]=(uint32_t)(0xCCB6U);
    }
    /* 00CA4C: lea %fp@(-29124),%a2 */
    { STEP(c,0xCA4CU,8);
    c->a[2]=(uint32_t)((c->a[6]+(uint32_t)(-29124)));
    }
    /* 00CA50: lea %fp@(-29108),%a3 */
    { STEP(c,0xCA50U,8);
    c->a[3]=(uint32_t)((c->a[6]+(uint32_t)(-29108)));
    }
    /* 00CA54: movel %a2@(8),%d0 */
    { STEP(c,0xCA54U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA58: negl %d0 */
    { STEP(c,0xCA58U,6);
    uint32_t t1=c->d[0];
    uint32_t t2=SUB_FLAGS(c,0U,t1,4,1);
    c->d[0]=(uint32_t)(t2);
    }
    /* 00CA5A: cmpl %a2@(4),%d0 */
    { STEP(c,0xCA5AU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    (void)SUB_FLAGS(c,t2,t1,4,0);
    }
    /* 00CA5E: bgew 0xcb6c */
    { STEP(c,0xCA5EU,10);
    if(CC_GE(c)) goto L_00CB6C;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA62: movel %a3@(8),%d0 */
    { STEP(c,0xCA62U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA66: cmpl %a3@(4),%d0 */
    { STEP(c,0xCA66U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    (void)SUB_FLAGS(c,t2,t1,4,0);
    }
    /* 00CA6A: bges 0xcad8 */
    { STEP(c,0xCA6AU,10);
    if(CC_GE(c)) goto L_00CAD8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CA6C: tstw %a2@ */
    { STEP(c,0xCA6CU,8);
    FLAGS_NZ(c,RD16(c,c->a[2]),2); c->v=0; c->cf=0;
    }
    /* 00CA6E: bnes 0xca9e */
    { STEP(c,0xCA6EU,10);
    if(CC_NE(c)) goto L_00CA9E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CA70: movel %a2@(4),%d0 */
    { STEP(c,0xCA70U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA74: movel %a2@(8),%d1 */
    { STEP(c,0xCA74U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA78: asrl #6,%d0 */
    { STEP(c,0xCA78U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CA7A: tstw %d0 */
    { STEP(c,0xCA7AU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CA7C: beqw 0xccb4 */
    { STEP(c,0xCA7CU,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA80: divsw %d0,%d1 */
    { STEP(c,0xCA80U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCA80U); if(c->fault) return;
    }
    /* 00CA82: bvsw 0xccb4 */
    { STEP(c,0xCA82U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA86: addiw #64,%d1 */
    { STEP(c,0xCA86U,8);
    uint32_t t1=0x40U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CA8A: movew %d1,%a2@(14) */
    { STEP(c,0xCA8AU,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CA8E: movel #65536,%d1 */
    { STEP(c,0xCA8EU,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA94: divsw %d0,%d1 */
    { STEP(c,0xCA94U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCA94U); if(c->fault) return;
    }
    /* 00CA96: bvsw 0xccb4 */
    { STEP(c,0xCA96U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA9A: movew %d1,%a2@(12) */
    { STEP(c,0xCA9AU,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00CA9E: /* movel %a3@(4),%d0 */
    { STEP(c,0xCA9EU,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAA2: movel %a3@(8),%d1 */
    { STEP(c,0xCAA2U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAA6: asrl #6,%d0 */
    { STEP(c,0xCAA6U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CAA8: tstw %d0 */
    { STEP(c,0xCAA8U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    f_00CAAA(c); return; /* flow continues into original entry 00CAAA */
L_00CAD8: /* movel #-1,%a3@ */
    { STEP(c,0xCAD8U,20);
    uint32_t t1=0xFFFFFFFFU;
    WR32(c,c->a[3],t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CADE: movel %a2@(4),%d0 */
    { STEP(c,0xCADEU,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAE2: subl %a2@(8),%d0 */
    { STEP(c,0xCAE2U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CAE6: movel %d0,%d6 */
    { STEP(c,0xCAE6U,4);
    uint32_t t1=c->d[0];
    c->d[6]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAE8: movel %a3@(4),%d1 */
    { STEP(c,0xCAE8U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAEC: subl %a3@(8),%d1 */
    { STEP(c,0xCAECU,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CAF0: subl %d1,%d0 */
    { STEP(c,0xCAF0U,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CAF2: asrl #8,%d0 */
    { STEP(c,0xCAF2U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CAF4: tstw %d0 */
    { STEP(c,0xCAF4U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CAF6: beqw 0xccb4 */
    { STEP(c,0xCAF6U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CAFA: divsw %d0,%d6 */
    { STEP(c,0xCAFAU,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[6],t1,0xCAFAU); if(c->fault) return;
    }
    /* 00CAFC: bvsw 0xccb4 */
    { STEP(c,0xCAFCU,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    f_00CB00(c); return; /* flow continues into original entry 00CB00 */
L_00CB6C: /* movel %a3@(8),%d0 */
    { STEP(c,0xCB6CU,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB70: cmpl %a3@(4),%d0 */
    { STEP(c,0xCB70U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    (void)SUB_FLAGS(c,t2,t1,4,0);
    }
    /* 00CB74: bgew 0xcc02 */
    { STEP(c,0xCB74U,10);
    if(CC_GE(c)) goto L_00CC02;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB78: movel %a2@(4),%d0 */
    { STEP(c,0xCB78U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB7C: addl %a2@(8),%d0 */
    { STEP(c,0xCB7CU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CB80: movel %d0,%d6 */
    { STEP(c,0xCB80U,4);
    uint32_t t1=c->d[0];
    c->d[6]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB82: movel %a3@(4),%d1 */
    { STEP(c,0xCB82U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB86: addl %a3@(8),%d1 */
    { STEP(c,0xCB86U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CB8A: subl %d1,%d0 */
    { STEP(c,0xCB8AU,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CB8C: asrl #8,%d0 */
    { STEP(c,0xCB8CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CB8E: tstw %d0 */
    { STEP(c,0xCB8EU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CB90: beqw 0xccb4 */
    { STEP(c,0xCB90U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB94: divsw %d0,%d6 */
    { STEP(c,0xCB94U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[6],t1,0xCB94U); if(c->fault) return;
    }
    /* 00CB96: bvsw 0xccb4 */
    { STEP(c,0xCB96U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB9A: clrw %a2@(14) */
    { STEP(c,0xCB9AU,16);
    WR16(c,(c->a[2]+(uint32_t)(14)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CB9E: movel %a3@(4),%d0 */
    { STEP(c,0xCB9EU,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CBA2: subl %a2@(4),%d0 */
    { STEP(c,0xCBA2U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CBA6: asrl #3,%d0 */
    { STEP(c,0xCBA6U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CBA8: mulsw %d6,%d0 */
    { STEP(c,0xCBA8U,54);
    uint32_t t1=(c->d[6]&0xFFFFU);
    MULS(c,&c->d[0],t1,0xCBA8U); if(c->fault) return;
    }
    /* 00CBAA: asrl #5,%d0 */
    { STEP(c,0xCBAAU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    f_00CBAC(c); return; /* flow continues into original entry 00CBAC */
L_00CC02: /* movel #-1,%a3@ */
    { STEP(c,0xCC02U,20);
    uint32_t t1=0xFFFFFFFFU;
    WR32(c,c->a[3],t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC08: movel %a2@(4),%d0 */
    { STEP(c,0xCC08U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC0C: addl %a2@(8),%d0 */
    { STEP(c,0xCC0CU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC10: movel %d0,%d6 */
    { STEP(c,0xCC10U,4);
    uint32_t t1=c->d[0];
    c->d[6]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC12: movel %a3@(4),%d1 */
    { STEP(c,0xCC12U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC16: addl %a3@(8),%d1 */
    { STEP(c,0xCC16U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CC1A: subl %d1,%d0 */
    { STEP(c,0xCC1AU,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC1C: asrl #8,%d0 */
    { STEP(c,0xCC1CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC1E: tstw %d0 */
    { STEP(c,0xCC1EU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC20: beqw 0xccb4 */
    { STEP(c,0xCC20U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC24: divsw %d0,%d6 */
    { STEP(c,0xCC24U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[6],t1,0xCC24U); if(c->fault) return;
    }
    /* 00CC26: bvsw 0xccb4 */
    { STEP(c,0xCC26U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC2A: movel %a2@(4),%d0 */
    { STEP(c,0xCC2AU,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC2E: subl %a2@(8),%d0 */
    { STEP(c,0xCC2EU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC32: movel %d0,%d5 */
    { STEP(c,0xCC32U,4);
    uint32_t t1=c->d[0];
    c->d[5]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC34: movel %a3@(4),%d1 */
    { STEP(c,0xCC34U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC38: subl %a3@(8),%d1 */
    { STEP(c,0xCC38U,18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CC3C: subl %d1,%d0 */
    { STEP(c,0xCC3CU,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC3E: asrl #8,%d0 */
    { STEP(c,0xCC3EU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC40: tstw %d0 */
    { STEP(c,0xCC40U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC42: beqw 0xccb4 */
    { STEP(c,0xCC42U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC46: divsw %d0,%d5 */
    { STEP(c,0xCC46U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[5],t1,0xCC46U); if(c->fault) return;
    }
    /* 00CC48: bvsw 0xccb4 */
    { STEP(c,0xCC48U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC4C: clrw %a2@(14) */
    { STEP(c,0xCC4CU,16);
    WR16(c,(c->a[2]+(uint32_t)(14)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CC50: movel %a3@(4),%d0 */
    { STEP(c,0xCC50U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC54: subl %a2@(4),%d0 */
    { STEP(c,0xCC54U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC58: asrl #3,%d0 */
    { STEP(c,0xCC58U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC5A: mulsw %d6,%d0 */
    { STEP(c,0xCC5AU,54);
    uint32_t t1=(c->d[6]&0xFFFFU);
    MULS(c,&c->d[0],t1,0xCC5AU); if(c->fault) return;
    }
    /* 00CC5C: asrl #5,%d0 */
    { STEP(c,0xCC5CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC5E: addl %a2@(4),%d0 */
    { STEP(c,0xCC5EU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC62: asrl #6,%d0 */
    { STEP(c,0xCC62U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC64: movel #65536,%d1 */
    { STEP(c,0xCC64U,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC6A: tstw %d0 */
    { STEP(c,0xCC6AU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC6C: beqw 0xccb4 */
    { STEP(c,0xCC6CU,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC70: divsw %d0,%d1 */
    { STEP(c,0xCC70U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCC70U); if(c->fault) return;
    }
    /* 00CC72: bvsw 0xccb4 */
    { STEP(c,0xCC72U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC76: movew %d1,%a2@(12) */
    { STEP(c,0xCC76U,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CC7A: movew #127,%a3@(14) */
    { STEP(c,0xCC7AU,16);
    uint32_t t1=0x7FU;
    WR16(c,(c->a[3]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CC80: movel %a3@(4),%d0 */
    { STEP(c,0xCC80U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC84: subl %a2@(4),%d0 */
    { STEP(c,0xCC84U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC88: asrl #3,%d0 */
    { STEP(c,0xCC88U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC8A: mulsw %d5,%d0 */
    { STEP(c,0xCC8AU,54);
    uint32_t t1=(c->d[5]&0xFFFFU);
    MULS(c,&c->d[0],t1,0xCC8AU); if(c->fault) return;
    }
    /* 00CC8C: asrl #5,%d0 */
    { STEP(c,0xCC8CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC8E: addl %a2@(4),%d0 */
    { STEP(c,0xCC8EU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC92: asrl #6,%d0 */
    { STEP(c,0xCC92U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC94: movel #65536,%d1 */
    { STEP(c,0xCC94U,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC9A: tstw %d0 */
    { STEP(c,0xCC9AU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC9C: beqw 0xccb4 */
    { STEP(c,0xCC9CU,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CCA0: divsw %d0,%d1 */
    { STEP(c,0xCCA0U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCCA0U); if(c->fault) return;
    }
    /* 00CCA2: bvsw 0xccb4 */
    { STEP(c,0xCCA2U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CCA6: movew %d1,%a3@(12) */
    { STEP(c,0xCCA6U,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    f_00CCAA(c); return; /* flow continues into original entry 00CCAA */
L_00CCB4: /* rts  */
    { STEP(c,0xCCB4U,16);
    c->a[7]+=4; return;
    }
}

static void f_00CA46(ZTCpu *c) {
    goto L_00CA46;
L_00CA46: /* rts  */
    { STEP(c,0xCA46U,16);
    c->a[7]+=4; return;
    }
}

static void f_00CAAA(ZTCpu *c) {
    goto L_00CAAA;
T_00CA46: f_00CA46(c); return; /* flow continues into original entry 00CA46 */
L_00CAAA: /* beqw 0xccb4 */
    { STEP(c,0xCAAAU,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CAAE: divsw %d0,%d1 */
    { STEP(c,0xCAAEU,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCAAEU); if(c->fault) return;
    }
    /* 00CAB0: bvsw 0xccb4 */
    { STEP(c,0xCAB0U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CAB4: addiw #64,%d1 */
    { STEP(c,0xCAB4U,8);
    uint32_t t1=0x40U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CAB8: movew %d1,%a3@(14) */
    { STEP(c,0xCAB8U,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CABC: movel #65536,%d1 */
    { STEP(c,0xCABCU,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAC2: divsw %d0,%d1 */
    { STEP(c,0xCAC2U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCAC2U); if(c->fault) return;
    }
    /* 00CAC4: bvsw 0xccb4 */
    { STEP(c,0xCAC4U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CAC8: movew %d1,%a3@(12) */
    { STEP(c,0xCAC8U,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CACC: clrw %fp@(-29092) */
    { STEP(c,0xCACCU,16);
    WR16(c,(c->a[6]+(uint32_t)(-29092)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CAD0: movew #255,%fp@(-29090) */
    { STEP(c,0xCAD0U,16);
    uint32_t t1=0xFFU;
    WR16(c,(c->a[6]+(uint32_t)(-29090)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CAD6: jmp %a5@ */
    { STEP(c,0xCAD6U,8);
    {uint32_t tgt=c->a[5]; switch(tgt){
    case 0xCCB6U: goto T_00CCB6;
    case 0xD5CEU: goto T_00D5CE;
    case 0xCA46U: goto T_00CA46;
    default: FAULT(c,0xCAD6U,tgt); return;}}
    }
L_00CCB4: /* rts  */
    { STEP(c,0xCCB4U,16);
    c->a[7]+=4; return;
    }
T_00CCB6: f_00CCB6(c); return; /* flow continues into original entry 00CCB6 */
T_00D5CE: f_00D5CE(c); return; /* flow continues into original entry 00D5CE */
}

static void f_00CB00(ZTCpu *c) {
    goto L_00CB00;
T_00CA46: f_00CA46(c); return; /* flow continues into original entry 00CA46 */
L_00CB00: /* tstw %a2@ */
    { STEP(c,0xCB00U,8);
    FLAGS_NZ(c,RD16(c,c->a[2]),2); c->v=0; c->cf=0;
    }
    /* 00CB02: bnes 0xcb32 */
    { STEP(c,0xCB02U,10);
    if(CC_NE(c)) goto L_00CB32;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CB04: movel %a2@(4),%d0 */
    { STEP(c,0xCB04U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB08: movel %a2@(8),%d1 */
    { STEP(c,0xCB08U,16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB0C: asrl #6,%d0 */
    { STEP(c,0xCB0CU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CB0E: tstw %d0 */
    { STEP(c,0xCB0EU,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CB10: beqw 0xccb4 */
    { STEP(c,0xCB10U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB14: divsw %d0,%d1 */
    { STEP(c,0xCB14U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCB14U); if(c->fault) return;
    }
    /* 00CB16: bvsw 0xccb4 */
    { STEP(c,0xCB16U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB1A: addiw #64,%d1 */
    { STEP(c,0xCB1AU,8);
    uint32_t t1=0x40U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CB1E: movew %d1,%a2@(14) */
    { STEP(c,0xCB1EU,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CB22: movel #65536,%d1 */
    { STEP(c,0xCB22U,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB28: divsw %d0,%d1 */
    { STEP(c,0xCB28U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCB28U); if(c->fault) return;
    }
    /* 00CB2A: bvsw 0xccb4 */
    { STEP(c,0xCB2AU,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB2E: movew %d1,%a2@(12) */
    { STEP(c,0xCB2EU,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00CB32: /* movew #127,%a3@(14) */
    { STEP(c,0xCB32U,16);
    uint32_t t1=0x7FU;
    WR16(c,(c->a[3]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CB38: movel %a3@(4),%d0 */
    { STEP(c,0xCB38U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB3C: subl %a2@(4),%d0 */
    { STEP(c,0xCB3CU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CB40: asrl #3,%d0 */
    { STEP(c,0xCB40U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CB42: mulsw %d6,%d0 */
    { STEP(c,0xCB42U,54);
    uint32_t t1=(c->d[6]&0xFFFFU);
    MULS(c,&c->d[0],t1,0xCB42U); if(c->fault) return;
    }
    /* 00CB44: asrl #5,%d0 */
    { STEP(c,0xCB44U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CB46: addl %a2@(4),%d0 */
    { STEP(c,0xCB46U,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CB4A: asrl #6,%d0 */
    { STEP(c,0xCB4AU,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CB4C: movel #65536,%d1 */
    { STEP(c,0xCB4CU,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB52: tstw %d0 */
    { STEP(c,0xCB52U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CB54: beqw 0xccb4 */
    { STEP(c,0xCB54U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB58: divsw %d0,%d1 */
    { STEP(c,0xCB58U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCB58U); if(c->fault) return;
    }
    /* 00CB5A: bvsw 0xccb4 */
    { STEP(c,0xCB5AU,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB5E: movew %d1,%a3@(12) */
    { STEP(c,0xCB5EU,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CB62: clrw %fp@(-29092) */
    { STEP(c,0xCB62U,16);
    WR16(c,(c->a[6]+(uint32_t)(-29092)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CB66: movew %d6,%fp@(-29090) */
    { STEP(c,0xCB66U,12);
    uint32_t t1=(c->d[6]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29090)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CB6A: jmp %a5@ */
    { STEP(c,0xCB6AU,8);
    {uint32_t tgt=c->a[5]; switch(tgt){
    case 0xCCB6U: goto T_00CCB6;
    case 0xD5CEU: goto T_00D5CE;
    case 0xCA46U: goto T_00CA46;
    default: FAULT(c,0xCB6AU,tgt); return;}}
    }
L_00CCB4: /* rts  */
    { STEP(c,0xCCB4U,16);
    c->a[7]+=4; return;
    }
T_00CCB6: f_00CCB6(c); return; /* flow continues into original entry 00CCB6 */
T_00D5CE: f_00D5CE(c); return; /* flow continues into original entry 00D5CE */
}

static void f_00CBAC(ZTCpu *c) {
    goto L_00CBAC;
L_00CBAC: /* addl %a2@(4),%d0 */
    { STEP(c,0xCBACU,18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CBB0: asrl #6,%d0 */
    { STEP(c,0xCBB0U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CBB2: movel #65536,%d1 */
    { STEP(c,0xCBB2U,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CBB8: tstw %d0 */
    { STEP(c,0xCBB8U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CBBA: beqw 0xccb4 */
    { STEP(c,0xCBBAU,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CBBE: divsw %d0,%d1 */
    { STEP(c,0xCBBEU,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCBBEU); if(c->fault) return;
    }
    f_00CBC0(c); return; /* flow continues into original entry 00CBC0 */
L_00CCB4: /* rts  */
    { STEP(c,0xCCB4U,16);
    c->a[7]+=4; return;
    }
}

static void f_00CBC0(ZTCpu *c) {
    goto L_00CBC0;
L_00CBC0: /* bvsw 0xccb4 */
    { STEP(c,0xCBC0U,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CBC4: movew %d1,%a2@(12) */
    { STEP(c,0xCBC4U,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CBC8: movel %a3@(4),%d0 */
    { STEP(c,0xCBC8U,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    f_00CBCC(c); return; /* flow continues into original entry 00CBCC */
L_00CCB4: /* rts  */
    { STEP(c,0xCCB4U,16);
    c->a[7]+=4; return;
    }
}

static void f_00CBCC(ZTCpu *c) {
    goto L_00CBCC;
L_00CBCC: /* movel %a3@(8),%d1 */
    { STEP(c,0xCBCCU,16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CBD0: asrl #6,%d0 */
    { STEP(c,0xCBD0U,8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CBD2: tstw %d0 */
    { STEP(c,0xCBD2U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CBD4: beqw 0xccb4 */
    { STEP(c,0xCBD4U,10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CBD8: divsw %d0,%d1 */
    { STEP(c,0xCBD8U,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCBD8U); if(c->fault) return;
    }
    /* 00CBDA: bvsw 0xccb4 */
    { STEP(c,0xCBDAU,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CBDE: addiw #64,%d1 */
    { STEP(c,0xCBDEU,8);
    uint32_t t1=0x40U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CBE2: movew %d1,%a3@(14) */
    { STEP(c,0xCBE2U,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CBE6: movel #65536,%d1 */
    { STEP(c,0xCBE6U,12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CBEC: divsw %d0,%d1 */
    { STEP(c,0xCBECU,140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCBECU); if(c->fault) return;
    }
    /* 00CBEE: bvsw 0xccb4 */
    { STEP(c,0xCBEEU,10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CBF2: movew %d1,%a3@(12) */
    { STEP(c,0xCBF2U,12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CBF6: movew #255,%fp@(-29090) */
    { STEP(c,0xCBF6U,16);
    uint32_t t1=0xFFU;
    WR16(c,(c->a[6]+(uint32_t)(-29090)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CBFC: movew %d6,%fp@(-29092) */
    { STEP(c,0xCBFCU,12);
    uint32_t t1=(c->d[6]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29092)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    f_00CC00(c); return; /* flow continues into original entry 00CC00 */
L_00CCB4: /* rts  */
    { STEP(c,0xCCB4U,16);
    c->a[7]+=4; return;
    }
}

static void f_00CC00(ZTCpu *c) {
    goto L_00CC00;
T_00CA46: f_00CA46(c); return; /* flow continues into original entry 00CA46 */
L_00CC00: /* jmp %a5@ */
    { STEP(c,0xCC00U,8);
    {uint32_t tgt=c->a[5]; switch(tgt){
    case 0xCCB6U: goto T_00CCB6;
    case 0xD5CEU: goto T_00D5CE;
    case 0xCA46U: goto T_00CA46;
    default: FAULT(c,0xCC00U,tgt); return;}}
    }
T_00CCB6: f_00CCB6(c); return; /* flow continues into original entry 00CCB6 */
T_00D5CE: f_00D5CE(c); return; /* flow continues into original entry 00D5CE */
}

static void f_00CCAA(ZTCpu *c) {
    goto L_00CCAA;
T_00CA46: f_00CA46(c); return; /* flow continues into original entry 00CA46 */
L_00CCAA: /* movew %d6,%fp@(-29092) */
    { STEP(c,0xCCAAU,12);
    uint32_t t1=(c->d[6]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29092)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CCAE: movew %d5,%fp@(-29090) */
    { STEP(c,0xCCAEU,12);
    uint32_t t1=(c->d[5]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29090)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CCB2: jmp %a5@ */
    { STEP(c,0xCCB2U,8);
    {uint32_t tgt=c->a[5]; switch(tgt){
    case 0xCCB6U: goto T_00CCB6;
    case 0xD5CEU: goto T_00D5CE;
    case 0xCA46U: goto T_00CA46;
    default: FAULT(c,0xCCB2U,tgt); return;}}
    }
T_00CCB6: f_00CCB6(c); return; /* flow continues into original entry 00CCB6 */
T_00D5CE: f_00D5CE(c); return; /* flow continues into original entry 00D5CE */
}

uint32_t r520_old_projection(ZTCpu*c,uint32_t pc){continuation=0;switch(pc){
case 0xCA3AU:f_00CA3A(c);break;
case 0xCA40U:f_00CA40(c);break;
case 0xCA48U:f_00CA48(c);break;
case 0xCA46U:f_00CA46(c);break;
case 0xCAAAU:f_00CAAA(c);break;
case 0xCB00U:f_00CB00(c);break;
case 0xCBACU:f_00CBAC(c);break;
case 0xCBC0U:f_00CBC0(c);break;
case 0xCBCCU:f_00CBCC(c);break;
case 0xCC00U:f_00CC00(c);break;
case 0xCCAAU:f_00CCAA(c);break;
default:FAULT(c,pc,0xbad);break;}return continuation;}
