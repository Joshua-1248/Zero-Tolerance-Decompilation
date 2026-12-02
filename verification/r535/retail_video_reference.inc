static void ref_clear(ZTCpu*c){
    /* 001402: movel #-1073741824,0xc00004 */
    { STEP(c,0x1402U,28);
    uint32_t t1=0xC0000000U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 00140C: moveq #31,%d0 */
    { STEP(c,0x140CU,4);
    c->d[0]=(uint32_t)(int32_t)(int8_t)0x1FU; FLAGS_NZ(c,c->d[0],4); c->v=0; c->cf=0;
    }
L_00140E: /* movel #0,0xc00000 */
    { STEP(c,0x140EU,28);
    uint32_t t1=0x0U;
    WR32(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 001418: dbf %d0,0x140e */
    { STEP(c,0x1418U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[0]-1); c->d[0]=(c->d[0]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_00140E; c->cycles+=4; } else c->cycles+=2;
    }
    /* 00141C: movew #2,%fp@(-32766) */
    { STEP(c,0x141CU,16);
    uint32_t t1=0x2U;
    WR16(c,(c->a[6]+(uint32_t)(-32766)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
}
static void ref_scroll(ZTCpu*c,uint32_t entry){
    /* 001A12: movel #2013265922,0xc00004 */
    { STEP(c,entry+0x6U,28);
    uint32_t t1=0x78000002U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 001A1C: movel #0,0xc00000 */
    { STEP(c,entry+0x10U,28);
    uint32_t t1=0x0U;
    WR32(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 001A26: movel #0,0xc00000 */
    { STEP(c,entry+0x1AU,28);
    uint32_t t1=0x0U;
    WR32(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
}
static void ref_upload(ZTCpu*c){
    /* 001C82: movel #-1073741824,0xc00004 */
    { STEP(c,0x1C82U,28);
    uint32_t t1=0xC0000000U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 001C8C: lea %fp@(-30986),%a0 */
    { STEP(c,0x1C8CU,8);
    c->a[0]=(uint32_t)((c->a[6]+(uint32_t)(-30986)));
    }
    /* 001C90: movew #3,%d7 */
    { STEP(c,0x1C90U,8);
    uint32_t t1=0x3U;
    c->d[7]=(c->d[7]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_001C94: /* movel %a0@+,%a4@ */
    { STEP(c,0x1C94U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001C96: movel %a0@+,%a4@ */
    { STEP(c,0x1C96U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001C98: movel %a0@+,%a4@ */
    { STEP(c,0x1C98U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001C9A: movel %a0@+,%a4@ */
    { STEP(c,0x1C9AU,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001C9C: movel %a0@+,%a4@ */
    { STEP(c,0x1C9CU,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001C9E: movel %a0@+,%a4@ */
    { STEP(c,0x1C9EU,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001CA0: movel %a0@+,%a4@ */
    { STEP(c,0x1CA0U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001CA2: movel %a0@+,%a4@ */
    { STEP(c,0x1CA2U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001CA4: dbf %d7,0x1c94 */
    { STEP(c,0x1CA4U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[7]-1); c->d[7]=(c->d[7]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_001C94; c->cycles+=4; } else c->cycles+=2;
    }
}
