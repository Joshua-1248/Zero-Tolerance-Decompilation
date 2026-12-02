static void ref_f_00E966(ZTCpu *c);
static void ref_f_00E99E(ZTCpu *c);
static void ref_f_00E9FE(ZTCpu *c);
static void ref_f_00EA00(ZTCpu *c);
static void ref_f_00E966(ZTCpu *c) {
    goto L_00E966;
L_00E966: /* movew %fp@(-29202),%d0 */
    { STEP(c,0xE966U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29202)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E96A: movew %fp@(-29206),%d3 */
    { STEP(c,0xE96AU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29206)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E96E: clrb %d3 */
    { STEP(c,0xE96EU,4);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((0U)&0xFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00E970: subw %d3,%d0 */
    { STEP(c,0xE970U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00E972: asrw #5,%d0 */
    { STEP(c,0xE972U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),5U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E974: addiw #302,%d0 */
    { STEP(c,0xE974U,8);
    uint32_t t1=0x12EU;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00E978: movew %d0,%a2@+ */
    { STEP(c,0xE978U,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00E97A: movew %fp@(-32702),%d1 */
    { STEP(c,0xE97AU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E97E: oriw #0,%d1 */
    { STEP(c,0xE97EU,8);
    uint32_t t1=0x0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00E982: movew %d1,%a2@+ */
    { STEP(c,0xE982U,8);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00E984: addqw #1,%fp@(-32702) */
    { STEP(c,0xE984U,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-32702)),t3);
    }
    /* 00E988: movew %d5,%a2@+ */
    { STEP(c,0xE988U,8);
    uint32_t t1=(c->d[5]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00E98A: movew %fp@(-29204),%d2 */
    { STEP(c,0xE98AU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29204)));
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E98E: movew %fp@(-29208),%d3 */
    { STEP(c,0xE98EU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29208)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E992: clrb %d3 */
    { STEP(c,0xE992U,4);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((0U)&0xFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00E994: subw %d3,%d2 */
    { STEP(c,0xE994U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00E996: asrw #5,%d2 */
    { STEP(c,0xE996U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[2]&0xFFFFU),5U,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E998: addiw #270,%d2 */
    { STEP(c,0xE998U,8);
    uint32_t t1=0x10EU;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00E99C: movew %d2,%a2@+ */
    { STEP(c,0xE99CU,8);
    uint32_t t1=(c->d[2]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    ref_f_00E99E(c); return; /* flow continues into original entry 00E99E */
}
static void ref_f_00E99E(ZTCpu *c) {
    goto L_00E99E;
L_00E99E: /* btst #0,%fp@(-29001) */
    { STEP(c,0xE99EU,16);
    {unsigned b=(0x0U&7U); uint32_t ad=(c->a[6]+(uint32_t)(-29001)); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    }
    }
    /* 00E9A4: beqw 0xea32 */
    { STEP(c,0xE9A4U,10);
    if(CC_EQ(c)) goto L_00EA32;
    c->cycles+=2; /* branch not taken */
    }
    /* 00E9A8: movemw %d0/%d2,%sp@- */
    { STEP(c,0xE9A8U,8);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->a[7]-=2; WR16(c,c->a[7],(c->d[2]&0xFFFFU));
    c->a[7]-=2; WR16(c,c->a[7],(c->d[0]&0xFFFFU));
    }
    /* 00E9AC: movew %fp@(-29182),%d3 */
    { STEP(c,0xE9ACU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29182)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E9B0: asrw #6,%d3 */
    { STEP(c,0xE9B0U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),6U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E9B2: addw %d3,%d0 */
    { STEP(c,0xE9B2U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00E9B4: movew %d0,%a2@+ */
    { STEP(c,0xE9B4U,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00E9B6: movew %fp@(-32702),%d1 */
    { STEP(c,0xE9B6U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E9BA: oriw #0,%d1 */
    { STEP(c,0xE9BAU,8);
    uint32_t t1=0x0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00E9BE: movew %d1,%a2@+ */
    { STEP(c,0xE9BEU,8);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00E9C0: addqw #1,%fp@(-32702) */
    { STEP(c,0xE9C0U,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-32702)),t3);
    }
    /* 00E9C4: movew #-7345,%a2@+ */
    { STEP(c,0xE9C4U,12);
    uint32_t t1=0xE34FU;
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00E9C8: movew %fp@(-29184),%d3 */
    { STEP(c,0xE9C8U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29184)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E9CC: asrw #6,%d3 */
    { STEP(c,0xE9CCU,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),6U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E9CE: addw %d3,%d2 */
    { STEP(c,0xE9CEU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00E9D0: movew %d2,%a2@+ */
    { STEP(c,0xE9D0U,8);
    uint32_t t1=(c->d[2]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00E9D2: movemw %sp@+,%d0/%d2 */
    { STEP(c,0xE9D2U,12);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->d[0]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    c->d[2]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    }
    /* 00E9D6: movemw %d0/%d2,%sp@- */
    { STEP(c,0xE9D6U,8);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->a[7]-=2; WR16(c,c->a[7],(c->d[2]&0xFFFFU));
    c->a[7]-=2; WR16(c,c->a[7],(c->d[0]&0xFFFFU));
    }
    /* 00E9DA: movew %fp@(-29182),%d3 */
    { STEP(c,0xE9DAU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29182)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E9DE: asrw #5,%d3 */
    { STEP(c,0xE9DEU,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E9E0: addw %d3,%d0 */
    { STEP(c,0xE9E0U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00E9E2: movew %d0,%a2@+ */
    { STEP(c,0xE9E2U,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00E9E4: movew %fp@(-32702),%d1 */
    { STEP(c,0xE9E4U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E9E8: oriw #0,%d1 */
    { STEP(c,0xE9E8U,8);
    uint32_t t1=0x0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00E9EC: movew %d1,%a2@+ */
    { STEP(c,0xE9ECU,8);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00E9EE: addqw #1,%fp@(-32702) */
    { STEP(c,0xE9EEU,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-32702)),t3);
    }
    /* 00E9F2: movew #-7345,%a2@+ */
    { STEP(c,0xE9F2U,12);
    uint32_t t1=0xE34FU;
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00E9F6: movew %fp@(-29184),%d3 */
    { STEP(c,0xE9F6U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29184)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E9FA: asrw #5,%d3 */
    { STEP(c,0xE9FAU,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E9FC: addw %d3,%d2 */
    { STEP(c,0xE9FCU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    ref_f_00E9FE(c); return; /* flow continues into original entry 00E9FE */
L_00EA32: /* rts  */
    { STEP(c,0xEA32U,16);
    c->a[7]+=4; return;
    }
}
static void ref_f_00E9FE(ZTCpu *c) {
    goto L_00E9FE;
L_00E9FE: /* movew %d2,%a2@+ */
    { STEP(c,0xE9FEU,8);
    uint32_t t1=(c->d[2]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    ref_f_00EA00(c); return; /* flow continues into original entry 00EA00 */
}
static void ref_f_00EA00(ZTCpu *c) {
    goto L_00EA00;
L_00EA00: /* movemw %sp@+,%d0/%d2 */
    { STEP(c,0xEA00U,12);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->d[0]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    c->d[2]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    }
    /* 00EA04: movew %fp@(-29182),%d3 */
    { STEP(c,0xEA04U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29182)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EA08: asrw #5,%d3 */
    { STEP(c,0xEA08U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00EA0A: addw %d3,%d0 */
    { STEP(c,0xEA0AU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00EA0C: asrw #1,%d3 */
    { STEP(c,0xEA0CU,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),1U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00EA0E: addw %d3,%d0 */
    { STEP(c,0xEA0EU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00EA10: movew %d0,%a2@+ */
    { STEP(c,0xEA10U,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00EA12: movew %fp@(-32702),%d1 */
    { STEP(c,0xEA12U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EA16: oriw #0,%d1 */
    { STEP(c,0xEA16U,8);
    uint32_t t1=0x0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00EA1A: movew %d1,%a2@+ */
    { STEP(c,0xEA1AU,8);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00EA1C: addqw #1,%fp@(-32702) */
    { STEP(c,0xEA1CU,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-32702)),t3);
    }
    /* 00EA20: movew #-7345,%a2@+ */
    { STEP(c,0xEA20U,12);
    uint32_t t1=0xE34FU;
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00EA24: movew %fp@(-29184),%d3 */
    { STEP(c,0xEA24U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29184)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EA28: asrw #5,%d3 */
    { STEP(c,0xEA28U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00EA2A: addw %d3,%d2 */
    { STEP(c,0xEA2AU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00EA2C: asrw #1,%d3 */
    { STEP(c,0xEA2CU,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),1U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00EA2E: addw %d3,%d2 */
    { STEP(c,0xEA2EU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00EA30: movew %d2,%a2@+ */
    { STEP(c,0xEA30U,8);
    uint32_t t1=(c->d[2]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00EA32: rts  */
    { STEP(c,0xEA32U,16);
    c->a[7]+=4; return;
    }
}
static void ref_f_00EB5A(ZTCpu *c);
static void ref_f_00EB6E(ZTCpu *c);
static void ref_f_00EB84(ZTCpu *c);
static void ref_f_00EB96(ZTCpu *c);
static void ref_f_00EBA8(ZTCpu *c);
static void ref_f_00EB5A(ZTCpu *c) {
    goto L_00EB5A;
L_00EB5A: /* movew %fp@(-23320),%d2 */
    { STEP(c,0xEB5AU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-23320)));
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EB5E: beqw 0xebde */
    { STEP(c,0xEB5EU,10);
    if(CC_EQ(c)) goto L_00EBDE;
    c->cycles+=2; /* branch not taken */
    }
    /* 00EB62: subqw #1,%d2 */
    { STEP(c,0xEB62U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00EB64: moveal %fp@(-23318),%a0 */
    { STEP(c,0xEB64U,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-23318)));
    c->a[0]=(uint32_t)(t1);
    }
    /* 00EB68: movew %fp@(-29208),%d6 */
    { STEP(c,0xEB68U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29208)));
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EB6C: clrb %d6 */
    { STEP(c,0xEB6CU,4);
    c->d[6]=(c->d[6]&0xFFFFFF00U)|((0U)&0xFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    ref_f_00EB6E(c); return; /* flow continues into original entry 00EB6E */
L_00EBDE: /* rts  */
    { STEP(c,0xEBDEU,16);
    c->a[7]+=4; return;
    }
}
static void ref_f_00EB6E(ZTCpu *c) {
    goto L_00EB6E;
L_00EB6E: /* movew %fp@(-29206),%d7 */
    { STEP(c,0xEB6EU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29206)));
    c->d[7]=(c->d[7]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EB72: clrb %d7 */
    { STEP(c,0xEB72U,4);
    c->d[7]=(c->d[7]&0xFFFFFF00U)|((0U)&0xFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00EB74: movew %d6,%d4 */
    { STEP(c,0xEB74U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EB76: movew %d7,%d3 */
    { STEP(c,0xEB76U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EB78: subiw #1280,%d6 */
    { STEP(c,0xEB78U,8);
    uint32_t t1=0x500U;
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00EB7C: subiw #1280,%d7 */
    { STEP(c,0xEB7CU,8);
    uint32_t t1=0x500U;
    uint32_t t2=(c->d[7]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[7]=(c->d[7]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00EB80: addiw #1280,%d3 */
    { STEP(c,0xEB80U,8);
    uint32_t t1=0x500U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    ref_f_00EB84(c); return; /* flow continues into original entry 00EB84 */
}
static void ref_f_00EB84(ZTCpu *c) {
    goto L_00EB84;
L_00EB84: /* addiw #1280,%d4 */
    { STEP(c,0xEB84U,8);
    uint32_t t1=0x500U;
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_00EB88: /* movew %a0@(4),%d0 */
    { STEP(c,0xEB88U,12);
    uint32_t t1=RD16(c,(c->a[0]+(uint32_t)(4)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EB8C: andiw #16,%d0 */
    { STEP(c,0xEB8CU,8);
    uint32_t t1=0x10U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00EB90: beqs 0xebd8 */
    { STEP(c,0xEB90U,10);
    if(CC_EQ(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00EB92: movew %fp@(-28632),%d0 */
    { STEP(c,0xEB92U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-28632)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    ref_f_00EB96(c); return; /* flow continues into original entry 00EB96 */
L_00EBD8: /* moveal %a0@,%a0 */
    { STEP(c,0xEBD8U,12);
    uint32_t t1=RD32(c,c->a[0]);
    c->a[0]=(uint32_t)(t1);
    }
    /* 00EBDA: dbf %d2,0xeb88 */
    { STEP(c,0xEBDAU,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[2]-1); c->d[2]=(c->d[2]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_00EB88; c->cycles+=4; } else c->cycles+=2;
    }
    /* 00EBDE: rts  */
    { STEP(c,0xEBDEU,16);
    c->a[7]+=4; return;
    }
}
static void ref_f_00EB96(ZTCpu *c) {
    goto L_00EB96;
L_00EB88: /* movew %a0@(4),%d0 */
    { STEP(c,0xEB88U,12);
    uint32_t t1=RD16(c,(c->a[0]+(uint32_t)(4)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EB8C: andiw #16,%d0 */
    { STEP(c,0xEB8CU,8);
    uint32_t t1=0x10U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00EB90: beqs 0xebd8 */
    { STEP(c,0xEB90U,10);
    if(CC_EQ(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00EB92: movew %fp@(-28632),%d0 */
    { STEP(c,0xEB92U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-28632)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00EB96: /* cmpb %a0@(50),%d0 */
    { STEP(c,0xEB96U,12);
    uint32_t t1=RD8(c,(c->a[0]+(uint32_t)(50)));
    uint32_t t2=(c->d[0]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 00EB9A: bnes 0xebd8 */
    { STEP(c,0xEB9AU,10);
    if(CC_NE(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00EB9C: movew %a0@(32),%d0 */
    { STEP(c,0xEB9CU,12);
    uint32_t t1=RD16(c,(c->a[0]+(uint32_t)(32)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EBA0: movew %a0@(34),%d1 */
    { STEP(c,0xEBA0U,12);
    uint32_t t1=RD16(c,(c->a[0]+(uint32_t)(34)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EBA4: cmpw %d4,%d0 */
    { STEP(c,0xEBA4U,4);
    uint32_t t1=(c->d[4]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00EBA6: bges 0xebd8 */
    { STEP(c,0xEBA6U,10);
    if(CC_GE(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    ref_f_00EBA8(c); return; /* flow continues into original entry 00EBA8 */
L_00EBD8: /* moveal %a0@,%a0 */
    { STEP(c,0xEBD8U,12);
    uint32_t t1=RD32(c,c->a[0]);
    c->a[0]=(uint32_t)(t1);
    }
    /* 00EBDA: dbf %d2,0xeb88 */
    { STEP(c,0xEBDAU,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[2]-1); c->d[2]=(c->d[2]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_00EB88; c->cycles+=4; } else c->cycles+=2;
    }
    /* 00EBDE: rts  */
    { STEP(c,0xEBDEU,16);
    c->a[7]+=4; return;
    }
}
static void ref_f_00EBA8(ZTCpu *c) {
    goto L_00EBA8;
L_00EB88: /* movew %a0@(4),%d0 */
    { STEP(c,0xEB88U,12);
    uint32_t t1=RD16(c,(c->a[0]+(uint32_t)(4)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EB8C: andiw #16,%d0 */
    { STEP(c,0xEB8CU,8);
    uint32_t t1=0x10U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00EB90: beqs 0xebd8 */
    { STEP(c,0xEB90U,10);
    if(CC_EQ(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00EB92: movew %fp@(-28632),%d0 */
    { STEP(c,0xEB92U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-28632)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    ref_f_00EB96(c); return; /* flow continues into original entry 00EB96 */
L_00EBA8: /* cmpw %d6,%d0 */
    { STEP(c,0xEBA8U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00EBAA: blts 0xebd8 */
    { STEP(c,0xEBAAU,10);
    if(CC_LT(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00EBAC: cmpw %d3,%d1 */
    { STEP(c,0xEBACU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00EBAE: bges 0xebd8 */
    { STEP(c,0xEBAEU,10);
    if(CC_GE(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00EBB0: cmpw %d7,%d1 */
    { STEP(c,0xEBB0U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00EBB2: blts 0xebd8 */
    { STEP(c,0xEBB2U,10);
    if(CC_LT(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00EBB4: subw %d6,%d0 */
    { STEP(c,0xEBB4U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00EBB6: subw %d7,%d1 */
    { STEP(c,0xEBB6U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00EBB8: asrw #5,%d1 */
    { STEP(c,0xEBB8U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[1]&0xFFFFU),5U,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00EBBA: addiw #262,%d1 */
    { STEP(c,0xEBBAU,8);
    uint32_t t1=0x106U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00EBBE: movew %d1,%a2@+ */
    { STEP(c,0xEBBEU,8);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00EBC0: movew %fp@(-32702),%d1 */
    { STEP(c,0xEBC0U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00EBC4: oriw #0,%d1 */
    { STEP(c,0xEBC4U,8);
    uint32_t t1=0x0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00EBC8: movew %d1,%a2@+ */
    { STEP(c,0xEBC8U,8);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00EBCA: addqw #1,%fp@(-32702) */
    { STEP(c,0xEBCAU,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-32702)),t3);
    }
    /* 00EBCE: movew %d5,%a2@+ */
    { STEP(c,0xEBCEU,8);
    uint32_t t1=(c->d[5]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    /* 00EBD0: asrw #5,%d0 */
    { STEP(c,0xEBD0U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),5U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00EBD2: addiw #230,%d0 */
    { STEP(c,0xEBD2U,8);
    uint32_t t1=0xE6U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00EBD6: movew %d0,%a2@+ */
    { STEP(c,0xEBD6U,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
L_00EBD8: /* moveal %a0@,%a0 */
    { STEP(c,0xEBD8U,12);
    uint32_t t1=RD32(c,c->a[0]);
    c->a[0]=(uint32_t)(t1);
    }
    /* 00EBDA: dbf %d2,0xeb88 */
    { STEP(c,0xEBDAU,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[2]-1); c->d[2]=(c->d[2]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_00EB88; c->cycles+=4; } else c->cycles+=2;
    }
    /* 00EBDE: rts  */
    { STEP(c,0xEBDEU,16);
    c->a[7]+=4; return;
    }
}
