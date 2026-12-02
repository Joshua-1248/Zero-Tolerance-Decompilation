/* R521: byte-identical retail game/view callback function bodies. Included after native function declarations. */
static void f_004766(ZTCpu *c) {
    goto L_004766;
L_004766: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4766U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004768(c); return; /* flow continues into original entry 004768 */
}

static void f_004768(ZTCpu *c) {
    goto L_004768;
L_004768: /* addqw #4,%a0 */
    { STEP(c,0x4768U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00476A(c); return; /* flow continues into original entry 00476A */
}

static void f_00476A(ZTCpu *c) {
    goto L_00476A;
L_00476A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x476AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00476C(c); return; /* flow continues into original entry 00476C */
}

static void f_00476C(ZTCpu *c) {
    goto L_00476C;
L_00476C: /* addqw #4,%a0 */
    { STEP(c,0x476CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00476E(c); return; /* flow continues into original entry 00476E */
}

static void f_00476E(ZTCpu *c) {
    goto L_00476E;
L_00476E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x476EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004770(c); return; /* flow continues into original entry 004770 */
}

static void f_004770(ZTCpu *c) {
    goto L_004770;
L_004770: /* addqw #4,%a0 */
    { STEP(c,0x4770U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004772(c); return; /* flow continues into original entry 004772 */
}

static void f_004772(ZTCpu *c) {
    goto L_004772;
L_004772: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4772U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004774(c); return; /* flow continues into original entry 004774 */
}

static void f_004774(ZTCpu *c) {
    goto L_004774;
L_004774: /* addqw #4,%a0 */
    { STEP(c,0x4774U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004776(c); return; /* flow continues into original entry 004776 */
}

static void f_004776(ZTCpu *c) {
    goto L_004776;
L_004776: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4776U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004778(c); return; /* flow continues into original entry 004778 */
}

static void f_004778(ZTCpu *c) {
    goto L_004778;
L_004778: /* addqw #4,%a0 */
    { STEP(c,0x4778U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00477A(c); return; /* flow continues into original entry 00477A */
}

static void f_00477A(ZTCpu *c) {
    goto L_00477A;
L_00477A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x477AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00477C(c); return; /* flow continues into original entry 00477C */
}

static void f_00477C(ZTCpu *c) {
    goto L_00477C;
L_00477C: /* addqw #4,%a0 */
    { STEP(c,0x477CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00477E(c); return; /* flow continues into original entry 00477E */
}

static void f_00477E(ZTCpu *c) {
    goto L_00477E;
L_00477E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x477EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004780(c); return; /* flow continues into original entry 004780 */
}

static void f_004780(ZTCpu *c) {
    goto L_004780;
L_004780: /* addqw #4,%a0 */
    { STEP(c,0x4780U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004782(c); return; /* flow continues into original entry 004782 */
}

static void f_004782(ZTCpu *c) {
    goto L_004782;
L_004782: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4782U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004784(c); return; /* flow continues into original entry 004784 */
}

static void f_004784(ZTCpu *c) {
    goto L_004784;
L_004784: /* addqw #4,%a0 */
    { STEP(c,0x4784U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004786(c); return; /* flow continues into original entry 004786 */
}

static void f_004786(ZTCpu *c) {
    goto L_004786;
L_004786: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4786U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004788(c); return; /* flow continues into original entry 004788 */
}

static void f_004788(ZTCpu *c) {
    goto L_004788;
L_004788: /* addqw #4,%a0 */
    { STEP(c,0x4788U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00478A(c); return; /* flow continues into original entry 00478A */
}

static void f_00478A(ZTCpu *c) {
    goto L_00478A;
L_00478A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x478AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00478C(c); return; /* flow continues into original entry 00478C */
}

static void f_00478C(ZTCpu *c) {
    goto L_00478C;
L_00478C: /* addqw #4,%a0 */
    { STEP(c,0x478CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00478E(c); return; /* flow continues into original entry 00478E */
}

static void f_00478E(ZTCpu *c) {
    goto L_00478E;
L_00478E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x478EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004790(c); return; /* flow continues into original entry 004790 */
}

static void f_004790(ZTCpu *c) {
    goto L_004790;
L_004790: /* addqw #4,%a0 */
    { STEP(c,0x4790U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004792(c); return; /* flow continues into original entry 004792 */
}

static void f_004792(ZTCpu *c) {
    goto L_004792;
L_004792: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4792U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004794(c); return; /* flow continues into original entry 004794 */
}

static void f_004794(ZTCpu *c) {
    goto L_004794;
L_004794: /* addqw #4,%a0 */
    { STEP(c,0x4794U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004796(c); return; /* flow continues into original entry 004796 */
}

static void f_004796(ZTCpu *c) {
    goto L_004796;
L_004796: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4796U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004798(c); return; /* flow continues into original entry 004798 */
}

static void f_004798(ZTCpu *c) {
    goto L_004798;
L_004798: /* addqw #4,%a0 */
    { STEP(c,0x4798U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00479A(c); return; /* flow continues into original entry 00479A */
}

static void f_00479A(ZTCpu *c) {
    goto L_00479A;
L_00479A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x479AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00479C(c); return; /* flow continues into original entry 00479C */
}

static void f_00479C(ZTCpu *c) {
    goto L_00479C;
L_00479C: /* addqw #4,%a0 */
    { STEP(c,0x479CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00479E(c); return; /* flow continues into original entry 00479E */
}

static void f_00479E(ZTCpu *c) {
    goto L_00479E;
L_00479E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x479EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047A0(c); return; /* flow continues into original entry 0047A0 */
}

static void f_0047A0(ZTCpu *c) {
    goto L_0047A0;
L_0047A0: /* addqw #4,%a0 */
    { STEP(c,0x47A0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047A2(c); return; /* flow continues into original entry 0047A2 */
}

static void f_0047A2(ZTCpu *c) {
    goto L_0047A2;
L_0047A2: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47A2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047A4(c); return; /* flow continues into original entry 0047A4 */
}

static void f_0047A4(ZTCpu *c) {
    goto L_0047A4;
L_0047A4: /* addqw #4,%a0 */
    { STEP(c,0x47A4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047A6(c); return; /* flow continues into original entry 0047A6 */
}

static void f_0047A6(ZTCpu *c) {
    goto L_0047A6;
L_0047A6: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47A6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047A8(c); return; /* flow continues into original entry 0047A8 */
}

static void f_0047A8(ZTCpu *c) {
    goto L_0047A8;
L_0047A8: /* addqw #4,%a0 */
    { STEP(c,0x47A8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047AA(c); return; /* flow continues into original entry 0047AA */
}

static void f_0047AA(ZTCpu *c) {
    goto L_0047AA;
L_0047AA: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47AAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047AC(c); return; /* flow continues into original entry 0047AC */
}

static void f_0047AC(ZTCpu *c) {
    goto L_0047AC;
L_0047AC: /* addqw #4,%a0 */
    { STEP(c,0x47ACU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047AE(c); return; /* flow continues into original entry 0047AE */
}

static void f_0047AE(ZTCpu *c) {
    goto L_0047AE;
L_0047AE: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47AEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047B0(c); return; /* flow continues into original entry 0047B0 */
}

static void f_0047B0(ZTCpu *c) {
    goto L_0047B0;
L_0047B0: /* addqw #4,%a0 */
    { STEP(c,0x47B0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047B2(c); return; /* flow continues into original entry 0047B2 */
}

static void f_0047B2(ZTCpu *c) {
    goto L_0047B2;
L_0047B2: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47B2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047B4(c); return; /* flow continues into original entry 0047B4 */
}

static void f_0047B4(ZTCpu *c) {
    goto L_0047B4;
L_0047B4: /* addqw #4,%a0 */
    { STEP(c,0x47B4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047B6(c); return; /* flow continues into original entry 0047B6 */
}

static void f_0047B6(ZTCpu *c) {
    goto L_0047B6;
L_0047B6: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47B6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047B8(c); return; /* flow continues into original entry 0047B8 */
}

static void f_0047B8(ZTCpu *c) {
    goto L_0047B8;
L_0047B8: /* addqw #4,%a0 */
    { STEP(c,0x47B8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047BA(c); return; /* flow continues into original entry 0047BA */
}

static void f_0047BA(ZTCpu *c) {
    goto L_0047BA;
L_0047BA: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47BAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047BC(c); return; /* flow continues into original entry 0047BC */
}

static void f_0047BC(ZTCpu *c) {
    goto L_0047BC;
L_0047BC: /* addqw #4,%a0 */
    { STEP(c,0x47BCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047BE(c); return; /* flow continues into original entry 0047BE */
}

static void f_0047BE(ZTCpu *c) {
    goto L_0047BE;
L_0047BE: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47BEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047C0(c); return; /* flow continues into original entry 0047C0 */
}

static void f_0047C0(ZTCpu *c) {
    goto L_0047C0;
L_0047C0: /* addqw #4,%a0 */
    { STEP(c,0x47C0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047C2(c); return; /* flow continues into original entry 0047C2 */
}

static void f_0047C2(ZTCpu *c) {
    goto L_0047C2;
L_0047C2: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47C2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047C4(c); return; /* flow continues into original entry 0047C4 */
}

static void f_0047C4(ZTCpu *c) {
    goto L_0047C4;
L_0047C4: /* addqw #4,%a0 */
    { STEP(c,0x47C4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047C6(c); return; /* flow continues into original entry 0047C6 */
}

static void f_0047C6(ZTCpu *c) {
    goto L_0047C6;
L_0047C6: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47C6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047C8(c); return; /* flow continues into original entry 0047C8 */
}

static void f_0047C8(ZTCpu *c) {
    goto L_0047C8;
L_0047C8: /* addqw #4,%a0 */
    { STEP(c,0x47C8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047CA(c); return; /* flow continues into original entry 0047CA */
}

static void f_0047CA(ZTCpu *c) {
    goto L_0047CA;
L_0047CA: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47CAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047CC(c); return; /* flow continues into original entry 0047CC */
}

static void f_0047CC(ZTCpu *c) {
    goto L_0047CC;
L_0047CC: /* addqw #4,%a0 */
    { STEP(c,0x47CCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047CE(c); return; /* flow continues into original entry 0047CE */
}

static void f_0047CE(ZTCpu *c) {
    goto L_0047CE;
L_0047CE: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47CEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047D0(c); return; /* flow continues into original entry 0047D0 */
}

static void f_0047D0(ZTCpu *c) {
    goto L_0047D0;
L_0047D0: /* addqw #4,%a0 */
    { STEP(c,0x47D0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047D2(c); return; /* flow continues into original entry 0047D2 */
}

static void f_0047D2(ZTCpu *c) {
    goto L_0047D2;
L_0047D2: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47D2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047D4(c); return; /* flow continues into original entry 0047D4 */
}

static void f_0047D4(ZTCpu *c) {
    goto L_0047D4;
L_0047D4: /* addqw #4,%a0 */
    { STEP(c,0x47D4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047D6(c); return; /* flow continues into original entry 0047D6 */
}

static void f_0047D6(ZTCpu *c) {
    goto L_0047D6;
L_0047D6: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47D6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047D8(c); return; /* flow continues into original entry 0047D8 */
}

static void f_0047D8(ZTCpu *c) {
    goto L_0047D8;
L_0047D8: /* addqw #4,%a0 */
    { STEP(c,0x47D8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047DA(c); return; /* flow continues into original entry 0047DA */
}

static void f_0047DA(ZTCpu *c) {
    goto L_0047DA;
L_0047DA: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47DAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047DC(c); return; /* flow continues into original entry 0047DC */
}

static void f_0047DC(ZTCpu *c) {
    goto L_0047DC;
L_0047DC: /* addqw #4,%a0 */
    { STEP(c,0x47DCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047DE(c); return; /* flow continues into original entry 0047DE */
}

static void f_0047DE(ZTCpu *c) {
    goto L_0047DE;
L_0047DE: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47DEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047E0(c); return; /* flow continues into original entry 0047E0 */
}

static void f_0047E0(ZTCpu *c) {
    goto L_0047E0;
L_0047E0: /* addqw #4,%a0 */
    { STEP(c,0x47E0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047E2(c); return; /* flow continues into original entry 0047E2 */
}

static void f_0047E2(ZTCpu *c) {
    goto L_0047E2;
L_0047E2: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47E2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047E4(c); return; /* flow continues into original entry 0047E4 */
}

static void f_0047E4(ZTCpu *c) {
    goto L_0047E4;
L_0047E4: /* addqw #4,%a0 */
    { STEP(c,0x47E4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047E6(c); return; /* flow continues into original entry 0047E6 */
}

static void f_0047E6(ZTCpu *c) {
    goto L_0047E6;
L_0047E6: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47E6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047E8(c); return; /* flow continues into original entry 0047E8 */
}

static void f_0047E8(ZTCpu *c) {
    goto L_0047E8;
L_0047E8: /* addqw #4,%a0 */
    { STEP(c,0x47E8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047EA(c); return; /* flow continues into original entry 0047EA */
}

static void f_0047EA(ZTCpu *c) {
    goto L_0047EA;
L_0047EA: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47EAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047EC(c); return; /* flow continues into original entry 0047EC */
}

static void f_0047EC(ZTCpu *c) {
    goto L_0047EC;
L_0047EC: /* addqw #4,%a0 */
    { STEP(c,0x47ECU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047EE(c); return; /* flow continues into original entry 0047EE */
}

static void f_0047EE(ZTCpu *c) {
    goto L_0047EE;
L_0047EE: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47EEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047F0(c); return; /* flow continues into original entry 0047F0 */
}

static void f_0047F0(ZTCpu *c) {
    goto L_0047F0;
L_0047F0: /* addqw #4,%a0 */
    { STEP(c,0x47F0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047F2(c); return; /* flow continues into original entry 0047F2 */
}

static void f_0047F2(ZTCpu *c) {
    goto L_0047F2;
L_0047F2: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47F2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047F4(c); return; /* flow continues into original entry 0047F4 */
}

static void f_0047F4(ZTCpu *c) {
    goto L_0047F4;
L_0047F4: /* addqw #4,%a0 */
    { STEP(c,0x47F4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047F6(c); return; /* flow continues into original entry 0047F6 */
}

static void f_0047F6(ZTCpu *c) {
    goto L_0047F6;
L_0047F6: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47F6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047F8(c); return; /* flow continues into original entry 0047F8 */
}

static void f_0047F8(ZTCpu *c) {
    goto L_0047F8;
L_0047F8: /* addqw #4,%a0 */
    { STEP(c,0x47F8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047FA(c); return; /* flow continues into original entry 0047FA */
}

static void f_0047FA(ZTCpu *c) {
    goto L_0047FA;
L_0047FA: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47FAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0047FC(c); return; /* flow continues into original entry 0047FC */
}

static void f_0047FC(ZTCpu *c) {
    goto L_0047FC;
L_0047FC: /* addqw #4,%a0 */
    { STEP(c,0x47FCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0047FE(c); return; /* flow continues into original entry 0047FE */
}

static void f_0047FE(ZTCpu *c) {
    goto L_0047FE;
L_0047FE: /* moveb %a5@+,%a0@ */
    { STEP(c,0x47FEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004800(c); return; /* flow continues into original entry 004800 */
}

static void f_004800(ZTCpu *c) {
    goto L_004800;
L_004800: /* addqw #4,%a0 */
    { STEP(c,0x4800U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004802(c); return; /* flow continues into original entry 004802 */
}

static void f_004802(ZTCpu *c) {
    goto L_004802;
L_004802: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4802U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004804(c); return; /* flow continues into original entry 004804 */
}

static void f_004804(ZTCpu *c) {
    goto L_004804;
L_004804: /* addqw #4,%a0 */
    { STEP(c,0x4804U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004806(c); return; /* flow continues into original entry 004806 */
}

static void f_004806(ZTCpu *c) {
    goto L_004806;
L_004806: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4806U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004808(c); return; /* flow continues into original entry 004808 */
}

static void f_004808(ZTCpu *c) {
    goto L_004808;
L_004808: /* addqw #4,%a0 */
    { STEP(c,0x4808U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00480A(c); return; /* flow continues into original entry 00480A */
}

static void f_00480A(ZTCpu *c) {
    goto L_00480A;
L_00480A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x480AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00480C(c); return; /* flow continues into original entry 00480C */
}

static void f_00480C(ZTCpu *c) {
    goto L_00480C;
L_00480C: /* addqw #4,%a0 */
    { STEP(c,0x480CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00480E(c); return; /* flow continues into original entry 00480E */
}

static void f_00480E(ZTCpu *c) {
    goto L_00480E;
L_00480E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x480EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004810(c); return; /* flow continues into original entry 004810 */
}

static void f_004810(ZTCpu *c) {
    goto L_004810;
L_004810: /* addqw #4,%a0 */
    { STEP(c,0x4810U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004812(c); return; /* flow continues into original entry 004812 */
}

static void f_004812(ZTCpu *c) {
    goto L_004812;
L_004812: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4812U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004814(c); return; /* flow continues into original entry 004814 */
}

static void f_004814(ZTCpu *c) {
    goto L_004814;
L_004814: /* addqw #4,%a0 */
    { STEP(c,0x4814U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004816(c); return; /* flow continues into original entry 004816 */
}

static void f_004816(ZTCpu *c) {
    goto L_004816;
L_004816: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4816U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004818(c); return; /* flow continues into original entry 004818 */
}

static void f_004818(ZTCpu *c) {
    goto L_004818;
L_004818: /* addqw #4,%a0 */
    { STEP(c,0x4818U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00481A(c); return; /* flow continues into original entry 00481A */
}

static void f_00481A(ZTCpu *c) {
    goto L_00481A;
L_00481A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x481AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00481C(c); return; /* flow continues into original entry 00481C */
}

static void f_00481C(ZTCpu *c) {
    goto L_00481C;
L_00481C: /* addqw #4,%a0 */
    { STEP(c,0x481CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00481E(c); return; /* flow continues into original entry 00481E */
}

static void f_00481E(ZTCpu *c) {
    goto L_00481E;
L_00481E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x481EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004820(c); return; /* flow continues into original entry 004820 */
}

static void f_004820(ZTCpu *c) {
    goto L_004820;
L_004820: /* addqw #4,%a0 */
    { STEP(c,0x4820U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004822(c); return; /* flow continues into original entry 004822 */
}

static void f_004822(ZTCpu *c) {
    goto L_004822;
L_004822: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4822U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004824(c); return; /* flow continues into original entry 004824 */
}

static void f_004824(ZTCpu *c) {
    goto L_004824;
L_004824: /* addqw #4,%a0 */
    { STEP(c,0x4824U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004826(c); return; /* flow continues into original entry 004826 */
}

static void f_004826(ZTCpu *c) {
    goto L_004826;
L_004826: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4826U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004828(c); return; /* flow continues into original entry 004828 */
}

static void f_004828(ZTCpu *c) {
    goto L_004828;
L_004828: /* addqw #4,%a0 */
    { STEP(c,0x4828U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00482A(c); return; /* flow continues into original entry 00482A */
}

static void f_00482A(ZTCpu *c) {
    goto L_00482A;
L_00482A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x482AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00482C(c); return; /* flow continues into original entry 00482C */
}

static void f_00482C(ZTCpu *c) {
    goto L_00482C;
L_00482C: /* addqw #4,%a0 */
    { STEP(c,0x482CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00482E(c); return; /* flow continues into original entry 00482E */
}

static void f_00482E(ZTCpu *c) {
    goto L_00482E;
L_00482E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x482EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004830(c); return; /* flow continues into original entry 004830 */
}

static void f_004830(ZTCpu *c) {
    goto L_004830;
L_004830: /* addqw #4,%a0 */
    { STEP(c,0x4830U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004832(c); return; /* flow continues into original entry 004832 */
}

static void f_004832(ZTCpu *c) {
    goto L_004832;
L_004832: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4832U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004834(c); return; /* flow continues into original entry 004834 */
}

static void f_004834(ZTCpu *c) {
    goto L_004834;
L_004834: /* addqw #4,%a0 */
    { STEP(c,0x4834U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004836(c); return; /* flow continues into original entry 004836 */
}

static void f_004836(ZTCpu *c) {
    goto L_004836;
L_004836: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4836U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004838(c); return; /* flow continues into original entry 004838 */
}

static void f_004838(ZTCpu *c) {
    goto L_004838;
L_004838: /* addqw #4,%a0 */
    { STEP(c,0x4838U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00483A(c); return; /* flow continues into original entry 00483A */
}

static void f_00483A(ZTCpu *c) {
    goto L_00483A;
L_00483A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x483AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00483C(c); return; /* flow continues into original entry 00483C */
}

static void f_00483C(ZTCpu *c) {
    goto L_00483C;
L_00483C: /* addqw #4,%a0 */
    { STEP(c,0x483CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00483E(c); return; /* flow continues into original entry 00483E */
}

static void f_00483E(ZTCpu *c) {
    goto L_00483E;
L_00483E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x483EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004840(c); return; /* flow continues into original entry 004840 */
}

static void f_004840(ZTCpu *c) {
    goto L_004840;
L_004840: /* addqw #4,%a0 */
    { STEP(c,0x4840U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004842(c); return; /* flow continues into original entry 004842 */
}

static void f_004842(ZTCpu *c) {
    goto L_004842;
L_004842: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4842U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004844(c); return; /* flow continues into original entry 004844 */
}

static void f_004844(ZTCpu *c) {
    goto L_004844;
L_004844: /* addqw #4,%a0 */
    { STEP(c,0x4844U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004846(c); return; /* flow continues into original entry 004846 */
}

static void f_004846(ZTCpu *c) {
    goto L_004846;
L_004846: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4846U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004848(c); return; /* flow continues into original entry 004848 */
}

static void f_004848(ZTCpu *c) {
    goto L_004848;
L_004848: /* addqw #4,%a0 */
    { STEP(c,0x4848U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00484A(c); return; /* flow continues into original entry 00484A */
}

static void f_00484A(ZTCpu *c) {
    goto L_00484A;
L_00484A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x484AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00484C(c); return; /* flow continues into original entry 00484C */
}

static void f_00484C(ZTCpu *c) {
    goto L_00484C;
L_00484C: /* addqw #4,%a0 */
    { STEP(c,0x484CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00484E(c); return; /* flow continues into original entry 00484E */
}

static void f_00484E(ZTCpu *c) {
    goto L_00484E;
L_00484E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x484EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004850(c); return; /* flow continues into original entry 004850 */
}

static void f_004850(ZTCpu *c) {
    goto L_004850;
L_004850: /* addqw #4,%a0 */
    { STEP(c,0x4850U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004852(c); return; /* flow continues into original entry 004852 */
}

static void f_004852(ZTCpu *c) {
    goto L_004852;
L_004852: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4852U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004854(c); return; /* flow continues into original entry 004854 */
}

static void f_004854(ZTCpu *c) {
    goto L_004854;
L_004854: /* addqw #4,%a0 */
    { STEP(c,0x4854U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004856(c); return; /* flow continues into original entry 004856 */
}

static void f_004856(ZTCpu *c) {
    goto L_004856;
L_004856: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4856U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004858(c); return; /* flow continues into original entry 004858 */
}

static void f_004858(ZTCpu *c) {
    goto L_004858;
L_004858: /* addqw #4,%a0 */
    { STEP(c,0x4858U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00485A(c); return; /* flow continues into original entry 00485A */
}

static void f_00485A(ZTCpu *c) {
    goto L_00485A;
L_00485A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x485AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00485C(c); return; /* flow continues into original entry 00485C */
}

static void f_00485C(ZTCpu *c) {
    goto L_00485C;
L_00485C: /* addqw #4,%a0 */
    { STEP(c,0x485CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00485E(c); return; /* flow continues into original entry 00485E */
}

static void f_00485E(ZTCpu *c) {
    goto L_00485E;
L_00485E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x485EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004860(c); return; /* flow continues into original entry 004860 */
}

static void f_004860(ZTCpu *c) {
    goto L_004860;
L_004860: /* addqw #4,%a0 */
    { STEP(c,0x4860U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004862(c); return; /* flow continues into original entry 004862 */
}

static void f_004862(ZTCpu *c) {
    goto L_004862;
L_004862: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4862U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004864(c); return; /* flow continues into original entry 004864 */
}

static void f_004864(ZTCpu *c) {
    goto L_004864;
L_004864: /* addqw #4,%a0 */
    { STEP(c,0x4864U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004866(c); return; /* flow continues into original entry 004866 */
}

static void f_004866(ZTCpu *c) {
    goto L_004866;
L_004866: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4866U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004868(c); return; /* flow continues into original entry 004868 */
}

static void f_004868(ZTCpu *c) {
    goto L_004868;
L_004868: /* addqw #4,%a0 */
    { STEP(c,0x4868U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00486A(c); return; /* flow continues into original entry 00486A */
}

static void f_00486A(ZTCpu *c) {
    goto L_00486A;
L_00486A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x486AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00486C(c); return; /* flow continues into original entry 00486C */
}

static void f_00486C(ZTCpu *c) {
    goto L_00486C;
L_00486C: /* addqw #4,%a0 */
    { STEP(c,0x486CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00486E(c); return; /* flow continues into original entry 00486E */
}

static void f_00486E(ZTCpu *c) {
    goto L_00486E;
L_00486E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x486EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004870(c); return; /* flow continues into original entry 004870 */
}

static void f_004870(ZTCpu *c) {
    goto L_004870;
L_004870: /* addqw #4,%a0 */
    { STEP(c,0x4870U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004872(c); return; /* flow continues into original entry 004872 */
}

static void f_004872(ZTCpu *c) {
    goto L_004872;
L_004872: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4872U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004874(c); return; /* flow continues into original entry 004874 */
}

static void f_004874(ZTCpu *c) {
    goto L_004874;
L_004874: /* addqw #4,%a0 */
    { STEP(c,0x4874U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004876(c); return; /* flow continues into original entry 004876 */
}

static void f_004876(ZTCpu *c) {
    goto L_004876;
L_004876: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4876U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004878(c); return; /* flow continues into original entry 004878 */
}

static void f_004878(ZTCpu *c) {
    goto L_004878;
L_004878: /* addqw #4,%a0 */
    { STEP(c,0x4878U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00487A(c); return; /* flow continues into original entry 00487A */
}

static void f_00487A(ZTCpu *c) {
    goto L_00487A;
L_00487A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x487AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00487C(c); return; /* flow continues into original entry 00487C */
}

static void f_00487C(ZTCpu *c) {
    goto L_00487C;
L_00487C: /* addqw #4,%a0 */
    { STEP(c,0x487CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00487E(c); return; /* flow continues into original entry 00487E */
}

static void f_00487E(ZTCpu *c) {
    goto L_00487E;
L_00487E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x487EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004880(c); return; /* flow continues into original entry 004880 */
}

static void f_004880(ZTCpu *c) {
    goto L_004880;
L_004880: /* addqw #4,%a0 */
    { STEP(c,0x4880U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004882(c); return; /* flow continues into original entry 004882 */
}

static void f_004882(ZTCpu *c) {
    goto L_004882;
L_004882: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4882U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004884(c); return; /* flow continues into original entry 004884 */
}

static void f_004884(ZTCpu *c) {
    goto L_004884;
L_004884: /* addqw #4,%a0 */
    { STEP(c,0x4884U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004886(c); return; /* flow continues into original entry 004886 */
}

static void f_004886(ZTCpu *c) {
    goto L_004886;
L_004886: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4886U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004888(c); return; /* flow continues into original entry 004888 */
}

static void f_004888(ZTCpu *c) {
    goto L_004888;
L_004888: /* addqw #4,%a0 */
    { STEP(c,0x4888U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00488A(c); return; /* flow continues into original entry 00488A */
}

static void f_00488A(ZTCpu *c) {
    goto L_00488A;
L_00488A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x488AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00488C(c); return; /* flow continues into original entry 00488C */
}

static void f_00488C(ZTCpu *c) {
    goto L_00488C;
L_00488C: /* addqw #4,%a0 */
    { STEP(c,0x488CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00488E(c); return; /* flow continues into original entry 00488E */
}

static void f_00488E(ZTCpu *c) {
    goto L_00488E;
L_00488E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x488EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004890(c); return; /* flow continues into original entry 004890 */
}

static void f_004890(ZTCpu *c) {
    goto L_004890;
L_004890: /* addqw #4,%a0 */
    { STEP(c,0x4890U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004892(c); return; /* flow continues into original entry 004892 */
}

static void f_004892(ZTCpu *c) {
    goto L_004892;
L_004892: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4892U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004894(c); return; /* flow continues into original entry 004894 */
}

static void f_004894(ZTCpu *c) {
    goto L_004894;
L_004894: /* addqw #4,%a0 */
    { STEP(c,0x4894U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_004896(c); return; /* flow continues into original entry 004896 */
}

static void f_004896(ZTCpu *c) {
    goto L_004896;
L_004896: /* moveb %a5@+,%a0@ */
    { STEP(c,0x4896U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_004898(c); return; /* flow continues into original entry 004898 */
}

static void f_004898(ZTCpu *c) {
    goto L_004898;
L_004898: /* addqw #4,%a0 */
    { STEP(c,0x4898U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00489A(c); return; /* flow continues into original entry 00489A */
}

static void f_00489A(ZTCpu *c) {
    goto L_00489A;
L_00489A: /* moveb %a5@+,%a0@ */
    { STEP(c,0x489AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_00489C(c); return; /* flow continues into original entry 00489C */
}

static void f_00489C(ZTCpu *c) {
    goto L_00489C;
L_00489C: /* addqw #4,%a0 */
    { STEP(c,0x489CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_00489E(c); return; /* flow continues into original entry 00489E */
}

static void f_00489E(ZTCpu *c) {
    goto L_00489E;
L_00489E: /* moveb %a5@+,%a0@ */
    { STEP(c,0x489EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0048A0(c); return; /* flow continues into original entry 0048A0 */
}

static void f_0048A0(ZTCpu *c) {
    goto L_0048A0;
L_0048A0: /* addqw #4,%a0 */
    { STEP(c,0x48A0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0048A2(c); return; /* flow continues into original entry 0048A2 */
}

static void f_0048A2(ZTCpu *c) {
    goto L_0048A2;
L_0048A2: /* moveb %a5@+,%a0@ */
    { STEP(c,0x48A2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    f_0048A4(c); return; /* flow continues into original entry 0048A4 */
}

static void f_0048A4(ZTCpu *c) {
    goto L_0048A4;
L_0048A4: /* addqw #4,%a0 */
    { STEP(c,0x48A4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    f_0048A6(c); return; /* flow continues into original entry 0048A6 */
}

static void f_0048A6(ZTCpu *c) {
    goto L_0048A6;
L_0048A6: /* rts  */
    { STEP(c,0x48A6U,16);
    c->a[7]+=4; return;
    }
}

static void f_00717A(ZTCpu *c) {
    goto L_00717A;
L_00717A: /* moveal %sp@(4),%a3 */
    { STEP(c,0x717AU,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(4)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 00717E: jsr %a3@ */
    { STEP(c,0x717EU,16);
    {uint32_t tgt=c->a[3]; PUSH32(c,0x7180U); module_dispatch(c,tgt); if(c->fault) return; }
    }
    /* 007180: moveb %a1@(16),%a0@ */
    { STEP(c,0x7180U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(16)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007184: addqw #4,%a0 */
    { STEP(c,0x7184U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007186: moveb %a2@(16),%a0@ */
    { STEP(c,0x7186U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(16)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00718A: addqw #4,%a0 */
    { STEP(c,0x718AU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00718C: lea %a5@(2),%a5 */
    { STEP(c,0x718CU,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(2)));
    }
    /* 007190: moveal %sp@(8),%a3 */
    { STEP(c,0x7190U,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(8)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 007194: jmp %a3@ */
    { STEP(c,0x7194U,8);
    {uint32_t tgt=c->a[3]; module_dispatch(c,tgt); return;}
    }
}

static void f_007196(ZTCpu *c) {
    goto L_007196;
L_007196: /* moveal %sp@(4),%a3 */
    { STEP(c,0x7196U,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(4)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 00719A: jsr %a3@ */
    { STEP(c,0x719AU,16);
    {uint32_t tgt=c->a[3]; PUSH32(c,0x719CU); module_dispatch(c,tgt); if(c->fault) return; }
    }
    /* 00719C: moveb %a1@(8),%a0@ */
    { STEP(c,0x719CU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(8)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0071A0: addqw #4,%a0 */
    { STEP(c,0x71A0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0071A2: moveb %a1@(24),%a0@ */
    { STEP(c,0x71A2U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(24)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0071A6: addqw #4,%a0 */
    { STEP(c,0x71A6U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0071A8: moveb %a2@(8),%a0@ */
    { STEP(c,0x71A8U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(8)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0071AC: addqw #4,%a0 */
    { STEP(c,0x71ACU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0071AE: moveb %a2@(24),%a0@ */
    { STEP(c,0x71AEU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(24)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0071B2: addqw #4,%a0 */
    { STEP(c,0x71B2U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0071B4: lea %a5@(4),%a5 */
    { STEP(c,0x71B4U,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(4)));
    }
    /* 0071B8: moveal %sp@(8),%a3 */
    { STEP(c,0x71B8U,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(8)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 0071BC: jmp %a3@ */
    { STEP(c,0x71BCU,8);
    {uint32_t tgt=c->a[3]; module_dispatch(c,tgt); return;}
    }
}

static void f_0071BE(ZTCpu *c) {
    goto L_0071BE;
L_0071BE: /* moveal %sp@(4),%a3 */
    { STEP(c,0x71BEU,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(4)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 0071C2: jsr %a3@ */
    { STEP(c,0x71C2U,16);
    {uint32_t tgt=c->a[3]; PUSH32(c,0x71C4U); module_dispatch(c,tgt); if(c->fault) return; }
    }
    /* 0071C4: moveb %a1@(5),%a0@ */
    { STEP(c,0x71C4U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(5)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0071C8: addqw #4,%a0 */
    { STEP(c,0x71C8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0071CA: moveb %a1@(16),%a0@ */
    { STEP(c,0x71CAU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(16)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0071CE: addqw #4,%a0 */
    { STEP(c,0x71CEU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0071D0: moveb %a1@(26),%a0@ */
    { STEP(c,0x71D0U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(26)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0071D4: addqw #4,%a0 */
    { STEP(c,0x71D4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0071D6: moveb %a2@(5),%a0@ */
    { STEP(c,0x71D6U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(5)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0071DA: addqw #4,%a0 */
    { STEP(c,0x71DAU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0071DC: moveb %a2@(16),%a0@ */
    { STEP(c,0x71DCU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(16)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0071E0: addqw #4,%a0 */
    { STEP(c,0x71E0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0071E2: moveb %a2@(26),%a0@ */
    { STEP(c,0x71E2U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(26)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0071E6: addqw #4,%a0 */
    { STEP(c,0x71E6U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0071E8: lea %a5@(6),%a5 */
    { STEP(c,0x71E8U,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(6)));
    }
    /* 0071EC: moveal %sp@(8),%a3 */
    { STEP(c,0x71ECU,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(8)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 0071F0: jmp %a3@ */
    { STEP(c,0x71F0U,8);
    {uint32_t tgt=c->a[3]; module_dispatch(c,tgt); return;}
    }
}

static void f_0071F2(ZTCpu *c) {
    goto L_0071F2;
L_0071F2: /* moveal %sp@(4),%a3 */
    { STEP(c,0x71F2U,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(4)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 0071F6: jsr %a3@ */
    { STEP(c,0x71F6U,16);
    {uint32_t tgt=c->a[3]; PUSH32(c,0x71F8U); module_dispatch(c,tgt); if(c->fault) return; }
    }
    /* 0071F8: moveb %a1@(4),%a0@ */
    { STEP(c,0x71F8U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(4)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0071FC: addqw #4,%a0 */
    { STEP(c,0x71FCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0071FE: moveb %a1@(12),%a0@ */
    { STEP(c,0x71FEU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(12)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007202: addqw #4,%a0 */
    { STEP(c,0x7202U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007204: moveb %a1@(20),%a0@ */
    { STEP(c,0x7204U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(20)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007208: addqw #4,%a0 */
    { STEP(c,0x7208U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00720A: moveb %a1@(28),%a0@ */
    { STEP(c,0x720AU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(28)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00720E: addqw #4,%a0 */
    { STEP(c,0x720EU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007210: moveb %a2@(4),%a0@ */
    { STEP(c,0x7210U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(4)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007214: addqw #4,%a0 */
    { STEP(c,0x7214U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007216: moveb %a2@(12),%a0@ */
    { STEP(c,0x7216U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(12)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00721A: addqw #4,%a0 */
    { STEP(c,0x721AU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00721C: moveb %a2@(20),%a0@ */
    { STEP(c,0x721CU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(20)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007220: addqw #4,%a0 */
    { STEP(c,0x7220U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007222: moveb %a2@(28),%a0@ */
    { STEP(c,0x7222U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(28)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007226: addqw #4,%a0 */
    { STEP(c,0x7226U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007228: lea %a5@(8),%a5 */
    { STEP(c,0x7228U,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(8)));
    }
    /* 00722C: moveal %sp@(8),%a3 */
    { STEP(c,0x722CU,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(8)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 007230: jmp %a3@ */
    { STEP(c,0x7230U,8);
    {uint32_t tgt=c->a[3]; module_dispatch(c,tgt); return;}
    }
}

static void f_007232(ZTCpu *c) {
    goto L_007232;
L_007232: /* moveal %sp@(4),%a3 */
    { STEP(c,0x7232U,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(4)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 007236: jsr %a3@ */
    { STEP(c,0x7236U,16);
    {uint32_t tgt=c->a[3]; PUSH32(c,0x7238U); module_dispatch(c,tgt); if(c->fault) return; }
    }
    /* 007238: moveb %a1@(3),%a0@ */
    { STEP(c,0x7238U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(3)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00723C: addqw #4,%a0 */
    { STEP(c,0x723CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00723E: moveb %a1@(9),%a0@ */
    { STEP(c,0x723EU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(9)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007242: addqw #4,%a0 */
    { STEP(c,0x7242U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007244: moveb %a1@(16),%a0@ */
    { STEP(c,0x7244U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(16)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007248: addqw #4,%a0 */
    { STEP(c,0x7248U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00724A: moveb %a1@(22),%a0@ */
    { STEP(c,0x724AU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(22)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00724E: addqw #4,%a0 */
    { STEP(c,0x724EU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007250: moveb %a1@(28),%a0@ */
    { STEP(c,0x7250U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(28)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007254: addqw #4,%a0 */
    { STEP(c,0x7254U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007256: moveb %a2@(3),%a0@ */
    { STEP(c,0x7256U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(3)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00725A: addqw #4,%a0 */
    { STEP(c,0x725AU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00725C: moveb %a2@(9),%a0@ */
    { STEP(c,0x725CU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(9)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007260: addqw #4,%a0 */
    { STEP(c,0x7260U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007262: moveb %a2@(16),%a0@ */
    { STEP(c,0x7262U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(16)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007266: addqw #4,%a0 */
    { STEP(c,0x7266U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007268: moveb %a2@(22),%a0@ */
    { STEP(c,0x7268U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(22)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00726C: addqw #4,%a0 */
    { STEP(c,0x726CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00726E: moveb %a2@(28),%a0@ */
    { STEP(c,0x726EU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(28)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007272: addqw #4,%a0 */
    { STEP(c,0x7272U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007274: lea %a5@(10),%a5 */
    { STEP(c,0x7274U,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(10)));
    }
    /* 007278: moveal %sp@(8),%a3 */
    { STEP(c,0x7278U,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(8)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 00727C: jmp %a3@ */
    { STEP(c,0x727CU,8);
    {uint32_t tgt=c->a[3]; module_dispatch(c,tgt); return;}
    }
}

static void f_00727E(ZTCpu *c) {
    goto L_00727E;
L_00727E: /* moveal %sp@(4),%a3 */
    { STEP(c,0x727EU,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(4)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 007282: jsr %a3@ */
    { STEP(c,0x7282U,16);
    {uint32_t tgt=c->a[3]; PUSH32(c,0x7284U); module_dispatch(c,tgt); if(c->fault) return; }
    }
    /* 007284: moveb %a1@(2),%a0@ */
    { STEP(c,0x7284U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(2)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007288: addqw #4,%a0 */
    { STEP(c,0x7288U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00728A: moveb %a1@(8),%a0@ */
    { STEP(c,0x728AU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(8)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00728E: addqw #4,%a0 */
    { STEP(c,0x728EU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007290: moveb %a1@(13),%a0@ */
    { STEP(c,0x7290U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(13)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007294: addqw #4,%a0 */
    { STEP(c,0x7294U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007296: moveb %a1@(18),%a0@ */
    { STEP(c,0x7296U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(18)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00729A: addqw #4,%a0 */
    { STEP(c,0x729AU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00729C: moveb %a1@(24),%a0@ */
    { STEP(c,0x729CU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(24)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072A0: addqw #4,%a0 */
    { STEP(c,0x72A0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072A2: moveb %a1@(29),%a0@ */
    { STEP(c,0x72A2U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(29)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072A6: addqw #4,%a0 */
    { STEP(c,0x72A6U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072A8: moveb %a2@(2),%a0@ */
    { STEP(c,0x72A8U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(2)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072AC: addqw #4,%a0 */
    { STEP(c,0x72ACU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072AE: moveb %a2@(8),%a0@ */
    { STEP(c,0x72AEU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(8)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072B2: addqw #4,%a0 */
    { STEP(c,0x72B2U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072B4: moveb %a2@(13),%a0@ */
    { STEP(c,0x72B4U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(13)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072B8: addqw #4,%a0 */
    { STEP(c,0x72B8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072BA: moveb %a2@(18),%a0@ */
    { STEP(c,0x72BAU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(18)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072BE: addqw #4,%a0 */
    { STEP(c,0x72BEU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072C0: moveb %a2@(24),%a0@ */
    { STEP(c,0x72C0U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(24)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072C4: addqw #4,%a0 */
    { STEP(c,0x72C4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072C6: moveb %a2@(29),%a0@ */
    { STEP(c,0x72C6U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(29)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072CA: addqw #4,%a0 */
    { STEP(c,0x72CAU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072CC: lea %a5@(12),%a5 */
    { STEP(c,0x72CCU,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(12)));
    }
    /* 0072D0: moveal %sp@(8),%a3 */
    { STEP(c,0x72D0U,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(8)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 0072D4: jmp %a3@ */
    { STEP(c,0x72D4U,8);
    {uint32_t tgt=c->a[3]; module_dispatch(c,tgt); return;}
    }
}

static void f_0072D6(ZTCpu *c) {
    goto L_0072D6;
L_0072D6: /* moveal %sp@(4),%a3 */
    { STEP(c,0x72D6U,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(4)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 0072DA: jsr %a3@ */
    { STEP(c,0x72DAU,16);
    {uint32_t tgt=c->a[3]; PUSH32(c,0x72DCU); module_dispatch(c,tgt); if(c->fault) return; }
    }
    /* 0072DC: moveb %a1@(2),%a0@ */
    { STEP(c,0x72DCU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(2)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072E0: addqw #4,%a0 */
    { STEP(c,0x72E0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072E2: moveb %a1@(6),%a0@ */
    { STEP(c,0x72E2U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(6)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072E6: addqw #4,%a0 */
    { STEP(c,0x72E6U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072E8: moveb %a1@(11),%a0@ */
    { STEP(c,0x72E8U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(11)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072EC: addqw #4,%a0 */
    { STEP(c,0x72ECU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072EE: moveb %a1@(16),%a0@ */
    { STEP(c,0x72EEU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(16)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072F2: addqw #4,%a0 */
    { STEP(c,0x72F2U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072F4: moveb %a1@(20),%a0@ */
    { STEP(c,0x72F4U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(20)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072F8: addqw #4,%a0 */
    { STEP(c,0x72F8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0072FA: moveb %a1@(25),%a0@ */
    { STEP(c,0x72FAU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(25)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0072FE: addqw #4,%a0 */
    { STEP(c,0x72FEU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007300: moveb %a1@(29),%a0@ */
    { STEP(c,0x7300U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(29)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007304: addqw #4,%a0 */
    { STEP(c,0x7304U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007306: moveb %a2@(2),%a0@ */
    { STEP(c,0x7306U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(2)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00730A: addqw #4,%a0 */
    { STEP(c,0x730AU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00730C: moveb %a2@(6),%a0@ */
    { STEP(c,0x730CU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(6)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007310: addqw #4,%a0 */
    { STEP(c,0x7310U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007312: moveb %a2@(11),%a0@ */
    { STEP(c,0x7312U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(11)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007316: addqw #4,%a0 */
    { STEP(c,0x7316U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007318: moveb %a2@(16),%a0@ */
    { STEP(c,0x7318U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(16)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00731C: addqw #4,%a0 */
    { STEP(c,0x731CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00731E: moveb %a2@(20),%a0@ */
    { STEP(c,0x731EU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(20)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007322: addqw #4,%a0 */
    { STEP(c,0x7322U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007324: moveb %a2@(25),%a0@ */
    { STEP(c,0x7324U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(25)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007328: addqw #4,%a0 */
    { STEP(c,0x7328U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00732A: moveb %a2@(29),%a0@ */
    { STEP(c,0x732AU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(29)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00732E: addqw #4,%a0 */
    { STEP(c,0x732EU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007330: lea %a5@(14),%a5 */
    { STEP(c,0x7330U,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(14)));
    }
    /* 007334: moveal %sp@(8),%a3 */
    { STEP(c,0x7334U,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(8)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 007338: jmp %a3@ */
    { STEP(c,0x7338U,8);
    {uint32_t tgt=c->a[3]; module_dispatch(c,tgt); return;}
    }
}

static void f_00733A(ZTCpu *c) {
    goto L_00733A;
L_00733A: /* moveal %sp@(4),%a3 */
    { STEP(c,0x733AU,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(4)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 00733E: jsr %a3@ */
    { STEP(c,0x733EU,16);
    {uint32_t tgt=c->a[3]; PUSH32(c,0x7340U); module_dispatch(c,tgt); if(c->fault) return; }
    }
    /* 007340: moveb %a1@(2),%a0@ */
    { STEP(c,0x7340U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(2)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007344: addqw #4,%a0 */
    { STEP(c,0x7344U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007346: moveb %a1@(6),%a0@ */
    { STEP(c,0x7346U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(6)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00734A: addqw #4,%a0 */
    { STEP(c,0x734AU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00734C: moveb %a1@(10),%a0@ */
    { STEP(c,0x734CU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(10)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007350: addqw #4,%a0 */
    { STEP(c,0x7350U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007352: moveb %a1@(14),%a0@ */
    { STEP(c,0x7352U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(14)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007356: addqw #4,%a0 */
    { STEP(c,0x7356U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007358: moveb %a1@(18),%a0@ */
    { STEP(c,0x7358U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(18)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00735C: addqw #4,%a0 */
    { STEP(c,0x735CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00735E: moveb %a1@(22),%a0@ */
    { STEP(c,0x735EU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(22)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007362: addqw #4,%a0 */
    { STEP(c,0x7362U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007364: moveb %a1@(26),%a0@ */
    { STEP(c,0x7364U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(26)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007368: addqw #4,%a0 */
    { STEP(c,0x7368U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00736A: moveb %a1@(30),%a0@ */
    { STEP(c,0x736AU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(30)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00736E: addqw #4,%a0 */
    { STEP(c,0x736EU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007370: moveb %a2@(2),%a0@ */
    { STEP(c,0x7370U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(2)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007374: addqw #4,%a0 */
    { STEP(c,0x7374U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007376: moveb %a2@(6),%a0@ */
    { STEP(c,0x7376U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(6)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00737A: addqw #4,%a0 */
    { STEP(c,0x737AU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00737C: moveb %a2@(10),%a0@ */
    { STEP(c,0x737CU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(10)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007380: addqw #4,%a0 */
    { STEP(c,0x7380U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007382: moveb %a2@(14),%a0@ */
    { STEP(c,0x7382U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(14)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007386: addqw #4,%a0 */
    { STEP(c,0x7386U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007388: moveb %a2@(18),%a0@ */
    { STEP(c,0x7388U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(18)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00738C: addqw #4,%a0 */
    { STEP(c,0x738CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00738E: moveb %a2@(22),%a0@ */
    { STEP(c,0x738EU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(22)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007392: addqw #4,%a0 */
    { STEP(c,0x7392U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007394: moveb %a2@(26),%a0@ */
    { STEP(c,0x7394U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(26)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007398: addqw #4,%a0 */
    { STEP(c,0x7398U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00739A: moveb %a2@(30),%a0@ */
    { STEP(c,0x739AU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(30)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00739E: addqw #4,%a0 */
    { STEP(c,0x739EU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073A0: lea %a5@(16),%a5 */
    { STEP(c,0x73A0U,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(16)));
    }
    /* 0073A4: moveal %sp@(8),%a3 */
    { STEP(c,0x73A4U,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(8)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 0073A8: jmp %a3@ */
    { STEP(c,0x73A8U,8);
    {uint32_t tgt=c->a[3]; module_dispatch(c,tgt); return;}
    }
}

static void f_0073AA(ZTCpu *c) {
    goto L_0073AA;
L_0073AA: /* moveal %sp@(4),%a3 */
    { STEP(c,0x73AAU,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(4)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 0073AE: jsr %a3@ */
    { STEP(c,0x73AEU,16);
    {uint32_t tgt=c->a[3]; PUSH32(c,0x73B0U); module_dispatch(c,tgt); if(c->fault) return; }
    }
    /* 0073B0: moveb %a1@(1),%a0@ */
    { STEP(c,0x73B0U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(1)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073B4: addqw #4,%a0 */
    { STEP(c,0x73B4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073B6: moveb %a1@(5),%a0@ */
    { STEP(c,0x73B6U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(5)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073BA: addqw #4,%a0 */
    { STEP(c,0x73BAU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073BC: moveb %a1@(8),%a0@ */
    { STEP(c,0x73BCU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(8)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073C0: addqw #4,%a0 */
    { STEP(c,0x73C0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073C2: moveb %a1@(12),%a0@ */
    { STEP(c,0x73C2U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(12)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073C6: addqw #4,%a0 */
    { STEP(c,0x73C6U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073C8: moveb %a1@(16),%a0@ */
    { STEP(c,0x73C8U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(16)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073CC: addqw #4,%a0 */
    { STEP(c,0x73CCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073CE: moveb %a1@(19),%a0@ */
    { STEP(c,0x73CEU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(19)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073D2: addqw #4,%a0 */
    { STEP(c,0x73D2U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073D4: moveb %a1@(23),%a0@ */
    { STEP(c,0x73D4U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(23)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073D8: addqw #4,%a0 */
    { STEP(c,0x73D8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073DA: moveb %a1@(26),%a0@ */
    { STEP(c,0x73DAU,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(26)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073DE: addqw #4,%a0 */
    { STEP(c,0x73DEU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073E0: moveb %a1@(30),%a0@ */
    { STEP(c,0x73E0U,16);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(30)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073E4: addqw #4,%a0 */
    { STEP(c,0x73E4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073E6: moveb %a2@(1),%a0@ */
    { STEP(c,0x73E6U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(1)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073EA: addqw #4,%a0 */
    { STEP(c,0x73EAU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073EC: moveb %a2@(5),%a0@ */
    { STEP(c,0x73ECU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(5)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073F0: addqw #4,%a0 */
    { STEP(c,0x73F0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073F2: moveb %a2@(8),%a0@ */
    { STEP(c,0x73F2U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(8)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073F6: addqw #4,%a0 */
    { STEP(c,0x73F6U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073F8: moveb %a2@(12),%a0@ */
    { STEP(c,0x73F8U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(12)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0073FC: addqw #4,%a0 */
    { STEP(c,0x73FCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0073FE: moveb %a2@(16),%a0@ */
    { STEP(c,0x73FEU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(16)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007402: addqw #4,%a0 */
    { STEP(c,0x7402U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007404: moveb %a2@(19),%a0@ */
    { STEP(c,0x7404U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(19)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007408: addqw #4,%a0 */
    { STEP(c,0x7408U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00740A: moveb %a2@(23),%a0@ */
    { STEP(c,0x740AU,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(23)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00740E: addqw #4,%a0 */
    { STEP(c,0x740EU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007410: moveb %a2@(26),%a0@ */
    { STEP(c,0x7410U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(26)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 007414: addqw #4,%a0 */
    { STEP(c,0x7414U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007416: moveb %a2@(30),%a0@ */
    { STEP(c,0x7416U,16);
    uint32_t t1=RD8(c,(c->a[2]+(uint32_t)(30)));
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00741A: addqw #4,%a0 */
    { STEP(c,0x741AU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00741C: lea %a5@(18),%a5 */
    { STEP(c,0x741CU,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(18)));
    }
    /* 007420: moveal %sp@(8),%a3 */
    { STEP(c,0x7420U,16);
    uint32_t t1=RD32(c,(c->a[7]+(uint32_t)(8)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 007424: jmp %a3@ */
    { STEP(c,0x7424U,8);
    {uint32_t tgt=c->a[3]; module_dispatch(c,tgt); return;}
    }
}

