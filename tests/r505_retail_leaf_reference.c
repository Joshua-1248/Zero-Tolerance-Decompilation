/* Independent unmodified R504 source bodies for equivalence tests. */
#include "native_m68k_rt_r158.h"
void r505_retail_002728(ZTCpu *c) {
    goto L_002728;
L_002728: /* moveb %d2,%d0 */
    { STEP(c,0x2728U,4);
    uint32_t t1=(c->d[2]&0xFFU);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00272A: bras 0x2734 */
    { STEP(c,0x272AU,10);
    goto L_002734;
    }
L_002734: /* movew #1024,%d0 */
    { STEP(c,0x2734U,8);
    uint32_t t1=0x400U;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 002738: addiw #176,%d1 */
    { STEP(c,0x2738U,8);
    uint32_t t1=0xB0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00273C: addiw #224,%d2 */
    { STEP(c,0x273CU,8);
    uint32_t t1=0xE0U;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 002740: rts  */
    { STEP(c,0x2740U,16);
    c->a[7]+=4; return;
    }
}
void r505_retail_00D7C0(ZTCpu *c) {
    goto L_00D7C0;
L_00D7C0: /* tstw %d0 */
    { STEP(c,0xD7C0U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00D7C2: bpls 0xd7c6 */
    { STEP(c,0xD7C2U,10);
    if(CC_PL(c)) goto L_00D7C6;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00D7C4: negw %d0 */
    { STEP(c,0xD7C4U,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=SUB_FLAGS(c,0U,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t2)&0xFFFFU);
    }
L_00D7C6: /* tstw %d1 */
    { STEP(c,0xD7C6U,4);
    FLAGS_NZ(c,(c->d[1]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00D7C8: bpls 0xd7cc */
    { STEP(c,0xD7C8U,10);
    if(CC_PL(c)) goto L_00D7CC;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00D7CA: negw %d1 */
    { STEP(c,0xD7CAU,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=SUB_FLAGS(c,0U,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t2)&0xFFFFU);
    }
L_00D7CC: /* movew %d0,%d2 */
    { STEP(c,0xD7CCU,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00D7CE: cmpw %d1,%d2 */
    { STEP(c,0xD7CEU,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00D7D0: bccs 0xd7d4 */
    { STEP(c,0xD7D0U,10);
    if(CC_CC(c)) goto L_00D7D4;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00D7D2: movew %d1,%d2 */
    { STEP(c,0xD7D2U,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00D7D4: /* addw %d1,%d0 */
    { STEP(c,0xD7D4U,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00D7D6: addw %d2,%d0 */
    { STEP(c,0xD7D6U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00D7D8: asrw #1,%d0 */
    { STEP(c,0xD7D8U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),1U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00D7DA: rts  */
    { STEP(c,0xD7DAU,16);
    c->a[7]+=4; return;
    }
}
void r505_retail_01F6FE(ZTCpu *c) {
    goto L_01F6FE;
L_01F6FE: /* asll #1,%d0 */
    { STEP(c,0x1F6FEU,8);
    uint32_t t1=SHIFT_ASL(c,c->d[0],1U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 01F700: asll #1,%d2 */
    { STEP(c,0x1F700U,8);
    uint32_t t1=SHIFT_ASL(c,c->d[2],1U,4);
    c->d[2]=(uint32_t)(t1);
    }
    /* 01F702: muluw %d1,%d2 */
    { STEP(c,0x1F702U,54);
    uint32_t t1=(c->d[1]&0xFFFFU);
    MULU(c,&c->d[2],t1,0x1F702U); if(c->fault) return;
    }
    /* 01F704: addl %d0,%d2 */
    { STEP(c,0x1F704U,8);
    uint32_t t1=c->d[0];
    uint32_t t2=c->d[2];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[2]=(uint32_t)(t3);
    }
    /* 01F706: moveal %d2,%a1 */
    { STEP(c,0x1F706U,4);
    uint32_t t1=c->d[2];
    c->a[1]=(uint32_t)(t1);
    }
    /* 01F708: rts  */
    { STEP(c,0x1F708U,16);
    c->a[7]+=4; return;
    }
}
