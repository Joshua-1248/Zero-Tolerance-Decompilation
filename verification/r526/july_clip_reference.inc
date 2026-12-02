L_00CCB6: /* movew %a2@(12),%fp@(-29082) */
    { STEP(c,0xD4E4U,20);
    uint32_t t1=RD16(c,(c->a[2]+(uint32_t)(12)));
    WR16(c,(c->a[6]+(uint32_t)(-29040)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CCBC: bpls 0xccc0 */
    { STEP(c,0xD4EAU,10);
    if(CC_PL(c)) goto L_00CCC0;
    c->cycles+=-2; /* branch not taken */
    }
L_00CCBE: /* rts  */
    { STEP(c,0xD4ECU,16);
    c->a[7]+=4; return;
    }
L_00CCC0: /* movew %a3@(12),%fp@(-29078) */
    { STEP(c,0xD4EEU,20);
    uint32_t t1=RD16(c,(c->a[3]+(uint32_t)(12)));
    WR16(c,(c->a[6]+(uint32_t)(-29036)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CCC6: bmis 0xccbe */
    { STEP(c,0xD4F4U,10);
    if(CC_MI(c)) goto L_00CCBE;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CCC8: movew %a3@(14),%fp@(-29080) */
    { STEP(c,0xD4F6U,20);
    uint32_t t1=RD16(c,(c->a[3]+(uint32_t)(14)));
    WR16(c,(c->a[6]+(uint32_t)(-29038)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CCCE: bmis 0xccbe */
    { STEP(c,0xD4FCU,10);
    if(CC_MI(c)) goto L_00CCBE;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CCD0: movew %a2@(14),%fp@(-29084) */
    { STEP(c,0xD4FEU,20);
    uint32_t t1=RD16(c,(c->a[2]+(uint32_t)(14)));
    WR16(c,(c->a[6]+(uint32_t)(-29042)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CCD6: bpls 0xccdc */
    { STEP(c,0xD504U,10);
    if(CC_PL(c)) goto L_00CCDC;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CCD8: clrw %fp@(-29084) */
    { STEP(c,0xD506U,16);
    WR16(c,(c->a[6]+(uint32_t)(-29042)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
L_00CCDC: /* cmpiw #128,%fp@(-29084) */
    { STEP(c,0xD50AU,16);
    uint32_t t1=0x80U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29042)));
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00CCE2: bges 0xccbe */
    { STEP(c,0xD510U,10);
    if(CC_GE(c)) goto L_00CCBE;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CCE4: cmpiw #128,%fp@(-29080) */
    { STEP(c,0xD512U,16);
    uint32_t t1=0x80U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29038)));
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00CCEA: blts 0xccf2 */
    { STEP(c,0xD518U,10);
    if(CC_LT(c)) goto L_00CCF2;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CCEC: movew #127,%fp@(-29080) */
    { STEP(c,0xD51AU,16);
    uint32_t t1=0x7FU;
    WR16(c,(c->a[6]+(uint32_t)(-29038)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00CCF2: *accepted=1;return;
