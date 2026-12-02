#ifndef ZT_NATIVE_SHARED_PROJECTION_R520_H
#define ZT_NATIVE_SHARED_PROJECTION_R520_H
#include "native_m68k_rt_r158.h"
/* Original retail $CA4C..$CCB5, shared by retail and the July prototype.
 * fp_delta: 0 retail / 0x2a July. pc_delta: 0 retail / 0x82e July.
 * start is a verified original retail instruction entry, not ROM decode.
 * A zero continuation means the original early RTS (or CPU fault).
 * The host caller dispatches the original JMP (A5) target in its own layout.
 */
static inline void zt_shared_projection_r520(ZTCpu*c,uint32_t start,int32_t fp_delta,uint32_t pc_delta,uint32_t*continuation){
    *continuation=0;
    switch(start){
    case 0xCA4CU: goto L_00CA4C;
    case 0xCAAAU: goto L_00CAAA;
    case 0xCB00U: goto L_00CB00;
    case 0xCBACU: goto L_00CBAC;
    case 0xCBC0U: goto L_00CBC0;
    case 0xCBCCU: goto L_00CBCC;
    case 0xCC00U: goto L_00CC00;
    case 0xCCAAU: goto L_00CCAA;
    default: FAULT(c,start+pc_delta,0xBADU);return;
    }
L_00CA4C: /* lea %fp@(-29124),%a2 */
    { STEP(c,(0xCA4CU+pc_delta),8);
    c->a[2]=(uint32_t)((c->a[6]+(uint32_t)(-29124+fp_delta)));
    }
    /* 00CA50: lea %fp@(-29108),%a3 */
    { STEP(c,(0xCA50U+pc_delta),8);
    c->a[3]=(uint32_t)((c->a[6]+(uint32_t)(-29108+fp_delta)));
    }
    /* 00CA54: movel %a2@(8),%d0 */
    { STEP(c,(0xCA54U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA58: negl %d0 */
    { STEP(c,(0xCA58U+pc_delta),6);
    uint32_t t1=c->d[0];
    uint32_t t2=SUB_FLAGS(c,0U,t1,4,1);
    c->d[0]=(uint32_t)(t2);
    }
    /* 00CA5A: cmpl %a2@(4),%d0 */
    { STEP(c,(0xCA5AU+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    (void)SUB_FLAGS(c,t2,t1,4,0);
    }
    /* 00CA5E: bgew 0xcb6c */
    { STEP(c,(0xCA5EU+pc_delta),10);
    if(CC_GE(c)) goto L_00CB6C;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA62: movel %a3@(8),%d0 */
    { STEP(c,(0xCA62U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA66: cmpl %a3@(4),%d0 */
    { STEP(c,(0xCA66U+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    (void)SUB_FLAGS(c,t2,t1,4,0);
    }
    /* 00CA6A: bges 0xcad8 */
    { STEP(c,(0xCA6AU+pc_delta),10);
    if(CC_GE(c)) goto L_00CAD8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CA6C: tstw %a2@ */
    { STEP(c,(0xCA6CU+pc_delta),8);
    FLAGS_NZ(c,RD16(c,c->a[2]),2); c->v=0; c->cf=0;
    }
    /* 00CA6E: bnes 0xca9e */
    { STEP(c,(0xCA6EU+pc_delta),10);
    if(CC_NE(c)) goto L_00CA9E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CA70: movel %a2@(4),%d0 */
    { STEP(c,(0xCA70U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA74: movel %a2@(8),%d1 */
    { STEP(c,(0xCA74U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA78: asrl #6,%d0 */
    { STEP(c,(0xCA78U+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CA7A: tstw %d0 */
    { STEP(c,(0xCA7AU+pc_delta),4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CA7C: beqw 0xccb4 */
    { STEP(c,(0xCA7CU+pc_delta),10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA80: divsw %d0,%d1 */
    { STEP(c,(0xCA80U+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,(0xCA80U+pc_delta)); if(c->fault) return;
    }
    /* 00CA82: bvsw 0xccb4 */
    { STEP(c,(0xCA82U+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA86: addiw #64,%d1 */
    { STEP(c,(0xCA86U+pc_delta),8);
    uint32_t t1=0x40U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CA8A: movew %d1,%a2@(14) */
    { STEP(c,(0xCA8AU+pc_delta),12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CA8E: movel #65536,%d1 */
    { STEP(c,(0xCA8EU+pc_delta),12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CA94: divsw %d0,%d1 */
    { STEP(c,(0xCA94U+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,(0xCA94U+pc_delta)); if(c->fault) return;
    }
    /* 00CA96: bvsw 0xccb4 */
    { STEP(c,(0xCA96U+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CA9A: movew %d1,%a2@(12) */
    { STEP(c,(0xCA9AU+pc_delta),12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00CA9E: /* movel %a3@(4),%d0 */
    { STEP(c,(0xCA9EU+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAA2: movel %a3@(8),%d1 */
    { STEP(c,(0xCAA2U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAA6: asrl #6,%d0 */
    { STEP(c,(0xCAA6U+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CAA8: tstw %d0 */
    { STEP(c,(0xCAA8U+pc_delta),4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CAAA: beqw 0xccb4 */
L_00CAAA:
    { STEP(c,(0xCAAAU+pc_delta),10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CAAE: divsw %d0,%d1 */
    { STEP(c,(0xCAAEU+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,(0xCAAEU+pc_delta)); if(c->fault) return;
    }
    /* 00CAB0: bvsw 0xccb4 */
    { STEP(c,(0xCAB0U+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CAB4: addiw #64,%d1 */
    { STEP(c,(0xCAB4U+pc_delta),8);
    uint32_t t1=0x40U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CAB8: movew %d1,%a3@(14) */
    { STEP(c,(0xCAB8U+pc_delta),12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CABC: movel #65536,%d1 */
    { STEP(c,(0xCABCU+pc_delta),12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAC2: divsw %d0,%d1 */
    { STEP(c,(0xCAC2U+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,(0xCAC2U+pc_delta)); if(c->fault) return;
    }
    /* 00CAC4: bvsw 0xccb4 */
    { STEP(c,(0xCAC4U+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CAC8: movew %d1,%a3@(12) */
    { STEP(c,(0xCAC8U+pc_delta),12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CACC: clrw %fp@(-29092) */
    { STEP(c,(0xCACCU+pc_delta),16);
    WR16(c,(c->a[6]+(uint32_t)(-29092+fp_delta)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CAD0: movew #255,%fp@(-29090) */
    { STEP(c,(0xCAD0U+pc_delta),16);
    uint32_t t1=0xFFU;
    WR16(c,(c->a[6]+(uint32_t)(-29090+fp_delta)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CAD6: jmp %a5@ */
    { STEP(c,(0xCAD6U+pc_delta),8);
    if(!c->a[5]){FAULT(c,c->last_pc,0);return;}
    *continuation=c->a[5]; return;
    }
L_00CAD8: /* movel #-1,%a3@ */
    { STEP(c,(0xCAD8U+pc_delta),20);
    uint32_t t1=0xFFFFFFFFU;
    WR32(c,c->a[3],t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CADE: movel %a2@(4),%d0 */
    { STEP(c,(0xCADEU+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAE2: subl %a2@(8),%d0 */
    { STEP(c,(0xCAE2U+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CAE6: movel %d0,%d6 */
    { STEP(c,(0xCAE6U+pc_delta),4);
    uint32_t t1=c->d[0];
    c->d[6]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAE8: movel %a3@(4),%d1 */
    { STEP(c,(0xCAE8U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CAEC: subl %a3@(8),%d1 */
    { STEP(c,(0xCAECU+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CAF0: subl %d1,%d0 */
    { STEP(c,(0xCAF0U+pc_delta),8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CAF2: asrl #8,%d0 */
    { STEP(c,(0xCAF2U+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CAF4: tstw %d0 */
    { STEP(c,(0xCAF4U+pc_delta),4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CAF6: beqw 0xccb4 */
    { STEP(c,(0xCAF6U+pc_delta),10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CAFA: divsw %d0,%d6 */
    { STEP(c,(0xCAFAU+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[6],t1,(0xCAFAU+pc_delta)); if(c->fault) return;
    }
    /* 00CAFC: bvsw 0xccb4 */
    { STEP(c,(0xCAFCU+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB00: tstw %a2@ */
L_00CB00:
    { STEP(c,(0xCB00U+pc_delta),8);
    FLAGS_NZ(c,RD16(c,c->a[2]),2); c->v=0; c->cf=0;
    }
    /* 00CB02: bnes 0xcb32 */
    { STEP(c,(0xCB02U+pc_delta),10);
    if(CC_NE(c)) goto L_00CB32;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CB04: movel %a2@(4),%d0 */
    { STEP(c,(0xCB04U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB08: movel %a2@(8),%d1 */
    { STEP(c,(0xCB08U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB0C: asrl #6,%d0 */
    { STEP(c,(0xCB0CU+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CB0E: tstw %d0 */
    { STEP(c,(0xCB0EU+pc_delta),4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CB10: beqw 0xccb4 */
    { STEP(c,(0xCB10U+pc_delta),10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB14: divsw %d0,%d1 */
    { STEP(c,(0xCB14U+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,(0xCB14U+pc_delta)); if(c->fault) return;
    }
    /* 00CB16: bvsw 0xccb4 */
    { STEP(c,(0xCB16U+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB1A: addiw #64,%d1 */
    { STEP(c,(0xCB1AU+pc_delta),8);
    uint32_t t1=0x40U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CB1E: movew %d1,%a2@(14) */
    { STEP(c,(0xCB1EU+pc_delta),12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CB22: movel #65536,%d1 */
    { STEP(c,(0xCB22U+pc_delta),12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB28: divsw %d0,%d1 */
    { STEP(c,(0xCB28U+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,(0xCB28U+pc_delta)); if(c->fault) return;
    }
    /* 00CB2A: bvsw 0xccb4 */
    { STEP(c,(0xCB2AU+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB2E: movew %d1,%a2@(12) */
    { STEP(c,(0xCB2EU+pc_delta),12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00CB32: /* movew #127,%a3@(14) */
    { STEP(c,(0xCB32U+pc_delta),16);
    uint32_t t1=0x7FU;
    WR16(c,(c->a[3]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CB38: movel %a3@(4),%d0 */
    { STEP(c,(0xCB38U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB3C: subl %a2@(4),%d0 */
    { STEP(c,(0xCB3CU+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CB40: asrl #3,%d0 */
    { STEP(c,(0xCB40U+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CB42: mulsw %d6,%d0 */
    { STEP(c,(0xCB42U+pc_delta),54);
    uint32_t t1=(c->d[6]&0xFFFFU);
    MULS(c,&c->d[0],t1,(0xCB42U+pc_delta)); if(c->fault) return;
    }
    /* 00CB44: asrl #5,%d0 */
    { STEP(c,(0xCB44U+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CB46: addl %a2@(4),%d0 */
    { STEP(c,(0xCB46U+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CB4A: asrl #6,%d0 */
    { STEP(c,(0xCB4AU+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CB4C: movel #65536,%d1 */
    { STEP(c,(0xCB4CU+pc_delta),12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB52: tstw %d0 */
    { STEP(c,(0xCB52U+pc_delta),4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CB54: beqw 0xccb4 */
    { STEP(c,(0xCB54U+pc_delta),10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB58: divsw %d0,%d1 */
    { STEP(c,(0xCB58U+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,(0xCB58U+pc_delta)); if(c->fault) return;
    }
    /* 00CB5A: bvsw 0xccb4 */
    { STEP(c,(0xCB5AU+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB5E: movew %d1,%a3@(12) */
    { STEP(c,(0xCB5EU+pc_delta),12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CB62: clrw %fp@(-29092) */
    { STEP(c,(0xCB62U+pc_delta),16);
    WR16(c,(c->a[6]+(uint32_t)(-29092+fp_delta)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CB66: movew %d6,%fp@(-29090) */
    { STEP(c,(0xCB66U+pc_delta),12);
    uint32_t t1=(c->d[6]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29090+fp_delta)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CB6A: jmp %a5@ */
    { STEP(c,(0xCB6AU+pc_delta),8);
    if(!c->a[5]){FAULT(c,c->last_pc,0);return;}
    *continuation=c->a[5]; return;
    }
L_00CB6C: /* movel %a3@(8),%d0 */
    { STEP(c,(0xCB6CU+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB70: cmpl %a3@(4),%d0 */
    { STEP(c,(0xCB70U+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    (void)SUB_FLAGS(c,t2,t1,4,0);
    }
    /* 00CB74: bgew 0xcc02 */
    { STEP(c,(0xCB74U+pc_delta),10);
    if(CC_GE(c)) goto L_00CC02;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB78: movel %a2@(4),%d0 */
    { STEP(c,(0xCB78U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB7C: addl %a2@(8),%d0 */
    { STEP(c,(0xCB7CU+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CB80: movel %d0,%d6 */
    { STEP(c,(0xCB80U+pc_delta),4);
    uint32_t t1=c->d[0];
    c->d[6]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB82: movel %a3@(4),%d1 */
    { STEP(c,(0xCB82U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CB86: addl %a3@(8),%d1 */
    { STEP(c,(0xCB86U+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CB8A: subl %d1,%d0 */
    { STEP(c,(0xCB8AU+pc_delta),8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CB8C: asrl #8,%d0 */
    { STEP(c,(0xCB8CU+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CB8E: tstw %d0 */
    { STEP(c,(0xCB8EU+pc_delta),4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CB90: beqw 0xccb4 */
    { STEP(c,(0xCB90U+pc_delta),10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB94: divsw %d0,%d6 */
    { STEP(c,(0xCB94U+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[6],t1,(0xCB94U+pc_delta)); if(c->fault) return;
    }
    /* 00CB96: bvsw 0xccb4 */
    { STEP(c,(0xCB96U+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CB9A: clrw %a2@(14) */
    { STEP(c,(0xCB9AU+pc_delta),16);
    WR16(c,(c->a[2]+(uint32_t)(14)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CB9E: movel %a3@(4),%d0 */
    { STEP(c,(0xCB9EU+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CBA2: subl %a2@(4),%d0 */
    { STEP(c,(0xCBA2U+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CBA6: asrl #3,%d0 */
    { STEP(c,(0xCBA6U+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CBA8: mulsw %d6,%d0 */
    { STEP(c,(0xCBA8U+pc_delta),54);
    uint32_t t1=(c->d[6]&0xFFFFU);
    MULS(c,&c->d[0],t1,(0xCBA8U+pc_delta)); if(c->fault) return;
    }
    /* 00CBAA: asrl #5,%d0 */
    { STEP(c,(0xCBAAU+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CBAC: addl %a2@(4),%d0 */
L_00CBAC:
    { STEP(c,(0xCBACU+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CBB0: asrl #6,%d0 */
    { STEP(c,(0xCBB0U+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CBB2: movel #65536,%d1 */
    { STEP(c,(0xCBB2U+pc_delta),12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CBB8: tstw %d0 */
    { STEP(c,(0xCBB8U+pc_delta),4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CBBA: beqw 0xccb4 */
    { STEP(c,(0xCBBAU+pc_delta),10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CBBE: divsw %d0,%d1 */
    { STEP(c,(0xCBBEU+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,(0xCBBEU+pc_delta)); if(c->fault) return;
    }
    /* 00CBC0: bvsw 0xccb4 */
L_00CBC0:
    { STEP(c,(0xCBC0U+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CBC4: movew %d1,%a2@(12) */
    { STEP(c,(0xCBC4U+pc_delta),12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CBC8: movel %a3@(4),%d0 */
    { STEP(c,(0xCBC8U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CBCC: movel %a3@(8),%d1 */
L_00CBCC:
    { STEP(c,(0xCBCCU+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CBD0: asrl #6,%d0 */
    { STEP(c,(0xCBD0U+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CBD2: tstw %d0 */
    { STEP(c,(0xCBD2U+pc_delta),4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CBD4: beqw 0xccb4 */
    { STEP(c,(0xCBD4U+pc_delta),10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CBD8: divsw %d0,%d1 */
    { STEP(c,(0xCBD8U+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,(0xCBD8U+pc_delta)); if(c->fault) return;
    }
    /* 00CBDA: bvsw 0xccb4 */
    { STEP(c,(0xCBDAU+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CBDE: addiw #64,%d1 */
    { STEP(c,(0xCBDEU+pc_delta),8);
    uint32_t t1=0x40U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CBE2: movew %d1,%a3@(14) */
    { STEP(c,(0xCBE2U+pc_delta),12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CBE6: movel #65536,%d1 */
    { STEP(c,(0xCBE6U+pc_delta),12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CBEC: divsw %d0,%d1 */
    { STEP(c,(0xCBECU+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,(0xCBECU+pc_delta)); if(c->fault) return;
    }
    /* 00CBEE: bvsw 0xccb4 */
    { STEP(c,(0xCBEEU+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CBF2: movew %d1,%a3@(12) */
    { STEP(c,(0xCBF2U+pc_delta),12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CBF6: movew #255,%fp@(-29090) */
    { STEP(c,(0xCBF6U+pc_delta),16);
    uint32_t t1=0xFFU;
    WR16(c,(c->a[6]+(uint32_t)(-29090+fp_delta)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CBFC: movew %d6,%fp@(-29092) */
    { STEP(c,(0xCBFCU+pc_delta),12);
    uint32_t t1=(c->d[6]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29092+fp_delta)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CC00: jmp %a5@ */
L_00CC00:
    { STEP(c,(0xCC00U+pc_delta),8);
    if(!c->a[5]){FAULT(c,c->last_pc,0);return;}
    *continuation=c->a[5]; return;
    }
L_00CC02: /* movel #-1,%a3@ */
    { STEP(c,(0xCC02U+pc_delta),20);
    uint32_t t1=0xFFFFFFFFU;
    WR32(c,c->a[3],t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC08: movel %a2@(4),%d0 */
    { STEP(c,(0xCC08U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC0C: addl %a2@(8),%d0 */
    { STEP(c,(0xCC0CU+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC10: movel %d0,%d6 */
    { STEP(c,(0xCC10U+pc_delta),4);
    uint32_t t1=c->d[0];
    c->d[6]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC12: movel %a3@(4),%d1 */
    { STEP(c,(0xCC12U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC16: addl %a3@(8),%d1 */
    { STEP(c,(0xCC16U+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CC1A: subl %d1,%d0 */
    { STEP(c,(0xCC1AU+pc_delta),8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC1C: asrl #8,%d0 */
    { STEP(c,(0xCC1CU+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC1E: tstw %d0 */
    { STEP(c,(0xCC1EU+pc_delta),4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC20: beqw 0xccb4 */
    { STEP(c,(0xCC20U+pc_delta),10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC24: divsw %d0,%d6 */
    { STEP(c,(0xCC24U+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[6],t1,(0xCC24U+pc_delta)); if(c->fault) return;
    }
    /* 00CC26: bvsw 0xccb4 */
    { STEP(c,(0xCC26U+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC2A: movel %a2@(4),%d0 */
    { STEP(c,(0xCC2AU+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC2E: subl %a2@(8),%d0 */
    { STEP(c,(0xCC2EU+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(8)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC32: movel %d0,%d5 */
    { STEP(c,(0xCC32U+pc_delta),4);
    uint32_t t1=c->d[0];
    c->d[5]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC34: movel %a3@(4),%d1 */
    { STEP(c,(0xCC34U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC38: subl %a3@(8),%d1 */
    { STEP(c,(0xCC38U+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(8)));
    uint32_t t2=c->d[1];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CC3C: subl %d1,%d0 */
    { STEP(c,(0xCC3CU+pc_delta),8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC3E: asrl #8,%d0 */
    { STEP(c,(0xCC3EU+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],8U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC40: tstw %d0 */
    { STEP(c,(0xCC40U+pc_delta),4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC42: beqw 0xccb4 */
    { STEP(c,(0xCC42U+pc_delta),10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC46: divsw %d0,%d5 */
    { STEP(c,(0xCC46U+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[5],t1,(0xCC46U+pc_delta)); if(c->fault) return;
    }
    /* 00CC48: bvsw 0xccb4 */
    { STEP(c,(0xCC48U+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC4C: clrw %a2@(14) */
    { STEP(c,(0xCC4CU+pc_delta),16);
    WR16(c,(c->a[2]+(uint32_t)(14)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CC50: movel %a3@(4),%d0 */
    { STEP(c,(0xCC50U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC54: subl %a2@(4),%d0 */
    { STEP(c,(0xCC54U+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC58: asrl #3,%d0 */
    { STEP(c,(0xCC58U+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC5A: mulsw %d6,%d0 */
    { STEP(c,(0xCC5AU+pc_delta),54);
    uint32_t t1=(c->d[6]&0xFFFFU);
    MULS(c,&c->d[0],t1,(0xCC5AU+pc_delta)); if(c->fault) return;
    }
    /* 00CC5C: asrl #5,%d0 */
    { STEP(c,(0xCC5CU+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC5E: addl %a2@(4),%d0 */
    { STEP(c,(0xCC5EU+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC62: asrl #6,%d0 */
    { STEP(c,(0xCC62U+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC64: movel #65536,%d1 */
    { STEP(c,(0xCC64U+pc_delta),12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC6A: tstw %d0 */
    { STEP(c,(0xCC6AU+pc_delta),4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC6C: beqw 0xccb4 */
    { STEP(c,(0xCC6CU+pc_delta),10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC70: divsw %d0,%d1 */
    { STEP(c,(0xCC70U+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,(0xCC70U+pc_delta)); if(c->fault) return;
    }
    /* 00CC72: bvsw 0xccb4 */
    { STEP(c,(0xCC72U+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CC76: movew %d1,%a2@(12) */
    { STEP(c,(0xCC76U+pc_delta),12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[2]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CC7A: movew #127,%a3@(14) */
    { STEP(c,(0xCC7AU+pc_delta),16);
    uint32_t t1=0x7FU;
    WR16(c,(c->a[3]+(uint32_t)(14)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CC80: movel %a3@(4),%d0 */
    { STEP(c,(0xCC80U+pc_delta),16);
    uint32_t t1=RD32(c,(c->a[3]+(uint32_t)(4)));
    c->d[0]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC84: subl %a2@(4),%d0 */
    { STEP(c,(0xCC84U+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC88: asrl #3,%d0 */
    { STEP(c,(0xCC88U+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],3U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC8A: mulsw %d5,%d0 */
    { STEP(c,(0xCC8AU+pc_delta),54);
    uint32_t t1=(c->d[5]&0xFFFFU);
    MULS(c,&c->d[0],t1,(0xCC8AU+pc_delta)); if(c->fault) return;
    }
    /* 00CC8C: asrl #5,%d0 */
    { STEP(c,(0xCC8CU+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC8E: addl %a2@(4),%d0 */
    { STEP(c,(0xCC8EU+pc_delta),18);
    uint32_t t1=RD32(c,(c->a[2]+(uint32_t)(4)));
    uint32_t t2=c->d[0];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[0]=(uint32_t)(t3);
    }
    /* 00CC92: asrl #6,%d0 */
    { STEP(c,(0xCC92U+pc_delta),8);
    uint32_t t1=SHIFT_ASR(c,c->d[0],6U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 00CC94: movel #65536,%d1 */
    { STEP(c,(0xCC94U+pc_delta),12);
    uint32_t t1=0x10000U;
    c->d[1]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00CC9A: tstw %d0 */
    { STEP(c,(0xCC9AU+pc_delta),4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00CC9C: beqw 0xccb4 */
    { STEP(c,(0xCC9CU+pc_delta),10);
    if(CC_EQ(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CCA0: divsw %d0,%d1 */
    { STEP(c,(0xCCA0U+pc_delta),140);
    uint32_t t1=(c->d[0]&0xFFFFU);
    DIVS(c,&c->d[1],t1,(0xCCA0U+pc_delta)); if(c->fault) return;
    }
    /* 00CCA2: bvsw 0xccb4 */
    { STEP(c,(0xCCA2U+pc_delta),10);
    if(CC_VS(c)) goto L_00CCB4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CCA6: movew %d1,%a3@(12) */
    { STEP(c,(0xCCA6U+pc_delta),12);
    uint32_t t1=(c->d[1]&0xFFFFU);
    WR16(c,(c->a[3]+(uint32_t)(12)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CCAA: movew %d6,%fp@(-29092) */
L_00CCAA:
    { STEP(c,(0xCCAAU+pc_delta),12);
    uint32_t t1=(c->d[6]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29092+fp_delta)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CCAE: movew %d5,%fp@(-29090) */
    { STEP(c,(0xCCAEU+pc_delta),12);
    uint32_t t1=(c->d[5]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29090+fp_delta)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CCB2: jmp %a5@ */
    { STEP(c,(0xCCB2U+pc_delta),8);
    if(!c->a[5]){FAULT(c,c->last_pc,0);return;}
    *continuation=c->a[5]; return;
    }
L_00CCB4: /* rts  */
    { STEP(c,(0xCCB4U+pc_delta),16);
    c->a[7]+=4; return;
    }
}
#endif
