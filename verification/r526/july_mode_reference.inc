L_00CE0A: /* tstw %fp@(-28302) */
    { STEP(c,0xD634U,12);
    FLAGS_NZ(c,RD16(c,(c->a[6]+(uint32_t)(-28232))),2); c->v=0; c->cf=0;
    }
    /* 00CE0E: bnew 0xd0c4 */
    { STEP(c,0xD638U,10);
    if(CC_NE(c)) goto L_00D0C4;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CE12: tstw %fp@(-29158) */
    { STEP(c,0xD63CU,12);
    FLAGS_NZ(c,RD16(c,(c->a[6]+(uint32_t)(-29144))),2); c->v=0; c->cf=0;
    }
    /* 00CE16: bnew 0xd186 */
    { STEP(c,0xD640U,10);
    if(CC_NE(c)) goto L_00D186;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CE1A: tstw %fp@(-28578) */
    { STEP(c,0xD644U,12);
    FLAGS_NZ(c,RD16(c,(c->a[6]+(uint32_t)(-28524))),2); c->v=0; c->cf=0;
    }
    /* 00CE1E: bpls 0xce28 */
    { STEP(c,0xD648U,10);
    if(CC_PL(c)) goto L_00CE28;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CE20: tstw %fp@(-28576) */
    { STEP(c,0xD64AU,12);
    FLAGS_NZ(c,RD16(c,(c->a[6]+(uint32_t)(-28522))),2); c->v=0; c->cf=0;
    }
    /* 00CE24: bplw 0xcf30 */
    { STEP(c,0xD64EU,10);
    if(CC_PL(c)) goto L_00CF30;
    c->cycles+=2; /* branch not taken */
    }
L_00CE28: *path=ZT_SPAN_MODE_NORMAL;return;
L_00D0C4: *path=ZT_SPAN_MODE_SPECIAL;return;
L_00D186: *path=ZT_SPAN_MODE_SCALED;return;
L_00CF30: *path=ZT_SPAN_MODE_MASKED;return;
