    /* 00CD70: movew %fp@(-29080),%fp@(-29066) */
    { STEP(c,0xCD70U,20);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29080)));
    WR16(c,(c->a[6]+(uint32_t)(-29066)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD76: movew %fp@(-29078),%d1 */
    { STEP(c,0xCD76U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29078)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD7A: extl %d1 */
    { STEP(c,0xCD7AU,4);
    c->d[1]=(uint32_t)(int32_t)(int16_t)(c->d[1]&0xFFFFU); FLAGS_NZ(c,c->d[1],4);
    c->v=0;c->cf=0;
    }
    /* 00CD7C: lsll #8,%d1 */
    { STEP(c,0xCD7CU,8);
    uint32_t t1=SHIFT_LSL(c,c->d[1],8U,4);
    c->d[1]=(uint32_t)(t1);
    }
    /* 00CD7E: movew %fp@(-29082),%d2 */
    { STEP(c,0xCD7EU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29082)));
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD82: extl %d2 */
    { STEP(c,0xCD82U,4);
    c->d[2]=(uint32_t)(int32_t)(int16_t)(c->d[2]&0xFFFFU); FLAGS_NZ(c,c->d[2],4);
    c->v=0;c->cf=0;
    }
    /* 00CD84: lsll #8,%d2 */
    { STEP(c,0xCD84U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[2],8U,4);
    c->d[2]=(uint32_t)(t1);
    }
    /* 00CD86: subl %d2,%d1 */
    { STEP(c,0xCD86U,8);
    uint32_t t1=c->d[2];
    uint32_t t2=c->d[1];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CD88: divsw %d5,%d1 */
    { STEP(c,0xCD88U,140);
    uint32_t t1=(c->d[5]&0xFFFFU);
    DIVS(c,&c->d[1],t1,0xCD88U); if(c->fault) return;
    }
    /* 00CD8A: extl %d1 */
    { STEP(c,0xCD8AU,4);
    c->d[1]=(uint32_t)(int32_t)(int16_t)(c->d[1]&0xFFFFU); FLAGS_NZ(c,c->d[1],4);
    c->v=0;c->cf=0;
    }
    /* 00CD8C: movew %fp@(-29090),%d6 */
    { STEP(c,0xCD8CU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29090)));
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD90: subw %fp@(-29092),%d6 */
    { STEP(c,0xCD90U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29092)));
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CD94: lslw #6,%d6 */
    { STEP(c,0xCD94U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[6]&0xFFFFU),6U,2);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CD96: extl %d6 */
    { STEP(c,0xCD96U,4);
    c->d[6]=(uint32_t)(int32_t)(int16_t)(c->d[6]&0xFFFFU); FLAGS_NZ(c,c->d[6],4);
    c->v=0;c->cf=0;
    }
    /* 00CD98: divsw %d5,%d6 */
    { STEP(c,0xCD98U,140);
    uint32_t t1=(c->d[5]&0xFFFFU);
    DIVS(c,&c->d[6],t1,0xCD98U); if(c->fault) return;
    }
    /* 00CD9A: clrw %fp@(-29088) */
    { STEP(c,0xCD9AU,16);
    WR16(c,(c->a[6]+(uint32_t)(-29088)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CD9E: movew %fp@(-29092),%d4 */
    { STEP(c,0xCD9EU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29092)));
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CDA2: movew %d4,%fp@(-29086) */
    { STEP(c,0xCDA2U,12);
    uint32_t t1=(c->d[4]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29086)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CDA6: lslw #6,%d4 */
    { STEP(c,0xCDA6U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFFFU),6U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CDA8: addw %d6,%d4 */
    { STEP(c,0xCDA8U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CDAA: movew %d4,%fp@(-29092) */
    { STEP(c,0xCDAAU,12);
    uint32_t t1=(c->d[4]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29092)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CDAE: cmpiw #255,%d4 */
    { STEP(c,0xCDAEU,8);
    uint32_t t1=0xFFU;
    uint32_t t2=(c->d[4]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00CDB2: blss 0xce0a */
    { STEP(c,0xCDB2U,10);
    if(CC_LS(c)) goto L_00CE0A;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CDB4: clrb %fp@(-29092) */
    { STEP(c,0xCDB4U,16);
    WR8(c,(c->a[6]+(uint32_t)(-29092)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CDB8: asrw #3,%d4 */
    { STEP(c,0xCDB8U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[4]&0xFFFFU),3U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CDBA: andiw #-32,%d4 */
    { STEP(c,0xCDBAU,8);
    uint32_t t1=0xFFE0U;
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00CDBE: addaw %d4,%a1 */
    { STEP(c,0xCDBEU,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CDC0: addaw %d4,%a2 */
    { STEP(c,0xCDC0U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[2]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CDC2: asrw #1,%d4 */
    { STEP(c,0xCDC2U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[4]&0xFFFFU),1U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CDC4: addw %d4,%fp@(-29088) */
    { STEP(c,0xCDC4U,16);
    uint32_t t1=(c->d[4]&0xFFFFU);
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29088)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-29088)),t3);
    }
    /* 00CDC8: tstb %fp@(-29088) */
    { STEP(c,0xCDC8U,12);
    FLAGS_NZ(c,RD8(c,(c->a[6]+(uint32_t)(-29088))),1); c->v=0; c->cf=0;
    }
    /* 00CDCC: beqw 0xce0a */
    { STEP(c,0xCDCCU,10);
    if(CC_EQ(c)) goto L_00CE0A;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CDD0: clrl %d4 */
    { STEP(c,0xCDD0U,6);
    c->d[4]=(uint32_t)(0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CDD2: moveb %fp@(-29088),%d4 */
    { STEP(c,0xCDD2U,12);
    uint32_t t1=RD8(c,(c->a[6]+(uint32_t)(-29088)));
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00CDD6: clrb %fp@(-29088) */
    { STEP(c,0xCDD6U,16);
    WR8(c,(c->a[6]+(uint32_t)(-29088)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CDDA: lslb #2,%d4 */
    { STEP(c,0xCDDAU,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFU),2U,1);
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((t1)&0xFFU);
    }
    /* 00CDDC: addl %d4,%fp@(-29072) */
    { STEP(c,0xCDDCU,24);
    uint32_t t1=c->d[4];
    uint32_t t2=RD32(c,(c->a[6]+(uint32_t)(-29072)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    WR32(c,(c->a[6]+(uint32_t)(-29072)),t3);
    }
    /* 00CDE0: moveal %fp@(-29072),%a3 */
    { STEP(c,0xCDE0U,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29072)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 00CDE4: movew %a3@+,%d4 */
    { STEP(c,0xCDE4U,8);
    uint32_t t1=c->a[3];
    uint32_t t2=RD16(c,t1);
    c->a[3]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 00CDE6: extl %d4 */
    { STEP(c,0xCDE6U,4);
    c->d[4]=(uint32_t)(int32_t)(int16_t)(c->d[4]&0xFFFFU); FLAGS_NZ(c,c->d[4],4);
    c->v=0;c->cf=0;
    }
    /* 00CDE8: lsll #8,%d4 */
    { STEP(c,0xCDE8U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],8U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CDEA: lsll #1,%d4 */
    { STEP(c,0xCDEAU,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],1U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CDEC: moveal #1240870,%a1 */
    { STEP(c,0xCDECU,12);
    uint32_t t1=0x12EF26U;
    c->a[1]=(uint32_t)(t1);
    }
    /* 00CDF2: moveal %a1,%a2 */
    { STEP(c,0xCDF2U,4);
    uint32_t t1=c->a[1];
    c->a[2]=(uint32_t)(t1);
    }
    /* 00CDF4: addal %d4,%a1 */
    { STEP(c,0xCDF4U,8);
    uint32_t t1=c->d[4];
    c->a[1]+=t1;
    }
    /* 00CDF6: movew %a3@+,%d4 */
    { STEP(c,0xCDF6U,8);
    uint32_t t1=c->a[3];
    uint32_t t2=RD16(c,t1);
    c->a[3]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 00CDF8: extl %d4 */
    { STEP(c,0xCDF8U,4);
    c->d[4]=(uint32_t)(int32_t)(int16_t)(c->d[4]&0xFFFFU); FLAGS_NZ(c,c->d[4],4);
    c->v=0;c->cf=0;
    }
    /* 00CDFA: lsll #8,%d4 */
    { STEP(c,0xCDFAU,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],8U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CDFC: lsll #1,%d4 */
    { STEP(c,0xCDFCU,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],1U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CDFE: addal %d4,%a2 */
    { STEP(c,0xCDFEU,8);
    uint32_t t1=c->d[4];
    c->a[2]+=t1;
    }
    /* 00CE00: movew %fp@(-29088),%d4 */
    { STEP(c,0xCE00U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29088)));
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CE04: lslw #1,%d4 */
    { STEP(c,0xCE04U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFFFU),1U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CE06: addaw %d4,%a1 */
    { STEP(c,0xCE06U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CE08: addaw %d4,%a2 */
    { STEP(c,0xCE08U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[2]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00CE0A: ;
