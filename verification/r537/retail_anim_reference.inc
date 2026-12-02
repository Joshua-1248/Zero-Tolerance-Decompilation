static void f_0023D8(ZTCpu*c);
static void f_0023F0(ZTCpu*c);
static void f_0023F2(ZTCpu*c);
static void f_0023FC(ZTCpu*c);
static void f_002400(ZTCpu*c);
static void f_0023D8(ZTCpu *c) {
    goto L_0023D8;
L_0023D8: /* subqb #1,%a0@(2) */
    { STEP(c,0x23D8U,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD8(c,(c->a[0]+(uint32_t)(2)));
    uint32_t t3=SUB_FLAGS(c,t2,t1,1,1);
    WR8(c,(c->a[0]+(uint32_t)(2)),t3);
    }
    /* 0023DC: bnew 0x23fc */
    { STEP(c,0x23DCU,10);
    if(CC_NE(c)) goto T_0023FC;
    c->cycles+=2; /* branch not taken */
    }
    /* 0023E0: moveb %a0@(3),%a0@(2) */
    { STEP(c,0x23E0U,20);
    uint32_t t1=RD8(c,(c->a[0]+(uint32_t)(3)));
    WR8(c,(c->a[0]+(uint32_t)(2)),t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0023E6: movew %a0@(4),%d0 */
    { STEP(c,0x23E6U,12);
    uint32_t t1=RD16(c,(c->a[0]+(uint32_t)(4)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 0023EA: lea %a0@(0,%d0:w),%a2 */
    { STEP(c,0x23EAU,12);
    c->a[2]=(uint32_t)((c->a[0]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[0]));
    }
    /* 0023EE: movew %a2@+,%d0 */
    { STEP(c,0x23EEU,8);
    uint32_t t1=c->a[2];
    uint32_t t2=RD16(c,t1);
    c->a[2]+=2;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    f_0023F0(c); return; /* flow continues into original entry 0023F0 */
T_0023FC: f_0023FC(c); return; /* flow continues into original entry 0023FC */
}
static void f_0023F0(ZTCpu *c) {
    goto L_0023F0;
L_0023F0: /* bmis 0x23f8 */
    { STEP(c,0x23F0U,10);
    if(CC_MI(c)) goto L_0023F8;
    c->cycles+=-2; /* branch not taken */
    }
    f_0023F2(c); return; /* flow continues into original entry 0023F2 */
L_0023F8: /* movew %a2@+,%a0@(4) */
    { STEP(c,0x23F8U,16);
    uint32_t t1=c->a[2];
    uint32_t t2=RD16(c,t1);
    c->a[2]+=2;
    WR16(c,(c->a[0]+(uint32_t)(4)),t2);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    f_0023FC(c); return; /* flow continues into original entry 0023FC */
}
static void f_0023F2(ZTCpu *c) {
    goto L_0023F2;
L_0023EE: /* movew %a2@+,%d0 */
    { STEP(c,0x23EEU,8);
    uint32_t t1=c->a[2];
    uint32_t t2=RD16(c,t1);
    c->a[2]+=2;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    f_0023F0(c); return; /* flow continues into original entry 0023F0 */
L_0023F2: /* movew %a2@+,%a1@(0,%d0:w) */
    { STEP(c,0x23F2U,18);
    uint32_t t1=c->a[2];
    uint32_t t2=RD16(c,t1);
    c->a[2]+=2;
    WR16(c,(c->a[1]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[0]),t2);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 0023F6: bras 0x23ee */
    { STEP(c,0x23F6U,10);
    goto L_0023EE;
    }
}
static void f_0023FC(ZTCpu *c) {
    goto L_0023FC;
L_0023FC: /* lea %a0@(0,%d3:w),%a0 */
    { STEP(c,0x23FCU,12);
    c->a[0]=(uint32_t)((c->a[0]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[3]));
    }
    f_002400(c); return; /* flow continues into original entry 002400 */
}
static void f_002400(ZTCpu *c) {
    goto L_002400;
L_0023D2: /* movew %a0@,%d3 */
    { STEP(c,0x23D2U,8);
    uint32_t t1=RD16(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 0023D4: beqw 0x2402 */
    { STEP(c,0x23D4U,10);
    if(CC_EQ(c)) goto L_002402;
    c->cycles+=2; /* branch not taken */
    }
    f_0023D8(c); return; /* flow continues into original entry 0023D8 */
L_002400: /* bras 0x23d2 */
    { STEP(c,0x2400U,10);
    goto L_0023D2;
    }
L_002402: /* rts  */
    { STEP(c,0x2402U,16);
    c->a[7]+=4; return;
    }
}
