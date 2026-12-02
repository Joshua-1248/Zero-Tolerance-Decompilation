static void ref_palette_step(ZTCpu *c) {
    goto L_01CC04;
L_01CC04: /* clrw %d0 */
    { STEP(c,0x1CC04U,4);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 01CC06: bchg #1,%fp@(-30723) */
    { STEP(c,0x1CC06U,20);
    {unsigned b=(0x1U&7U); uint32_t ad=(c->a[6]+(uint32_t)(-30723)); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    WR8(c,ad,v^(1U<<b));
    }
    }
    /* 01CC0C: bnew 0x1ccd6 */
    { STEP(c,0x1CC0CU,10);
    if(CC_NE(c)) goto L_01CCD6;
    c->cycles+=2; /* branch not taken */
    }
    /* 01CC10: cmpiw #20,%fp@(-30730) */
    { STEP(c,0x1CC10U,16);
    uint32_t t1=0x14U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-30730)));
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 01CC16: beqw 0x1ccd6 */
    { STEP(c,0x1CC16U,10);
    if(CC_EQ(c)) goto L_01CCD6;
    c->cycles+=2; /* branch not taken */
    }
    /* 01CC1A: lea %fp@(-30986),%a0 */
    { STEP(c,0x1CC1AU,8);
    c->a[0]=(uint32_t)((c->a[6]+(uint32_t)(-30986)));
    }
    /* 01CC1E: moveal %fp@(-30728),%a1 */
    { STEP(c,0x1CC1EU,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-30728)));
    c->a[1]=(uint32_t)(t1);
    }
    /* 01CC22: addqb #1,%fp@(-30724) */
    { STEP(c,0x1CC22U,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD8(c,(c->a[6]+(uint32_t)(-30724)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,1);
    WR8(c,(c->a[6]+(uint32_t)(-30724)),t3);
    }
    /* 01CC26: cmpib #3,%fp@(-30724) */
    { STEP(c,0x1CC26U,16);
    uint32_t t1=0x3U;
    uint32_t t2=RD8(c,(c->a[6]+(uint32_t)(-30724)));
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 01CC2C: bnes 0x1cc32 */
    { STEP(c,0x1CC2CU,10);
    if(CC_NE(c)) goto L_01CC32;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC2E: clrb %fp@(-30724) */
    { STEP(c,0x1CC2EU,16);
    WR8(c,(c->a[6]+(uint32_t)(-30724)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
L_01CC32: /* movew %a1@,%d1 */
    { STEP(c,0x1CC32U,8);
    uint32_t t1=RD16(c,c->a[1]);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC34: movew %a0@,%d2 */
    { STEP(c,0x1CC34U,8);
    uint32_t t1=RD16(c,c->a[0]);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC36: movew %d2,%d3 */
    { STEP(c,0x1CC36U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC38: cmpib #1,%fp@(-30724) */
    { STEP(c,0x1CC38U,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD8(c,(c->a[6]+(uint32_t)(-30724)));
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 01CC3E: beqs 0x1cc64 */
    { STEP(c,0x1CC3EU,10);
    if(CC_EQ(c)) goto L_01CC64;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC40: cmpib #2,%fp@(-30724) */
    { STEP(c,0x1CC40U,16);
    uint32_t t1=0x2U;
    uint32_t t2=RD8(c,(c->a[6]+(uint32_t)(-30724)));
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 01CC46: beqs 0x1cc84 */
    { STEP(c,0x1CC46U,10);
    if(CC_EQ(c)) goto L_01CC84;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC48: andiw #14,%d1 */
    { STEP(c,0x1CC48U,8);
    uint32_t t1=0xEU;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CC4C: andiw #14,%d3 */
    { STEP(c,0x1CC4CU,8);
    uint32_t t1=0xEU;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CC50: cmpw %d1,%d3 */
    { STEP(c,0x1CC50U,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=(c->d[3]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 01CC52: beqs 0x1cc60 */
    { STEP(c,0x1CC52U,10);
    if(CC_EQ(c)) goto L_01CC60;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC54: st %d0 */
    { STEP(c,0x1CC54U,6);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((((1)?0xFFU:0U))&0xFFU);
    }
    /* 01CC56: bgts 0x1cc5e */
    { STEP(c,0x1CC56U,10);
    if(CC_GT(c)) goto L_01CC5E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC58: addqw #2,%d3 */
    { STEP(c,0x1CC58U,4);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 01CC5A: movew %d3,%d6 */
    { STEP(c,0x1CC5AU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC5C: bras 0x1cca4 */
    { STEP(c,0x1CC5CU,10);
    goto L_01CCA4;
    }
L_01CC5E: /* subqw #2,%d3 */
    { STEP(c,0x1CC5EU,4);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_01CC60: /* movew %d3,%d6 */
    { STEP(c,0x1CC60U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC62: bras 0x1cca4 */
    { STEP(c,0x1CC62U,10);
    goto L_01CCA4;
    }
L_01CC64: /* andiw #224,%d1 */
    { STEP(c,0x1CC64U,8);
    uint32_t t1=0xE0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CC68: andiw #224,%d3 */
    { STEP(c,0x1CC68U,8);
    uint32_t t1=0xE0U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CC6C: lsrw #4,%d1 */
    { STEP(c,0x1CC6CU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[1]&0xFFFFU),4U,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01CC6E: lsrw #4,%d3 */
    { STEP(c,0x1CC6EU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),4U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01CC70: cmpw %d1,%d3 */
    { STEP(c,0x1CC70U,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=(c->d[3]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 01CC72: beqs 0x1cc80 */
    { STEP(c,0x1CC72U,10);
    if(CC_EQ(c)) goto L_01CC80;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC74: st %d0 */
    { STEP(c,0x1CC74U,6);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((((1)?0xFFU:0U))&0xFFU);
    }
    /* 01CC76: bgts 0x1cc7e */
    { STEP(c,0x1CC76U,10);
    if(CC_GT(c)) goto L_01CC7E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC78: addqw #2,%d3 */
    { STEP(c,0x1CC78U,4);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 01CC7A: movew %d3,%d6 */
    { STEP(c,0x1CC7AU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC7C: bras 0x1ccb0 */
    { STEP(c,0x1CC7CU,10);
    goto L_01CCB0;
    }
L_01CC7E: /* subqw #2,%d3 */
    { STEP(c,0x1CC7EU,4);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_01CC80: /* movew %d3,%d6 */
    { STEP(c,0x1CC80U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC82: bras 0x1ccb0 */
    { STEP(c,0x1CC82U,10);
    goto L_01CCB0;
    }
L_01CC84: /* andiw #3584,%d1 */
    { STEP(c,0x1CC84U,8);
    uint32_t t1=0xE00U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CC88: andiw #3584,%d3 */
    { STEP(c,0x1CC88U,8);
    uint32_t t1=0xE00U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CC8C: lsrw #8,%d1 */
    { STEP(c,0x1CC8CU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[1]&0xFFFFU),8U,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01CC8E: lsrw #8,%d3 */
    { STEP(c,0x1CC8EU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01CC90: cmpw %d1,%d3 */
    { STEP(c,0x1CC90U,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=(c->d[3]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 01CC92: beqs 0x1cca0 */
    { STEP(c,0x1CC92U,10);
    if(CC_EQ(c)) goto L_01CCA0;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC94: st %d0 */
    { STEP(c,0x1CC94U,6);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((((1)?0xFFU:0U))&0xFFU);
    }
    /* 01CC96: bgts 0x1cc9e */
    { STEP(c,0x1CC96U,10);
    if(CC_GT(c)) goto L_01CC9E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC98: addqw #2,%d3 */
    { STEP(c,0x1CC98U,4);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 01CC9A: movew %d3,%d6 */
    { STEP(c,0x1CC9AU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC9C: bras 0x1ccc0 */
    { STEP(c,0x1CC9CU,10);
    goto L_01CCC0;
    }
L_01CC9E: /* subqw #2,%d3 */
    { STEP(c,0x1CC9EU,4);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_01CCA0: /* movew %d3,%d6 */
    { STEP(c,0x1CCA0U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCA2: bras 0x1ccc0 */
    { STEP(c,0x1CCA2U,10);
    goto L_01CCC0;
    }
L_01CCA4: /* movew %d2,%d4 */
    { STEP(c,0x1CCA4U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCA6: andiw #3808,%d4 */
    { STEP(c,0x1CCA6U,8);
    uint32_t t1=0xEE0U;
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CCAA: orw %d6,%d4 */
    { STEP(c,0x1CCAAU,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CCAC: movew %d4,%a0@ */
    { STEP(c,0x1CCACU,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    WR16(c,c->a[0],t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCAE: bras 0x1ccce */
    { STEP(c,0x1CCAEU,10);
    goto L_01CCCE;
    }
L_01CCB0: /* movew %d2,%d4 */
    { STEP(c,0x1CCB0U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCB2: andiw #3598,%d4 */
    { STEP(c,0x1CCB2U,8);
    uint32_t t1=0xE0EU;
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CCB6: movew %d6,%d5 */
    { STEP(c,0x1CCB6U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCB8: lslw #4,%d5 */
    { STEP(c,0x1CCB8U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[5]&0xFFFFU),4U,2);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01CCBA: orw %d5,%d4 */
    { STEP(c,0x1CCBAU,4);
    uint32_t t1=(c->d[5]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CCBC: movew %d4,%a0@ */
    { STEP(c,0x1CCBCU,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    WR16(c,c->a[0],t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCBE: bras 0x1ccce */
    { STEP(c,0x1CCBEU,10);
    goto L_01CCCE;
    }
L_01CCC0: /* movew %d2,%d4 */
    { STEP(c,0x1CCC0U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCC2: andiw #238,%d4 */
    { STEP(c,0x1CCC2U,8);
    uint32_t t1=0xEEU;
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CCC6: movew %d6,%d5 */
    { STEP(c,0x1CCC6U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCC8: lslw #8,%d5 */
    { STEP(c,0x1CCC8U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[5]&0xFFFFU),8U,2);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01CCCA: orw %d5,%d4 */
    { STEP(c,0x1CCCAU,4);
    uint32_t t1=(c->d[5]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CCCC: movew %d4,%a0@ */
    { STEP(c,0x1CCCCU,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    WR16(c,c->a[0],t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_01CCCE: /* addqw #2,%a0 */
    { STEP(c,0x1CCCEU,8);
    uint32_t t1=0x2U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 01CCD0: addqw #2,%a1 */
    { STEP(c,0x1CCD0U,8);
    uint32_t t1=0x2U;
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 01CCD2: dbf %d7,0x1cc32 */
    { STEP(c,0x1CCD2U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[7]-1); c->d[7]=(c->d[7]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01CC32; c->cycles+=4; } else c->cycles+=2;
    }
L_01CCD6: /* tstw %d0 */
    { STEP(c,0x1CCD6U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 01CCD8: bnes 0x1cce8 */
    { STEP(c,0x1CCD8U,10);
    if(CC_NE(c)) goto L_01CCE8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CCDA: cmpiw #20,%fp@(-30730) */
    { STEP(c,0x1CCDAU,16);
    uint32_t t1=0x14U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-30730)));
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 01CCE0: beqs 0x1ccec */
    { STEP(c,0x1CCE0U,10);
    if(CC_EQ(c)) goto L_01CCEC;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CCE2: addqw #1,%fp@(-30730) */
    { STEP(c,0x1CCE2U,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-30730)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-30730)),t3);
    }
    /* 01CCE6: rts  */
    { STEP(c,0x1CCE6U,16);
    c->a[7]+=4; return;
    }
L_01CCE8: /* clrw %fp@(-30730) */
    { STEP(c,0x1CCE8U,16);
    WR16(c,(c->a[6]+(uint32_t)(-30730)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
L_01CCEC: /* rts  */
    { STEP(c,0x1CCECU,16);
    c->a[7]+=4; return;
    }
}
