static void ref_local(ZTCpu*c) {
    /* 00E874: movew %fp@(-29204),%d0 */
    { STEP(c,0xE874U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29204)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E878: lsrw #8,%d0 */
    { STEP(c,0xE878U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[0]&0xFFFFU),8U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E87A: addaw %d0,%a0 */
    { STEP(c,0xE87AU,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00E87C: movew %fp@(-29202),%d0 */
    { STEP(c,0xE87CU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29202)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E880: lsrw #8,%d0 */
    { STEP(c,0xE880U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[0]&0xFFFFU),8U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E882: lslw #5,%d0 */
    { STEP(c,0xE882U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[0]&0xFFFFU),5U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E884: addaw %d0,%a0 */
    { STEP(c,0xE884U,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }

}
static void ref_heading(ZTCpu*c) {
    /* 00E930: moveal %fp@(-32706),%a2 */
    { STEP(c,0xE930U,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-32706)));
    c->a[2]=(uint32_t)(t1);
    }
    /* 00E934: lea %pc@(0xe956),%a0 */
    { STEP(c,0xE934U,8);
    c->a[0]=(uint32_t)(0xE956U);
    }
    /* 00E938: movew %fp@(-29002),%d0 */
    { STEP(c,0xE938U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29002)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E93C: andiw #7,%d0 */
    { STEP(c,0xE93CU,8);
    uint32_t t1=0x7U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00E940: aslw #1,%d0 */
    { STEP(c,0xE940U,6);
    uint32_t t1=SHIFT_ASL(c,(c->d[0]&0xFFFFU),1U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E942: movew %a0@(0,%d0:w),%d5 */
    { STEP(c,0xE942U,14);
    uint32_t t1=RD16(c,(c->a[0]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[0]));
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }

}
static void ref_property(ZTCpu*c) {
    /* 00E3C8: lea %fp@(-1082),%a5 */
    { STEP(c,0xE3C8U,8);
    c->a[5]=(uint32_t)((c->a[6]+(uint32_t)(-1082)));
    }
    /* 00E3CC: clrw %d3 */
    { STEP(c,0xE3CCU,4);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00E3CE: moveb %a0@,%d3 */
    { STEP(c,0xE3CEU,8);
    uint32_t t1=RD8(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00E3D0: moveb %a5@(0,%d3:w),%d3 */
    { STEP(c,0xE3D0U,14);
    uint32_t t1=RD8(c,(c->a[5]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[3]));
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }

}
