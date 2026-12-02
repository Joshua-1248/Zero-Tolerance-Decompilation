static void retail_reference(ZTCpu *c) {
    goto L_00E816;
L_00E816: /* movew %fp@(-29204),%d0 */
    { STEP(c,0xE816U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29204)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E81A: cmpiw #1280,%d0 */
    { STEP(c,0xE81AU,8);
    uint32_t t1=0x500U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00E81E: bccs 0xe82a */
    { STEP(c,0xE81EU,10);
    if(CC_CC(c)) goto L_00E82A;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00E820: moveb %d0,%d3 */
    { STEP(c,0xE820U,4);
    uint32_t t1=(c->d[0]&0xFFU);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00E822: movew #1280,%d0 */
    { STEP(c,0xE822U,8);
    uint32_t t1=0x500U;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E826: moveb %d3,%d0 */
    { STEP(c,0xE826U,4);
    uint32_t t1=(c->d[3]&0xFFU);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00E828: bras 0xe838 */
    { STEP(c,0xE828U,10);
    goto L_00E838;
    }
L_00E82A: /* cmpiw #6912,%d0 */
    { STEP(c,0xE82AU,8);
    uint32_t t1=0x1B00U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00E82E: bcss 0xe838 */
    { STEP(c,0xE82EU,10);
    if(CC_CS(c)) goto L_00E838;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00E830: moveb %d0,%d3 */
    { STEP(c,0xE830U,4);
    uint32_t t1=(c->d[0]&0xFFU);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00E832: movew #6912,%d0 */
    { STEP(c,0xE832U,8);
    uint32_t t1=0x1B00U;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E836: moveb %d3,%d0 */
    { STEP(c,0xE836U,4);
    uint32_t t1=(c->d[3]&0xFFU);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
L_00E838: /* movew %d0,%fp@(-29208) */
    { STEP(c,0xE838U,12);
    uint32_t t1=(c->d[0]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29208)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E83C: movew %fp@(-29202),%d0 */
    { STEP(c,0xE83CU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29202)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E840: cmpiw #1280,%d0 */
    { STEP(c,0xE840U,8);
    uint32_t t1=0x500U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00E844: bccs 0xe850 */
    { STEP(c,0xE844U,10);
    if(CC_CC(c)) goto L_00E850;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00E846: moveb %d0,%d3 */
    { STEP(c,0xE846U,4);
    uint32_t t1=(c->d[0]&0xFFU);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    goto low_y;
L_00E850: /* cmpiw #6912,%d0 */
    { STEP(c,0xE850U,8);
    uint32_t t1=0x1B00U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00E854: bcss 0xe85e */
    { STEP(c,0xE854U,10);
    if(CC_CS(c)) goto L_00E85E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00E856: moveb %d0,%d3 */
    { STEP(c,0xE856U,4);
    uint32_t t1=(c->d[0]&0xFFU);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00E858: movew #6912,%d0 */
    { STEP(c,0xE858U,8);
    uint32_t t1=0x1B00U;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E85C: moveb %d3,%d0 */
    { STEP(c,0xE85CU,4);
    uint32_t t1=(c->d[3]&0xFFU);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
L_00E85E: /* movew %d0,%fp@(-29206) */
    { STEP(c,0xE85EU,12);
    uint32_t t1=(c->d[0]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29206)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
return;
low_y: /* movew #1280,%d0 */
    { STEP(c,0xE848U,8);
    uint32_t t1=0x500U;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E84C: moveb %d3,%d0 */
    { STEP(c,0xE84CU,4);
    uint32_t t1=(c->d[3]&0xFFU);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00E84E: bras 0xe85e */
    { STEP(c,0xE84EU,10);
    goto L_00E85E;
    }
}
