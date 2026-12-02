    /* 00CEB4: addl %d1,%d2 */
    { STEP(c,0xCEB4U,8);
    uint32_t t1=c->d[1];
    uint32_t t2=c->d[2];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[2]=(uint32_t)(t3);
    }
    /* 00CEB6: addqw #2,%a4 */
    { STEP(c,0xCEB6U,8);
    uint32_t t1=0x2U;
    c->a[4]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CEB8: addw %d6,%fp@(-29092) */
    { STEP(c,0xCEB8U,16);
    uint32_t t1=(c->d[6]&0xFFFFU);
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29092)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-29092)),t3);
    }
    /* 00CEBC: tstb %fp@(-29092) */
    { STEP(c,0xCEBCU,12);
    FLAGS_NZ(c,RD8(c,(c->a[6]+(uint32_t)(-29092))),1); c->v=0; c->cf=0;
    }
    /* 00CEC0: beqs 0xcf18 */
    { STEP(c,0xCEC0U,10);
    if(CC_EQ(c)) goto L_00CF18;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CEC2: movew %fp@(-29092),%d4 */
    { STEP(c,0xCEC2U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29092)));
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CEC6: clrb %fp@(-29092) */
    { STEP(c,0xCEC6U,16);
    WR8(c,(c->a[6]+(uint32_t)(-29092)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CECA: clrb %d4 */
    { STEP(c,0xCECAU,4);
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((0U)&0xFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CECC: asrw #3,%d4 */
    { STEP(c,0xCECCU,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[4]&0xFFFFU),3U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CECE: addaw %d4,%a1 */
    { STEP(c,0xCECEU,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CED0: addaw %d4,%a2 */
    { STEP(c,0xCED0U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[2]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CED2: asrw #1,%d4 */
    { STEP(c,0xCED2U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[4]&0xFFFFU),1U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CED4: addw %d4,%fp@(-29088) */
    { STEP(c,0xCED4U,16);
    uint32_t t1=(c->d[4]&0xFFFFU);
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29088)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-29088)),t3);
    }
    /* 00CED8: tstb %fp@(-29088) */
    { STEP(c,0xCED8U,12);
    FLAGS_NZ(c,RD8(c,(c->a[6]+(uint32_t)(-29088))),1); c->v=0; c->cf=0;
    }
    /* 00CEDC: beqs 0xcf18 */
    { STEP(c,0xCEDCU,10);
    if(CC_EQ(c)) goto L_00CF18;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CEDE: clrl %d4 */
    { STEP(c,0xCEDEU,6);
    c->d[4]=(uint32_t)(0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CEE0: moveb %fp@(-29088),%d4 */
    { STEP(c,0xCEE0U,12);
    uint32_t t1=RD8(c,(c->a[6]+(uint32_t)(-29088)));
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00CEE4: clrb %fp@(-29088) */
    { STEP(c,0xCEE4U,16);
    WR8(c,(c->a[6]+(uint32_t)(-29088)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CEE8: lslb #2,%d4 */
    { STEP(c,0xCEE8U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFU),2U,1);
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((t1)&0xFFU);
    }
    /* 00CEEA: addl %d4,%fp@(-29072) */
    { STEP(c,0xCEEAU,24);
    uint32_t t1=c->d[4];
    uint32_t t2=RD32(c,(c->a[6]+(uint32_t)(-29072)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    WR32(c,(c->a[6]+(uint32_t)(-29072)),t3);
    }
    /* 00CEEE: moveal %fp@(-29072),%a3 */
    { STEP(c,0xCEEEU,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29072)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 00CEF2: movew %a3@+,%d4 */
    { STEP(c,0xCEF2U,8);
    uint32_t t1=c->a[3];
    uint32_t t2=RD16(c,t1);
    c->a[3]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 00CEF4: extl %d4 */
    { STEP(c,0xCEF4U,4);
    c->d[4]=(uint32_t)(int32_t)(int16_t)(c->d[4]&0xFFFFU); FLAGS_NZ(c,c->d[4],4);
    c->v=0;c->cf=0;
    }
    /* 00CEF6: lsll #8,%d4 */
    { STEP(c,0xCEF6U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],8U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CEF8: lsll #1,%d4 */
    { STEP(c,0xCEF8U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],1U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CEFA: moveal #1240870,%a1 */
    { STEP(c,0xCEFAU,12);
    uint32_t t1=0x12EF26U;
    c->a[1]=(uint32_t)(t1);
    }
    /* 00CF00: moveal %a1,%a2 */
    { STEP(c,0xCF00U,4);
    uint32_t t1=c->a[1];
    c->a[2]=(uint32_t)(t1);
    }
    /* 00CF02: addal %d4,%a1 */
    { STEP(c,0xCF02U,8);
    uint32_t t1=c->d[4];
    c->a[1]+=t1;
    }
    /* 00CF04: movew %a3@+,%d4 */
    { STEP(c,0xCF04U,8);
    uint32_t t1=c->a[3];
    uint32_t t2=RD16(c,t1);
    c->a[3]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 00CF06: extl %d4 */
    { STEP(c,0xCF06U,4);
    c->d[4]=(uint32_t)(int32_t)(int16_t)(c->d[4]&0xFFFFU); FLAGS_NZ(c,c->d[4],4);
    c->v=0;c->cf=0;
    }
    /* 00CF08: lsll #8,%d4 */
    { STEP(c,0xCF08U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],8U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CF0A: lsll #1,%d4 */
    { STEP(c,0xCF0AU,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],1U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CF0C: addal %d4,%a2 */
    { STEP(c,0xCF0CU,8);
    uint32_t t1=c->d[4];
    c->a[2]+=t1;
    }
    /* 00CF0E: movew %fp@(-29088),%d4 */
    { STEP(c,0xCF0EU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29088)));
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CF12: lslw #1,%d4 */
    { STEP(c,0xCF12U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFFFU),1U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CF14: addaw %d4,%a1 */
    { STEP(c,0xCF14U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CF16: addaw %d4,%a2 */
    { STEP(c,0xCF16U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[2]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00CF18: /* subaw #319,%a0 */
    { STEP(c,0xCF18U,12);
    uint32_t t1=0x13FU;
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CF1C: subqw #1,%d0 */
    { STEP(c,0xCF1CU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CF1E: bpls 0xcf28 */
    { STEP(c,0xCF1EU,10);
    if(CC_PL(c)) goto L_00CF28;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CF20: movew #3,%d0 */
    { STEP(c,0xCF20U,8);
    uint32_t t1=0x3U;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CF24: addaw #316,%a0 */
    { STEP(c,0xCF24U,12);
    uint32_t t1=0x13CU;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00CF28: /* subqw #1,%d5 */
    { STEP(c,0xCF28U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
