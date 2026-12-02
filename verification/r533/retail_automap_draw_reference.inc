/* Original R532 retail C blocks, retained only for differential tests. */
static void ref_row(ZTCpu*c){
    /* 00E8EE: addiw #128,%d2 */
    { STEP(c,0xE8EEU,8);
    uint32_t t1=0x80U;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00E8F2: movew %d2,%d0 */
    { STEP(c,0xE8F2U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E8F4: movew %d0,%d1 */
    { STEP(c,0xE8F4U,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E8F6: andiw #16383,%d1 */
    { STEP(c,0xE8F6U,8);
    uint32_t t1=0x3FFFU;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00E8FA: oriw #16384,%d1 */
    { STEP(c,0xE8FAU,8);
    uint32_t t1=0x4000U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00E8FE: swap %d1 */
    { STEP(c,0xE8FEU,4);
    c->d[1]=(c->d[1]>>16)|(c->d[1]<<16); FLAGS_NZ(c,c->d[1],4); c->v=0; c->cf=0;
    }
    /* 00E900: lsrw #8,%d0 */
    { STEP(c,0xE900U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[0]&0xFFFFU),8U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E902: lsrw #6,%d0 */
    { STEP(c,0xE902U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[0]&0xFFFFU),6U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E904: movew %d0,%d1 */
    { STEP(c,0xE904U,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E906: movel %d1,0xc00004 */
    { STEP(c,0xE906U,20);
    uint32_t t1=c->d[1];
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
}
static void ref_lookup(ZTCpu*c){
    { STEP(c,0xE238U,14);
    uint32_t t1=RD8(c,(0xE23EU+(uint32_t)(int32_t)(int16_t)c->d[3]));
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
}
static void ref_write(ZTCpu*c){
    /* 00E91E: addiw #-7353,%d3 */
    { STEP(c,0xE91EU,8);
    uint32_t t1=0xE347U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00E922: movew %d3,0xc00000 */
    { STEP(c,0xE922U,16);
    uint32_t t1=(c->d[3]&0xFFFFU);
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
}
