/* Unmodified retail C bodies for differential test. */

#include "bzt_render_leaves.h"

static void ref_01F610(ZTCpu *c) {
    goto L_01F610;
L_01F610: /* movel #-1073741824,0xc00004 */
    { STEP(c,0x1F610U,28);
    uint32_t t1=0xC0000000U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F61A: movew #63,%d0 */
    { STEP(c,0x1F61AU,8);
    uint32_t t1=0x3FU;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_01F61E: /* movew #0,0xc00000 */
    { STEP(c,0x1F61EU,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F626: dbf %d0,0x1f61e */
    { STEP(c,0x1F626U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[0]-1); c->d[0]=(c->d[0]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F61E; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F62A: rts  */
    { STEP(c,0x1F62AU,16);
    c->a[7]+=4; return;
    }
}

static void ref_01F62C(ZTCpu *c) {
    goto L_01F62C;
L_01F62C: /* movel #1073741824,0xc00004 */
    { STEP(c,0x1F62CU,28);
    uint32_t t1=0x40000000U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F636: movew #32767,%d0 */
    { STEP(c,0x1F636U,8);
    uint32_t t1=0x7FFFU;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_01F63A: /* movew #0,0xc00000 */
    { STEP(c,0x1F63AU,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F642: dbf %d0,0x1f63a */
    { STEP(c,0x1F642U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[0]-1); c->d[0]=(c->d[0]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F63A; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F646: rts  */
    { STEP(c,0x1F646U,16);
    c->a[7]+=4; return;
    }
}

static void ref_01F648(ZTCpu *c) {
    goto L_01F648;
L_01F648: /* andil #3,%d0 */
    { STEP(c,0x1F648U,16);
    uint32_t t1=0x3U;
    uint32_t t2=c->d[0];
    uint32_t t3=t2&t1;
    c->d[0]=(uint32_t)(t3);
    FLAGS_NZ(c,t3,4); c->v=0; c->cf=0;
    }
    /* 01F64E: lsll #5,%d0 */
    { STEP(c,0x1F64EU,8);
    uint32_t t1=SHIFT_LSL(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 01F650: oriw #-16384,%d0 */
    { STEP(c,0x1F650U,8);
    uint32_t t1=0xC000U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01F654: swap %d0 */
    { STEP(c,0x1F654U,4);
    c->d[0]=(c->d[0]>>16)|(c->d[0]<<16); FLAGS_NZ(c,c->d[0],4); c->v=0; c->cf=0;
    }
    /* 01F656: movel %d0,0xc00004 */
    { STEP(c,0x1F656U,20);
    uint32_t t1=c->d[0];
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F65C: movew #15,%d0 */
    { STEP(c,0x1F65CU,8);
    uint32_t t1=0xFU;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_01F660: /* movew %a0@+,0xc00000 */
    { STEP(c,0x1F660U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD16(c,t1);
    c->a[0]+=2;
    WR16(c,0xC00000U,t2);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 01F666: dbf %d0,0x1f660 */
    { STEP(c,0x1F666U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[0]-1); c->d[0]=(c->d[0]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F660; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F66A: rts  */
    { STEP(c,0x1F66AU,16);
    c->a[7]+=4; return;
    }
}

static void ref_01F66C(ZTCpu *c) {
    goto L_01F66C;
L_01F66C: /* andil #65535,%d0 */
    { STEP(c,0x1F66CU,16);
    uint32_t t1=0xFFFFU;
    uint32_t t2=c->d[0];
    uint32_t t3=t2&t1;
    c->d[0]=(uint32_t)(t3);
    FLAGS_NZ(c,t3,4); c->v=0; c->cf=0;
    }
    /* 01F672: andil #65535,%d1 */
    { STEP(c,0x1F672U,16);
    uint32_t t1=0xFFFFU;
    uint32_t t2=c->d[1];
    uint32_t t3=t2&t1;
    c->d[1]=(uint32_t)(t3);
    FLAGS_NZ(c,t3,4); c->v=0; c->cf=0;
    }
    /* 01F678: lsll #7,%d0 */
    { STEP(c,0x1F678U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[0],7U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 01F67A: lsrw #2,%d0 */
    { STEP(c,0x1F67AU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[0]&0xFFFFU),2U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01F67C: swap %d0 */
    { STEP(c,0x1F67CU,4);
    c->d[0]=(c->d[0]>>16)|(c->d[0]<<16); FLAGS_NZ(c,c->d[0],4); c->v=0; c->cf=0;
    }
    /* 01F67E: bset #30,%d0 */
    { STEP(c,0x1F67EU,10);
    {unsigned b=(0x1EU&31U); c->z=((c->d[0]>>b)&1U)==0;
    c->d[0]|=1U<<b;
    }
    }
    /* 01F682: movel %d0,0xc00004 */
    { STEP(c,0x1F682U,20);
    uint32_t t1=c->d[0];
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F688: lsll #3,%d1 */
    { STEP(c,0x1F688U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[1],3U,4);
    c->d[1]=(uint32_t)(t1);
    }
    /* 01F68A: subqw #1,%d1 */
    { STEP(c,0x1F68AU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_01F68C: /* movel %a0@+,0xc00000 */
    { STEP(c,0x1F68CU,28);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,0xC00000U,t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 01F692: dbf %d1,0x1f68c */
    { STEP(c,0x1F692U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[1]-1); c->d[1]=(c->d[1]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F68C; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F696: rts  */
    { STEP(c,0x1F696U,16);
    c->a[7]+=4; return;
    }
}

static void ref_01F698(ZTCpu *c) {
    goto L_01F698;
L_01F698: /* movel #1073741840,0xc00004 */
    { STEP(c,0x1F698U,28);
    uint32_t t1=0x40000010U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F6A2: movew %d0,0xc00000 */
    { STEP(c,0x1F6A2U,16);
    uint32_t t1=(c->d[0]&0xFFFFU);
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F6A8: rts  */
    { STEP(c,0x1F6A8U,16);
    c->a[7]+=4; return;
    }
}

static void ref_01F6AA(ZTCpu *c) {
    goto L_01F6AA;
L_01F6AA: /* movel #1073872912,0xc00004 */
    { STEP(c,0x1F6AAU,28);
    uint32_t t1=0x40020010U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F6B4: movew %d0,0xc00000 */
    { STEP(c,0x1F6B4U,16);
    uint32_t t1=(c->d[0]&0xFFFFU);
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F6BA: rts  */
    { STEP(c,0x1F6BAU,16);
    c->a[7]+=4; return;
    }
}

static void ref_01F70A(ZTCpu *c) {
    goto L_01F70A;
L_01F70A: /* subqw #1,%d0 */
    { STEP(c,0x1F70AU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 01F70C: subqw #1,%d1 */
    { STEP(c,0x1F70CU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 01F70E: asll #1,%d2 */
    { STEP(c,0x1F70EU,8);
    uint32_t t1=SHIFT_ASL(c,c->d[2],1U,4);
    c->d[2]=(uint32_t)(t1);
    }
L_01F710: /* movel %a1,%d4 */
    { STEP(c,0x1F710U,4);
    uint32_t t1=c->a[1];
    c->d[4]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F712: lsll #2,%d4 */
    { STEP(c,0x1F712U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],2U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 01F714: lsrw #2,%d4 */
    { STEP(c,0x1F714U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[4]&0xFFFFU),2U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01F716: swap %d4 */
    { STEP(c,0x1F716U,4);
    c->d[4]=(c->d[4]>>16)|(c->d[4]<<16); FLAGS_NZ(c,c->d[4],4); c->v=0; c->cf=0;
    }
    /* 01F718: bset #30,%d4 */
    { STEP(c,0x1F718U,10);
    {unsigned b=(0x1EU&31U); c->z=((c->d[4]>>b)&1U)==0;
    c->d[4]|=1U<<b;
    }
    }
    /* 01F71C: andil #2147418115,%d4 */
    { STEP(c,0x1F71CU,16);
    uint32_t t1=0x7FFF0003U;
    uint32_t t2=c->d[4];
    uint32_t t3=t2&t1;
    c->d[4]=(uint32_t)(t3);
    FLAGS_NZ(c,t3,4); c->v=0; c->cf=0;
    }
    /* 01F722: movel %d4,0xc00004 */
    { STEP(c,0x1F722U,20);
    uint32_t t1=c->d[4];
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F728: addal %d2,%a1 */
    { STEP(c,0x1F728U,8);
    uint32_t t1=c->d[2];
    c->a[1]+=t1;
    }
    /* 01F72A: movel %d0,%d5 */
    { STEP(c,0x1F72AU,4);
    uint32_t t1=c->d[0];
    c->d[5]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
L_01F72C: /* movew %a0@+,%d4 */
    { STEP(c,0x1F72CU,8);
    uint32_t t1=c->a[0];
    uint32_t t2=RD16(c,t1);
    c->a[0]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 01F72E: addw %d3,%d4 */
    { STEP(c,0x1F72EU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 01F730: movew %d4,0xc00000 */
    { STEP(c,0x1F730U,16);
    uint32_t t1=(c->d[4]&0xFFFFU);
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F736: dbf %d5,0x1f72c */
    { STEP(c,0x1F736U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[5]-1); c->d[5]=(c->d[5]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F72C; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F73A: dbf %d1,0x1f710 */
    { STEP(c,0x1F73AU,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[1]-1); c->d[1]=(c->d[1]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F710; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F73E: rts  */
    { STEP(c,0x1F73EU,16);
    c->a[7]+=4; return;
    }
}

static void ref_01F750(ZTCpu *c) {
    goto L_01F750;
L_01F750: /* subqw #1,%d1 */
    { STEP(c,0x1F750U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_01F752: /* movew %d0,0xc00000 */
    { STEP(c,0x1F752U,16);
    uint32_t t1=(c->d[0]&0xFFFFU);
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F758: dbf %d1,0x1f752 */
    { STEP(c,0x1F758U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[1]-1); c->d[1]=(c->d[1]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F752; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F75C: rts  */
    { STEP(c,0x1F75CU,16);
    c->a[7]+=4; return;
    }
}

static void ref_01F84E(ZTCpu *c) {
    goto L_01F84E;
L_01F84E: /* movew %d0,%sp@- */
    { STEP(c,0x1F84EU,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->a[7]-=2;
    uint32_t t2=c->a[7];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F850: movew #7,%d0 */
    { STEP(c,0x1F850U,8);
    uint32_t t1=0x7U;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_01F854: /* movel %a0@+,%a1@+ */
    { STEP(c,0x1F854U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    uint32_t t3=c->a[1];
    WR32(c,t3,t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    c->a[1]+=4;
    }
    /* 01F856: dbf %d0,0x1f854 */
    { STEP(c,0x1F856U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[0]-1); c->d[0]=(c->d[0]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F854; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F85A: movew %sp@+,%d0 */
    { STEP(c,0x1F85AU,8);
    uint32_t t1=c->a[7];
    uint32_t t2=RD16(c,t1);
    c->a[7]+=2;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 01F85C: rts  */
    { STEP(c,0x1F85CU,16);
    c->a[7]+=4; return;
    }
}

static void ref_00BFE2(ZTCpu *c) {
    goto L_00BFE2;
L_00BFE2: /* addqw #1,%a0 */
    { STEP(c,0xBFE2U,8);
    uint32_t t1=0x1U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BFE4: addqw #1,%d0 */
    { STEP(c,0xBFE4U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BFE6: addw %a4@,%d2 */
    { STEP(c,0xBFE6U,8);
    uint32_t t1=RD16(c,c->a[4]);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BFE8: cmpw %d7,%d2 */
    { STEP(c,0xBFE8U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00BFEA: blss 0xbff8 */
    { STEP(c,0xBFEAU,10);
    if(CC_LS(c)) goto L_00BFF8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BFEC: movew %d2,%d3 */
    { STEP(c,0xBFECU,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00BFEE: andw %d7,%d2 */
    { STEP(c,0xBFEEU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00BFF0: lsrw #8,%d3 */
    { STEP(c,0xBFF0U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BFF2: addw %d3,%d1 */
    { STEP(c,0xBFF2U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BFF4: lslw #5,%d3 */
    { STEP(c,0xBFF4U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BFF6: addaw %d3,%a0 */
    { STEP(c,0xBFF6U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00BFF8: /* rts  */
    { STEP(c,0xBFF8U,16);
    c->a[7]+=4; return;
    }
}

static void ref_00BFFA(ZTCpu *c) {
    goto L_00BFFA;
L_00BFFA: /* addaw #32,%a1 */
    { STEP(c,0xBFFAU,12);
    uint32_t t1=0x20U;
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BFFE: addqw #1,%d5 */
    { STEP(c,0xBFFEU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C000: addw %a4@(2),%d6 */
    { STEP(c,0xC000U,12);
    uint32_t t1=RD16(c,(c->a[4]+(uint32_t)(2)));
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C004: cmpw %d7,%d6 */
    { STEP(c,0xC004U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C006: blss 0xc012 */
    { STEP(c,0xC006U,10);
    if(CC_LS(c)) goto L_00C012;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C008: movew %d6,%d3 */
    { STEP(c,0xC008U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C00A: andw %d7,%d6 */
    { STEP(c,0xC00AU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C00C: lsrw #8,%d3 */
    { STEP(c,0xC00CU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C00E: addw %d3,%d4 */
    { STEP(c,0xC00EU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C010: addaw %d3,%a1 */
    { STEP(c,0xC010U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00C012: /* rts  */
    { STEP(c,0xC012U,16);
    c->a[7]+=4; return;
    }
}

static void ref_00C1DE(ZTCpu *c) {
    goto L_00C1DE;
L_00C1DE: /* addqw #1,%a0 */
    { STEP(c,0xC1DEU,8);
    uint32_t t1=0x1U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C1E0: addqw #1,%d0 */
    { STEP(c,0xC1E0U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C1E2: addw %a4@,%d2 */
    { STEP(c,0xC1E2U,8);
    uint32_t t1=RD16(c,c->a[4]);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C1E4: cmpw %d7,%d2 */
    { STEP(c,0xC1E4U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C1E6: blss 0xc1f4 */
    { STEP(c,0xC1E6U,10);
    if(CC_LS(c)) goto L_00C1F4;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C1E8: movew %d2,%d3 */
    { STEP(c,0xC1E8U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C1EA: andw %d7,%d2 */
    { STEP(c,0xC1EAU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C1EC: lsrw #8,%d3 */
    { STEP(c,0xC1ECU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C1EE: subw %d3,%d1 */
    { STEP(c,0xC1EEU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C1F0: lslw #5,%d3 */
    { STEP(c,0xC1F0U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C1F2: subaw %d3,%a0 */
    { STEP(c,0xC1F2U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00C1F4: /* rts  */
    { STEP(c,0xC1F4U,16);
    c->a[7]+=4; return;
    }
}

static void ref_00C1F6(ZTCpu *c) {
    goto L_00C1F6;
L_00C1F6: /* subaw #32,%a1 */
    { STEP(c,0xC1F6U,12);
    uint32_t t1=0x20U;
    c->a[1]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C1FA: subqw #1,%d5 */
    { STEP(c,0xC1FAU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C1FC: addw %a4@(2),%d6 */
    { STEP(c,0xC1FCU,12);
    uint32_t t1=RD16(c,(c->a[4]+(uint32_t)(2)));
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C200: cmpw %d7,%d6 */
    { STEP(c,0xC200U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C202: blss 0xc20e */
    { STEP(c,0xC202U,10);
    if(CC_LS(c)) goto L_00C20E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C204: movew %d6,%d3 */
    { STEP(c,0xC204U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C206: andw %d7,%d6 */
    { STEP(c,0xC206U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C208: lsrw #8,%d3 */
    { STEP(c,0xC208U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C20A: addw %d3,%d4 */
    { STEP(c,0xC20AU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C20C: addaw %d3,%a1 */
    { STEP(c,0xC20CU,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00C20E: /* rts  */
    { STEP(c,0xC20EU,16);
    c->a[7]+=4; return;
    }
}

static void ref_00C3DA(ZTCpu *c) {
    goto L_00C3DA;
L_00C3DA: /* subqw #1,%a0 */
    { STEP(c,0xC3DAU,8);
    uint32_t t1=0x1U;
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C3DC: subqw #1,%d0 */
    { STEP(c,0xC3DCU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C3DE: addw %a4@,%d2 */
    { STEP(c,0xC3DEU,8);
    uint32_t t1=RD16(c,c->a[4]);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C3E0: cmpw %d7,%d2 */
    { STEP(c,0xC3E0U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C3E2: blss 0xc3f0 */
    { STEP(c,0xC3E2U,10);
    if(CC_LS(c)) goto L_00C3F0;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C3E4: movew %d2,%d3 */
    { STEP(c,0xC3E4U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C3E6: andw %d7,%d2 */
    { STEP(c,0xC3E6U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C3E8: lsrw #8,%d3 */
    { STEP(c,0xC3E8U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C3EA: subw %d3,%d1 */
    { STEP(c,0xC3EAU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C3EC: lslw #5,%d3 */
    { STEP(c,0xC3ECU,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C3EE: subaw %d3,%a0 */
    { STEP(c,0xC3EEU,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00C3F0: /* rts  */
    { STEP(c,0xC3F0U,16);
    c->a[7]+=4; return;
    }
}

static void ref_00C3F2(ZTCpu *c) {
    goto L_00C3F2;
L_00C3F2: /* subaw #32,%a1 */
    { STEP(c,0xC3F2U,12);
    uint32_t t1=0x20U;
    c->a[1]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C3F6: subqw #1,%d5 */
    { STEP(c,0xC3F6U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C3F8: addw %a4@(2),%d6 */
    { STEP(c,0xC3F8U,12);
    uint32_t t1=RD16(c,(c->a[4]+(uint32_t)(2)));
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C3FC: cmpw %d7,%d6 */
    { STEP(c,0xC3FCU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C3FE: blss 0xc40a */
    { STEP(c,0xC3FEU,10);
    if(CC_LS(c)) goto L_00C40A;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C400: movew %d6,%d3 */
    { STEP(c,0xC400U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C402: andw %d7,%d6 */
    { STEP(c,0xC402U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C404: lsrw #8,%d3 */
    { STEP(c,0xC404U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C406: subw %d3,%d4 */
    { STEP(c,0xC406U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C408: subaw %d3,%a1 */
    { STEP(c,0xC408U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[1]-=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00C40A: /* rts  */
    { STEP(c,0xC40AU,16);
    c->a[7]+=4; return;
    }
}

static void ref_00C5D6(ZTCpu *c) {
    goto L_00C5D6;
L_00C5D6: /* subqw #1,%a0 */
    { STEP(c,0xC5D6U,8);
    uint32_t t1=0x1U;
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C5D8: subqw #1,%d0 */
    { STEP(c,0xC5D8U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C5DA: addw %a4@,%d2 */
    { STEP(c,0xC5DAU,8);
    uint32_t t1=RD16(c,c->a[4]);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C5DC: cmpw %d7,%d2 */
    { STEP(c,0xC5DCU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C5DE: blss 0xc5ec */
    { STEP(c,0xC5DEU,10);
    if(CC_LS(c)) goto L_00C5EC;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C5E0: movew %d2,%d3 */
    { STEP(c,0xC5E0U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C5E2: andw %d7,%d2 */
    { STEP(c,0xC5E2U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C5E4: lsrw #8,%d3 */
    { STEP(c,0xC5E4U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C5E6: addw %d3,%d1 */
    { STEP(c,0xC5E6U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C5E8: lslw #5,%d3 */
    { STEP(c,0xC5E8U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C5EA: addaw %d3,%a0 */
    { STEP(c,0xC5EAU,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00C5EC: /* rts  */
    { STEP(c,0xC5ECU,16);
    c->a[7]+=4; return;
    }
}

static void ref_00C5EE(ZTCpu *c) {
    goto L_00C5EE;
L_00C5EE: /* addaw #32,%a1 */
    { STEP(c,0xC5EEU,12);
    uint32_t t1=0x20U;
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C5F2: addqw #1,%d5 */
    { STEP(c,0xC5F2U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C5F4: addw %a4@(2),%d6 */
    { STEP(c,0xC5F4U,12);
    uint32_t t1=RD16(c,(c->a[4]+(uint32_t)(2)));
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C5F8: cmpw %d7,%d6 */
    { STEP(c,0xC5F8U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C5FA: blss 0xc606 */
    { STEP(c,0xC5FAU,10);
    if(CC_LS(c)) goto L_00C606;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C5FC: movew %d6,%d3 */
    { STEP(c,0xC5FCU,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C5FE: andw %d7,%d6 */
    { STEP(c,0xC5FEU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C600: lsrw #8,%d3 */
    { STEP(c,0xC600U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C602: subw %d3,%d4 */
    { STEP(c,0xC602U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C604: subaw %d3,%a1 */
    { STEP(c,0xC604U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[1]-=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00C606: /* rts  */
    { STEP(c,0xC606U,16);
    c->a[7]+=4; return;
    }
}

static void (*const references[])(ZTCpu *)={ref_01F610,ref_01F62C,ref_01F648,ref_01F66C,ref_01F698,ref_01F6AA,ref_01F70A,ref_01F750,ref_01F84E,ref_00BFE2,ref_00BFFA,ref_00C1DE,ref_00C1F6,ref_00C3DA,ref_00C3F2,ref_00C5D6,ref_00C5EE};
