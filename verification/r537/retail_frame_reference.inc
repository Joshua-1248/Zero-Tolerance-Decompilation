static void ref_scroll(ZTCpu*c){
    /* 0015F8: movew %fp@(-28632),%d2 */
    { STEP(c,0x15F8U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-28632)));
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 0015FC: lslw #2,%d2 */
    { STEP(c,0x15FCU,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[2]&0xFFFFU),2U,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 0015FE: movew %fp@(-28306),%d0 */
    { STEP(c,0x15FEU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-28306)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 001602: asrw #5,%d0 */
    { STEP(c,0x1602U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),5U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 001604: addw %d0,%d2 */
    { STEP(c,0x1604U,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 001606: subiw #32,%d2 */
    { STEP(c,0x1606U,8);
    uint32_t t1=0x20U;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
}
static void ref_reset(ZTCpu*c){
    /* 001634: movew #1,%fp@(-32702) */
    { STEP(c,0x1634U,16);
    uint32_t t1=0x1U;
    WR16(c,(c->a[6]+(uint32_t)(-32702)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00163A: lea %fp@(-32700),%a0 */
    { STEP(c,0x163AU,8);
    c->a[0]=(uint32_t)((c->a[6]+(uint32_t)(-32700)));
    }
    /* 00163E: movel %a0,%fp@(-32706) */
    { STEP(c,0x163EU,16);
    uint32_t t1=c->a[0];
    WR32(c,(c->a[6]+(uint32_t)(-32706)),t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
}
static void ref_tick(ZTCpu*c){
    /* addqw #1,%fp@(-29002) */
    { STEP(c,0x23C2U,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29002)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-29002)),t3);
    }
    /* 0023C6: movew %fp@(-29002),%d0 */
    { STEP(c,0x23C6U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29002)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 0023CA: lea %fp@(15574),%a0 */
    { STEP(c,0x23CAU,8);
    c->a[0]=(uint32_t)((c->a[6]+(uint32_t)(15574)));
    }
    /* 0023CE: lea %fp@(-7226),%a1 */
    { STEP(c,0x23CEU,8);
    c->a[1]=(uint32_t)((c->a[6]+(uint32_t)(-7226)));
    }
    /* 0023D2: movew %a0@,%d3 */
    { STEP(c,0x23D2U,8);
    uint32_t t1=RD16(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
}
