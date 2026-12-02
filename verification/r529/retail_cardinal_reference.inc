/* R528 retail view blocks; test-only, stops at original RTS or face tail. */
static void ref_0(ZTCpu*c,uint32_t*next){
 goto L_00BCD6;
L_00BCD6: /* clrw %d0 */
    { STEP(c,0xBCD6U,4);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00BCD8: clrw %d1 */
    { STEP(c,0xBCD8U,4);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00BCDA: moveal %fp@(-29166),%a0 */
    { STEP(c,0xBCDAU,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29166)));
    c->a[0]=(uint32_t)(t1);
    }
    /* 00BCDE: moveb %a0@,%d3 */
    { STEP(c,0xBCDEU,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BCE0: beqs 0xbd00 */
    { STEP(c,0xBCE0U,10);
    if(CC_EQ(c)) goto L_00BD00;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BCE2: moveb %a5@(0,%d3:w),%d3 */
    { STEP(c,0xBCE2U,14);
    uint32_t t1=RD8(c,(c->a[5]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[3]));
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BCE6: beqs 0xbd00 */
    { STEP(c,0xBCE6U,10);
    if(CC_EQ(c)) goto L_00BD00;
    c->cycles+=-2; /* branch not taken */
    }
L_00BCE8: /* cmpib #2,%d3 */
    { STEP(c,0xBCE8U,8);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BCEC: beqs 0xbd24 */
    { STEP(c,0xBCECU,10);
    if(CC_EQ(c)) goto L_00BD24;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BCEE: cmpib #5,%d3 */
    { STEP(c,0xBCEEU,8);
    uint32_t t1=0x5U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BCF2: beqs 0xbd24 */
    { STEP(c,0xBCF2U,10);
    if(CC_EQ(c)) goto L_00BD24;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BCF4: cmpib #6,%d3 */
    { STEP(c,0xBCF4U,8);
    uint32_t t1=0x6U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BCF8: bcss 0xbd00 */
    { STEP(c,0xBCF8U,10);
    if(CC_CS(c)) goto L_00BD00;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BCFA: bsrw 0x9226 */
    { STEP(c,0xBCFAU,18);
    PUSH32(c,0xBCFEU); test_special(c); if(c->fault) return;
    }
    /* 00BCFE: bnes 0xbce8 */
    { STEP(c,0xBCFEU,10);
    if(CC_NE(c)) goto L_00BCE8;
    c->cycles+=-2; /* branch not taken */
    }
L_00BD00: /* movew #32,%d2 */
    { STEP(c,0xBD00U,8);
    uint32_t t1=0x20U;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00BD04: subaw %d2,%a0 */
    { STEP(c,0xBD04U,8);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BD06: subqw #1,%d1 */
    { STEP(c,0xBD06U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BD08: cmpw %fp@(-29132),%d1 */
    { STEP(c,0xBD08U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29132)));
    uint32_t t2=(c->d[1]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00BD0C: blts 0xbd68 */
    { STEP(c,0xBD0CU,10);
    if(CC_LT(c)) goto L_00BD68;
    c->cycles+=-2; /* branch not taken */
    }
L_00BD0E: /* moveb %a0@,%d3 */
    { STEP(c,0xBD0EU,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BD10: beqs 0xbd5e */
    { STEP(c,0xBD10U,10);
    if(CC_EQ(c)) goto L_00BD5E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BD12: moveb %a5@(0,%d3:w),%d3 */
    { STEP(c,0xBD12U,14);
    uint32_t t1=RD8(c,(c->a[5]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[3]));
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BD16: beqs 0xbd5e */
    { STEP(c,0xBD16U,10);
    if(CC_EQ(c)) goto L_00BD5E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BD18: cmpib #6,%d3 */
    { STEP(c,0xBD18U,8);
    uint32_t t1=0x6U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BD1C: bcss 0xbd24 */
    { STEP(c,0xBD1CU,10);
    if(CC_CS(c)) goto L_00BD24;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BD1E: bsrw 0x9226 */
    { STEP(c,0xBD1EU,18);
    PUSH32(c,0xBD22U); test_special(c); if(c->fault) return;
    }
    /* 00BD22: beqs 0xbd5e */
    { STEP(c,0xBD22U,10);
    if(CC_EQ(c)) goto L_00BD5E;
    c->cycles+=-2; /* branch not taken */
    }
L_00BD24: /* cmpal %fp@(-29064),%a0 */
    { STEP(c,0xBD24U,18);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29064)));
    (void)SUB_FLAGS(c,c->a[0],t1,4,0);
    }
    /* 00BD28: beqs 0xbd68 */
    { STEP(c,0xBD28U,10);
    if(CC_EQ(c)) goto L_00BD68;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BD2A: movel %a0,%fp@(-29064) */
    { STEP(c,0xBD2AU,16);
    uint32_t t1=c->a[0];
    WR32(c,(c->a[6]+(uint32_t)(-29064)),t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00BD2E: addw %fp@(-29178),%d0 */
    { STEP(c,0xBD2EU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29178)));
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BD32: lslw #8,%d0 */
    { STEP(c,0xBD32U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[0]&0xFFFFU),8U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BD34: addw %fp@(-29176),%d1 */
    { STEP(c,0xBD34U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29176)));
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BD38: lslw #8,%d1 */
    { STEP(c,0xBD38U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[1]&0xFFFFU),8U,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BD3A: clrw %d4 */
    { STEP(c,0xBD3AU,4);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00BD3C: moveb %a0@,%d4 */
    { STEP(c,0xBD3CU,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BD3E: lslw #3,%d4 */
    { STEP(c,0xBD3EU,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFFFU),3U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BD40: lea %fp@(-3130),%a2 */
    { STEP(c,0xBD40U,8);
    c->a[2]=(uint32_t)((c->a[6]+(uint32_t)(-3130)));
    }
    /* 00BD44: addaw %d4,%a2 */
    { STEP(c,0xBD44U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[2]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BD46: movel %a2,%fp@(-29076) */
    { STEP(c,0xBD46U,16);
    uint32_t t1=c->a[2];
    WR32(c,(c->a[6]+(uint32_t)(-29076)),t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00BD4A: cmpib #2,%d3 */
    { STEP(c,0xBD4AU,8);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BD4E: beqw 0xc8a8 */
    { STEP(c,0xBD4EU,10);
    if(CC_EQ(c)) { *next=0x00C8A8u; return; }
    c->cycles+=2; /* branch not taken */
    }
    /* 00BD52: cmpib #5,%d3 */
    { STEP(c,0xBD52U,8);
    uint32_t t1=0x5U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BD56: beqw 0xc910 */
    { STEP(c,0xBD56U,10);
    if(CC_EQ(c)) { *next=0x00C910u; return; }
    c->cycles+=2; /* branch not taken */
    }
    /* 00BD5A: braw 0xc748 */
    { STEP(c,0xBD5AU,10);
    { *next=0x00C748u; return; }
    }
L_00BD5E: /* subaw %d2,%a0 */
    { STEP(c,0xBD5EU,8);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BD60: subqw #1,%d1 */
    { STEP(c,0xBD60U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BD62: cmpw %fp@(-29132),%d1 */
    { STEP(c,0xBD62U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29132)));
    uint32_t t2=(c->d[1]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00BD66: bges 0xbd0e */
    { STEP(c,0xBD66U,10);
    if(CC_GE(c)) goto L_00BD0E;
    c->cycles+=-2; /* branch not taken */
    }
L_00BD68: /* rts  */
    *next=0x00BD68u; return;
}
static void ref_1(ZTCpu*c,uint32_t*next){
 goto L_00BDFE;
L_00BDFE: /* clrw %d0 */
    { STEP(c,0xBDFEU,4);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00BE00: clrw %d1 */
    { STEP(c,0xBE00U,4);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00BE02: moveal %fp@(-29166),%a0 */
    { STEP(c,0xBE02U,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29166)));
    c->a[0]=(uint32_t)(t1);
    }
    /* 00BE06: moveb %a0@,%d3 */
    { STEP(c,0xBE06U,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BE08: beqs 0xbe28 */
    { STEP(c,0xBE08U,10);
    if(CC_EQ(c)) goto L_00BE28;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BE0A: moveb %a5@(0,%d3:w),%d3 */
    { STEP(c,0xBE0AU,14);
    uint32_t t1=RD8(c,(c->a[5]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[3]));
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BE0E: beqs 0xbe28 */
    { STEP(c,0xBE0EU,10);
    if(CC_EQ(c)) goto L_00BE28;
    c->cycles+=-2; /* branch not taken */
    }
L_00BE10: /* cmpib #2,%d3 */
    { STEP(c,0xBE10U,8);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BE14: beqs 0xbe48 */
    { STEP(c,0xBE14U,10);
    if(CC_EQ(c)) goto L_00BE48;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BE16: cmpib #3,%d3 */
    { STEP(c,0xBE16U,8);
    uint32_t t1=0x3U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BE1A: beqs 0xbe48 */
    { STEP(c,0xBE1AU,10);
    if(CC_EQ(c)) goto L_00BE48;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BE1C: cmpib #6,%d3 */
    { STEP(c,0xBE1CU,8);
    uint32_t t1=0x6U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BE20: bcss 0xbe28 */
    { STEP(c,0xBE20U,10);
    if(CC_CS(c)) goto L_00BE28;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BE22: bsrw 0x9226 */
    { STEP(c,0xBE22U,18);
    PUSH32(c,0xBE26U); test_special(c); if(c->fault) return;
    }
    /* 00BE26: bnes 0xbe10 */
    { STEP(c,0xBE26U,10);
    if(CC_NE(c)) goto L_00BE10;
    c->cycles+=-2; /* branch not taken */
    }
L_00BE28: /* addqw #1,%a0 */
    { STEP(c,0xBE28U,8);
    uint32_t t1=0x1U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BE2A: addqw #1,%d0 */
    { STEP(c,0xBE2AU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BE2C: cmpw %fp@(-29128),%d0 */
    { STEP(c,0xBE2CU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29128)));
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00BE30: bgts 0xbe8c */
    { STEP(c,0xBE30U,10);
    if(CC_GT(c)) goto L_00BE8C;
    c->cycles+=-2; /* branch not taken */
    }
L_00BE32: /* moveb %a0@,%d3 */
    { STEP(c,0xBE32U,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BE34: beqs 0xbe82 */
    { STEP(c,0xBE34U,10);
    if(CC_EQ(c)) goto L_00BE82;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BE36: moveb %a5@(0,%d3:w),%d3 */
    { STEP(c,0xBE36U,14);
    uint32_t t1=RD8(c,(c->a[5]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[3]));
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BE3A: beqs 0xbe82 */
    { STEP(c,0xBE3AU,10);
    if(CC_EQ(c)) goto L_00BE82;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BE3C: cmpib #6,%d3 */
    { STEP(c,0xBE3CU,8);
    uint32_t t1=0x6U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BE40: bcss 0xbe48 */
    { STEP(c,0xBE40U,10);
    if(CC_CS(c)) goto L_00BE48;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BE42: bsrw 0x9226 */
    { STEP(c,0xBE42U,18);
    PUSH32(c,0xBE46U); test_special(c); if(c->fault) return;
    }
    /* 00BE46: beqs 0xbe82 */
    { STEP(c,0xBE46U,10);
    if(CC_EQ(c)) goto L_00BE82;
    c->cycles+=-2; /* branch not taken */
    }
L_00BE48: /* cmpal %fp@(-29064),%a0 */
    { STEP(c,0xBE48U,18);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29064)));
    (void)SUB_FLAGS(c,c->a[0],t1,4,0);
    }
    /* 00BE4C: beqs 0xbe8c */
    { STEP(c,0xBE4CU,10);
    if(CC_EQ(c)) goto L_00BE8C;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BE4E: movel %a0,%fp@(-29064) */
    { STEP(c,0xBE4EU,16);
    uint32_t t1=c->a[0];
    WR32(c,(c->a[6]+(uint32_t)(-29064)),t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00BE52: addw %fp@(-29178),%d0 */
    { STEP(c,0xBE52U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29178)));
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BE56: lslw #8,%d0 */
    { STEP(c,0xBE56U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[0]&0xFFFFU),8U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BE58: addw %fp@(-29176),%d1 */
    { STEP(c,0xBE58U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29176)));
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BE5C: lslw #8,%d1 */
    { STEP(c,0xBE5CU,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[1]&0xFFFFU),8U,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BE5E: clrw %d4 */
    { STEP(c,0xBE5EU,4);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00BE60: moveb %a0@,%d4 */
    { STEP(c,0xBE60U,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BE62: lslw #3,%d4 */
    { STEP(c,0xBE62U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFFFU),3U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BE64: lea %fp@(-3130),%a2 */
    { STEP(c,0xBE64U,8);
    c->a[2]=(uint32_t)((c->a[6]+(uint32_t)(-3130)));
    }
    /* 00BE68: addaw %d4,%a2 */
    { STEP(c,0xBE68U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[2]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BE6A: movel %a2,%fp@(-29076) */
    { STEP(c,0xBE6AU,16);
    uint32_t t1=c->a[2];
    WR32(c,(c->a[6]+(uint32_t)(-29076)),t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00BE6E: cmpib #2,%d3 */
    { STEP(c,0xBE6EU,8);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BE72: beqw 0xc8a8 */
    { STEP(c,0xBE72U,10);
    if(CC_EQ(c)) { *next=0x00C8A8u; return; }
    c->cycles+=2; /* branch not taken */
    }
    /* 00BE76: cmpib #3,%d3 */
    { STEP(c,0xBE76U,8);
    uint32_t t1=0x3U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BE7A: beqw 0xc97c */
    { STEP(c,0xBE7AU,10);
    if(CC_EQ(c)) { *next=0x00C97Cu; return; }
    c->cycles+=2; /* branch not taken */
    }
    /* 00BE7E: braw 0xc788 */
    { STEP(c,0xBE7EU,10);
    { *next=0x00C788u; return; }
    }
L_00BE82: /* addqw #1,%a0 */
    { STEP(c,0xBE82U,8);
    uint32_t t1=0x1U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BE84: addqw #1,%d0 */
    { STEP(c,0xBE84U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BE86: cmpw %fp@(-29128),%d0 */
    { STEP(c,0xBE86U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29128)));
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00BE8A: bles 0xbe32 */
    { STEP(c,0xBE8AU,10);
    if(CC_LE(c)) goto L_00BE32;
    c->cycles+=-2; /* branch not taken */
    }
L_00BE8C: /* rts  */
    *next=0x00BE8Cu; return;
}
static void ref_2(ZTCpu*c,uint32_t*next){
 goto L_00BD6A;
L_00BD6A: /* clrw %d0 */
    { STEP(c,0xBD6AU,4);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00BD6C: clrw %d1 */
    { STEP(c,0xBD6CU,4);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00BD6E: moveal %fp@(-29166),%a0 */
    { STEP(c,0xBD6EU,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29166)));
    c->a[0]=(uint32_t)(t1);
    }
    /* 00BD72: moveb %a0@,%d3 */
    { STEP(c,0xBD72U,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BD74: beqs 0xbd94 */
    { STEP(c,0xBD74U,10);
    if(CC_EQ(c)) goto L_00BD94;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BD76: moveb %a5@(0,%d3:w),%d3 */
    { STEP(c,0xBD76U,14);
    uint32_t t1=RD8(c,(c->a[5]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[3]));
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BD7A: beqs 0xbd94 */
    { STEP(c,0xBD7AU,10);
    if(CC_EQ(c)) goto L_00BD94;
    c->cycles+=-2; /* branch not taken */
    }
L_00BD7C: /* cmpib #3,%d3 */
    { STEP(c,0xBD7CU,8);
    uint32_t t1=0x3U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BD80: beqs 0xbdb8 */
    { STEP(c,0xBD80U,10);
    if(CC_EQ(c)) goto L_00BDB8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BD82: cmpib #4,%d3 */
    { STEP(c,0xBD82U,8);
    uint32_t t1=0x4U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BD86: beqs 0xbdb8 */
    { STEP(c,0xBD86U,10);
    if(CC_EQ(c)) goto L_00BDB8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BD88: cmpib #6,%d3 */
    { STEP(c,0xBD88U,8);
    uint32_t t1=0x6U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BD8C: bcss 0xbd94 */
    { STEP(c,0xBD8CU,10);
    if(CC_CS(c)) goto L_00BD94;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BD8E: bsrw 0x9226 */
    { STEP(c,0xBD8EU,18);
    PUSH32(c,0xBD92U); test_special(c); if(c->fault) return;
    }
    /* 00BD92: bnes 0xbd7c */
    { STEP(c,0xBD92U,10);
    if(CC_NE(c)) goto L_00BD7C;
    c->cycles+=-2; /* branch not taken */
    }
L_00BD94: /* movew #32,%d2 */
    { STEP(c,0xBD94U,8);
    uint32_t t1=0x20U;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00BD98: addaw %d2,%a0 */
    { STEP(c,0xBD98U,8);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BD9A: addqw #1,%d1 */
    { STEP(c,0xBD9AU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BD9C: cmpw %fp@(-29130),%d1 */
    { STEP(c,0xBD9CU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29130)));
    uint32_t t2=(c->d[1]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00BDA0: bgts 0xbdfc */
    { STEP(c,0xBDA0U,10);
    if(CC_GT(c)) goto L_00BDFC;
    c->cycles+=-2; /* branch not taken */
    }
L_00BDA2: /* moveb %a0@,%d3 */
    { STEP(c,0xBDA2U,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BDA4: beqs 0xbdf2 */
    { STEP(c,0xBDA4U,10);
    if(CC_EQ(c)) goto L_00BDF2;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BDA6: moveb %a5@(0,%d3:w),%d3 */
    { STEP(c,0xBDA6U,14);
    uint32_t t1=RD8(c,(c->a[5]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[3]));
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BDAA: beqs 0xbdf2 */
    { STEP(c,0xBDAAU,10);
    if(CC_EQ(c)) goto L_00BDF2;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BDAC: cmpib #6,%d3 */
    { STEP(c,0xBDACU,8);
    uint32_t t1=0x6U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BDB0: bcss 0xbdb8 */
    { STEP(c,0xBDB0U,10);
    if(CC_CS(c)) goto L_00BDB8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BDB2: bsrw 0x9226 */
    { STEP(c,0xBDB2U,18);
    PUSH32(c,0xBDB6U); test_special(c); if(c->fault) return;
    }
    /* 00BDB6: beqs 0xbdf2 */
    { STEP(c,0xBDB6U,10);
    if(CC_EQ(c)) goto L_00BDF2;
    c->cycles+=-2; /* branch not taken */
    }
L_00BDB8: /* cmpal %fp@(-29064),%a0 */
    { STEP(c,0xBDB8U,18);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29064)));
    (void)SUB_FLAGS(c,c->a[0],t1,4,0);
    }
    /* 00BDBC: beqs 0xbdfc */
    { STEP(c,0xBDBCU,10);
    if(CC_EQ(c)) goto L_00BDFC;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BDBE: movel %a0,%fp@(-29064) */
    { STEP(c,0xBDBEU,16);
    uint32_t t1=c->a[0];
    WR32(c,(c->a[6]+(uint32_t)(-29064)),t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00BDC2: addw %fp@(-29178),%d0 */
    { STEP(c,0xBDC2U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29178)));
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BDC6: lslw #8,%d0 */
    { STEP(c,0xBDC6U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[0]&0xFFFFU),8U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BDC8: addw %fp@(-29176),%d1 */
    { STEP(c,0xBDC8U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29176)));
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BDCC: lslw #8,%d1 */
    { STEP(c,0xBDCCU,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[1]&0xFFFFU),8U,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BDCE: clrw %d4 */
    { STEP(c,0xBDCEU,4);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00BDD0: moveb %a0@,%d4 */
    { STEP(c,0xBDD0U,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BDD2: lslw #3,%d4 */
    { STEP(c,0xBDD2U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFFFU),3U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BDD4: lea %fp@(-3130),%a2 */
    { STEP(c,0xBDD4U,8);
    c->a[2]=(uint32_t)((c->a[6]+(uint32_t)(-3130)));
    }
    /* 00BDD8: addaw %d4,%a2 */
    { STEP(c,0xBDD8U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[2]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BDDA: movel %a2,%fp@(-29076) */
    { STEP(c,0xBDDAU,16);
    uint32_t t1=c->a[2];
    WR32(c,(c->a[6]+(uint32_t)(-29076)),t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00BDDE: cmpib #3,%d3 */
    { STEP(c,0xBDDEU,8);
    uint32_t t1=0x3U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BDE2: beqw 0xc97c */
    { STEP(c,0xBDE2U,10);
    if(CC_EQ(c)) { *next=0x00C97Cu; return; }
    c->cycles+=2; /* branch not taken */
    }
    /* 00BDE6: cmpib #4,%d3 */
    { STEP(c,0xBDE6U,8);
    uint32_t t1=0x4U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BDEA: beqw 0xc842 */
    { STEP(c,0xBDEAU,10);
    if(CC_EQ(c)) { *next=0x00C842u; return; }
    c->cycles+=2; /* branch not taken */
    }
    /* 00BDEE: braw 0xc70e */
    { STEP(c,0xBDEEU,10);
    { *next=0x00C70Eu; return; }
    }
L_00BDF2: /* addaw %d2,%a0 */
    { STEP(c,0xBDF2U,8);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BDF4: addqw #1,%d1 */
    { STEP(c,0xBDF4U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BDF6: cmpw %fp@(-29130),%d1 */
    { STEP(c,0xBDF6U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29130)));
    uint32_t t2=(c->d[1]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00BDFA: bles 0xbda2 */
    { STEP(c,0xBDFAU,10);
    if(CC_LE(c)) goto L_00BDA2;
    c->cycles+=-2; /* branch not taken */
    }
L_00BDFC: /* rts  */
    *next=0x00BDFCu; return;
}
static void ref_3(ZTCpu*c,uint32_t*next){
 goto L_00BE8E;
L_00BE8E: /* clrw %d0 */
    { STEP(c,0xBE8EU,4);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00BE90: clrw %d1 */
    { STEP(c,0xBE90U,4);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00BE92: moveal %fp@(-29166),%a0 */
    { STEP(c,0xBE92U,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29166)));
    c->a[0]=(uint32_t)(t1);
    }
    /* 00BE96: moveb %a0@,%d3 */
    { STEP(c,0xBE96U,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BE98: beqs 0xbeb8 */
    { STEP(c,0xBE98U,10);
    if(CC_EQ(c)) goto L_00BEB8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BE9A: moveb %a5@(0,%d3:w),%d3 */
    { STEP(c,0xBE9AU,14);
    uint32_t t1=RD8(c,(c->a[5]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[3]));
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BE9E: beqs 0xbeb8 */
    { STEP(c,0xBE9EU,10);
    if(CC_EQ(c)) goto L_00BEB8;
    c->cycles+=-2; /* branch not taken */
    }
L_00BEA0: /* cmpib #4,%d3 */
    { STEP(c,0xBEA0U,8);
    uint32_t t1=0x4U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BEA4: beqs 0xbed8 */
    { STEP(c,0xBEA4U,10);
    if(CC_EQ(c)) goto L_00BED8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BEA6: cmpib #5,%d3 */
    { STEP(c,0xBEA6U,8);
    uint32_t t1=0x5U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BEAA: beqs 0xbed8 */
    { STEP(c,0xBEAAU,10);
    if(CC_EQ(c)) goto L_00BED8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BEAC: cmpib #6,%d3 */
    { STEP(c,0xBEACU,8);
    uint32_t t1=0x6U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BEB0: bcss 0xbeb8 */
    { STEP(c,0xBEB0U,10);
    if(CC_CS(c)) goto L_00BEB8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BEB2: bsrw 0x9226 */
    { STEP(c,0xBEB2U,18);
    PUSH32(c,0xBEB6U); test_special(c); if(c->fault) return;
    }
    /* 00BEB6: bnes 0xbea0 */
    { STEP(c,0xBEB6U,10);
    if(CC_NE(c)) goto L_00BEA0;
    c->cycles+=-2; /* branch not taken */
    }
L_00BEB8: /* subqw #1,%a0 */
    { STEP(c,0xBEB8U,8);
    uint32_t t1=0x1U;
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BEBA: subqw #1,%d0 */
    { STEP(c,0xBEBAU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BEBC: cmpw %fp@(-29126),%d0 */
    { STEP(c,0xBEBCU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29126)));
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00BEC0: blts 0xbf1c */
    { STEP(c,0xBEC0U,10);
    if(CC_LT(c)) goto L_00BF1C;
    c->cycles+=-2; /* branch not taken */
    }
L_00BEC2: /* moveb %a0@,%d3 */
    { STEP(c,0xBEC2U,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BEC4: beqs 0xbf12 */
    { STEP(c,0xBEC4U,10);
    if(CC_EQ(c)) goto L_00BF12;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BEC6: moveb %a5@(0,%d3:w),%d3 */
    { STEP(c,0xBEC6U,14);
    uint32_t t1=RD8(c,(c->a[5]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[3]));
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BECA: beqs 0xbf12 */
    { STEP(c,0xBECAU,10);
    if(CC_EQ(c)) goto L_00BF12;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BECC: cmpib #6,%d3 */
    { STEP(c,0xBECCU,8);
    uint32_t t1=0x6U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BED0: bcss 0xbed8 */
    { STEP(c,0xBED0U,10);
    if(CC_CS(c)) goto L_00BED8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BED2: bsrw 0x9226 */
    { STEP(c,0xBED2U,18);
    PUSH32(c,0xBED6U); test_special(c); if(c->fault) return;
    }
    /* 00BED6: beqs 0xbf12 */
    { STEP(c,0xBED6U,10);
    if(CC_EQ(c)) goto L_00BF12;
    c->cycles+=-2; /* branch not taken */
    }
L_00BED8: /* cmpal %fp@(-29064),%a0 */
    { STEP(c,0xBED8U,18);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29064)));
    (void)SUB_FLAGS(c,c->a[0],t1,4,0);
    }
    /* 00BEDC: beqs 0xbf1c */
    { STEP(c,0xBEDCU,10);
    if(CC_EQ(c)) goto L_00BF1C;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BEDE: movel %a0,%fp@(-29064) */
    { STEP(c,0xBEDEU,16);
    uint32_t t1=c->a[0];
    WR32(c,(c->a[6]+(uint32_t)(-29064)),t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00BEE2: addw %fp@(-29178),%d0 */
    { STEP(c,0xBEE2U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29178)));
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BEE6: lslw #8,%d0 */
    { STEP(c,0xBEE6U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[0]&0xFFFFU),8U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BEE8: addw %fp@(-29176),%d1 */
    { STEP(c,0xBEE8U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29176)));
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BEEC: lslw #8,%d1 */
    { STEP(c,0xBEECU,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[1]&0xFFFFU),8U,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BEEE: clrw %d4 */
    { STEP(c,0xBEEEU,4);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00BEF0: moveb %a0@,%d4 */
    { STEP(c,0xBEF0U,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00BEF2: lslw #3,%d4 */
    { STEP(c,0xBEF2U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFFFU),3U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BEF4: lea %fp@(-3130),%a2 */
    { STEP(c,0xBEF4U,8);
    c->a[2]=(uint32_t)((c->a[6]+(uint32_t)(-3130)));
    }
    /* 00BEF8: addaw %d4,%a2 */
    { STEP(c,0xBEF8U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[2]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BEFA: movel %a2,%fp@(-29076) */
    { STEP(c,0xBEFAU,16);
    uint32_t t1=c->a[2];
    WR32(c,(c->a[6]+(uint32_t)(-29076)),t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00BEFE: cmpib #4,%d3 */
    { STEP(c,0xBEFEU,8);
    uint32_t t1=0x4U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BF02: beqw 0xc842 */
    { STEP(c,0xBF02U,10);
    if(CC_EQ(c)) { *next=0x00C842u; return; }
    c->cycles+=2; /* branch not taken */
    }
    /* 00BF06: cmpib #5,%d3 */
    { STEP(c,0xBF06U,8);
    uint32_t t1=0x5U;
    uint32_t t2=(c->d[3]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00BF0A: beqw 0xc910 */
    { STEP(c,0xBF0AU,10);
    if(CC_EQ(c)) { *next=0x00C910u; return; }
    c->cycles+=2; /* branch not taken */
    }
    /* 00BF0E: braw 0xc7c4 */
    { STEP(c,0xBF0EU,10);
    { *next=0x00C7C4u; return; }
    }
L_00BF12: /* subqw #1,%a0 */
    { STEP(c,0xBF12U,8);
    uint32_t t1=0x1U;
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BF14: subqw #1,%d0 */
    { STEP(c,0xBF14U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BF16: cmpw %fp@(-29126),%d0 */
    { STEP(c,0xBF16U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29126)));
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00BF1A: bges 0xbec2 */
    { STEP(c,0xBF1AU,10);
    if(CC_GE(c)) goto L_00BEC2;
    c->cycles+=-2; /* branch not taken */
    }
L_00BF1C: /* rts  */
    *next=0x00BF1Cu; return;
}
