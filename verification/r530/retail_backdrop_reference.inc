static void ref_column(ZTCpu *c) {
    goto L_007FDA;
L_007FDA: /* moveb %a5@+,%a0@ */
    { STEP(c,0x7FDAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 007FDC: addqw #4,%a0 */
    { STEP(c,0x7FDCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FDE: moveb %a5@+,%a0@ */
    { STEP(c,0x7FDEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 007FE0: addqw #4,%a0 */
    { STEP(c,0x7FE0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FE2: moveb %a5@+,%a0@ */
    { STEP(c,0x7FE2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 007FE4: addqw #4,%a0 */
    { STEP(c,0x7FE4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FE6: moveb %a5@+,%a0@ */
    { STEP(c,0x7FE6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 007FE8: addqw #4,%a0 */
    { STEP(c,0x7FE8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FEA: moveb %a5@+,%a0@ */
    { STEP(c,0x7FEAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 007FEC: addqw #4,%a0 */
    { STEP(c,0x7FECU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FEE: moveb %a5@+,%a0@ */
    { STEP(c,0x7FEEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 007FF0: addqw #4,%a0 */
    { STEP(c,0x7FF0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FF2: moveb %a5@+,%a0@ */
    { STEP(c,0x7FF2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 007FF4: addqw #4,%a0 */
    { STEP(c,0x7FF4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FF6: moveb %a5@+,%a0@ */
    { STEP(c,0x7FF6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 007FF8: addqw #4,%a0 */
    { STEP(c,0x7FF8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FFA: moveb %a5@+,%a0@ */
    { STEP(c,0x7FFAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 007FFC: addqw #4,%a0 */
    { STEP(c,0x7FFCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FFE: moveb %a5@+,%a0@ */
    { STEP(c,0x7FFEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008000: addqw #4,%a0 */
    { STEP(c,0x8000U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008002: moveb %a5@+,%a0@ */
    { STEP(c,0x8002U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008004: addqw #4,%a0 */
    { STEP(c,0x8004U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008006: moveb %a5@+,%a0@ */
    { STEP(c,0x8006U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008008: addqw #4,%a0 */
    { STEP(c,0x8008U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00800A: moveb %a5@+,%a0@ */
    { STEP(c,0x800AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00800C: addqw #4,%a0 */
    { STEP(c,0x800CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00800E: moveb %a5@+,%a0@ */
    { STEP(c,0x800EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008010: addqw #4,%a0 */
    { STEP(c,0x8010U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008012: moveb %a5@+,%a0@ */
    { STEP(c,0x8012U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008014: addqw #4,%a0 */
    { STEP(c,0x8014U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008016: moveb %a5@+,%a0@ */
    { STEP(c,0x8016U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008018: addqw #4,%a0 */
    { STEP(c,0x8018U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00801A: moveb %a5@+,%a0@ */
    { STEP(c,0x801AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00801C: addqw #4,%a0 */
    { STEP(c,0x801CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00801E: moveb %a5@+,%a0@ */
    { STEP(c,0x801EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008020: addqw #4,%a0 */
    { STEP(c,0x8020U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008022: moveb %a5@+,%a0@ */
    { STEP(c,0x8022U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008024: addqw #4,%a0 */
    { STEP(c,0x8024U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008026: moveb %a5@+,%a0@ */
    { STEP(c,0x8026U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008028: addqw #4,%a0 */
    { STEP(c,0x8028U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00802A: moveb %a5@+,%a0@ */
    { STEP(c,0x802AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00802C: addqw #4,%a0 */
    { STEP(c,0x802CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00802E: moveb %a5@+,%a0@ */
    { STEP(c,0x802EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008030: addqw #4,%a0 */
    { STEP(c,0x8030U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008032: moveb %a5@+,%a0@ */
    { STEP(c,0x8032U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008034: addqw #4,%a0 */
    { STEP(c,0x8034U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008036: moveb %a5@+,%a0@ */
    { STEP(c,0x8036U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008038: addqw #4,%a0 */
    { STEP(c,0x8038U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00803A: moveb %a5@+,%a0@ */
    { STEP(c,0x803AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00803C: addqw #4,%a0 */
    { STEP(c,0x803CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00803E: moveb %a5@+,%a0@ */
    { STEP(c,0x803EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008040: addqw #4,%a0 */
    { STEP(c,0x8040U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008042: moveb %a5@+,%a0@ */
    { STEP(c,0x8042U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008044: addqw #4,%a0 */
    { STEP(c,0x8044U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008046: moveb %a5@+,%a0@ */
    { STEP(c,0x8046U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008048: addqw #4,%a0 */
    { STEP(c,0x8048U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00804A: moveb %a5@+,%a0@ */
    { STEP(c,0x804AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00804C: addqw #4,%a0 */
    { STEP(c,0x804CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00804E: moveb %a5@+,%a0@ */
    { STEP(c,0x804EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008050: addqw #4,%a0 */
    { STEP(c,0x8050U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008052: moveb %a5@+,%a0@ */
    { STEP(c,0x8052U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008054: addqw #4,%a0 */
    { STEP(c,0x8054U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008056: moveb %a5@+,%a0@ */
    { STEP(c,0x8056U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008058: addqw #4,%a0 */
    { STEP(c,0x8058U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00805A: moveb %a5@+,%a0@ */
    { STEP(c,0x805AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00805C: addqw #4,%a0 */
    { STEP(c,0x805CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00805E: moveb %a5@+,%a0@ */
    { STEP(c,0x805EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008060: addqw #4,%a0 */
    { STEP(c,0x8060U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008062: moveb %a5@+,%a0@ */
    { STEP(c,0x8062U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008064: addqw #4,%a0 */
    { STEP(c,0x8064U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008066: moveb %a5@+,%a0@ */
    { STEP(c,0x8066U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008068: addqw #4,%a0 */
    { STEP(c,0x8068U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00806A: moveb %a5@+,%a0@ */
    { STEP(c,0x806AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00806C: addqw #4,%a0 */
    { STEP(c,0x806CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00806E: moveb %a5@+,%a0@ */
    { STEP(c,0x806EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008070: addqw #4,%a0 */
    { STEP(c,0x8070U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008072: moveb %a5@+,%a0@ */
    { STEP(c,0x8072U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008074: addqw #4,%a0 */
    { STEP(c,0x8074U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008076: moveb %a5@+,%a0@ */
    { STEP(c,0x8076U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008078: addqw #4,%a0 */
    { STEP(c,0x8078U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00807A: moveb %a5@+,%a0@ */
    { STEP(c,0x807AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00807C: addqw #4,%a0 */
    { STEP(c,0x807CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00807E: moveb %a5@+,%a0@ */
    { STEP(c,0x807EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008080: addqw #4,%a0 */
    { STEP(c,0x8080U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008082: moveb %a5@+,%a0@ */
    { STEP(c,0x8082U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008084: addqw #4,%a0 */
    { STEP(c,0x8084U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008086: moveb %a5@+,%a0@ */
    { STEP(c,0x8086U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008088: addqw #4,%a0 */
    { STEP(c,0x8088U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00808A: moveb %a5@+,%a0@ */
    { STEP(c,0x808AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00808C: addqw #4,%a0 */
    { STEP(c,0x808CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00808E: moveb %a5@+,%a0@ */
    { STEP(c,0x808EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008090: addqw #4,%a0 */
    { STEP(c,0x8090U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008092: moveb %a5@+,%a0@ */
    { STEP(c,0x8092U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008094: addqw #4,%a0 */
    { STEP(c,0x8094U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008096: moveb %a5@+,%a0@ */
    { STEP(c,0x8096U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008098: addqw #4,%a0 */
    { STEP(c,0x8098U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00809A: moveb %a5@+,%a0@ */
    { STEP(c,0x809AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00809C: addqw #4,%a0 */
    { STEP(c,0x809CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00809E: moveb %a5@+,%a0@ */
    { STEP(c,0x809EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080A0: addqw #4,%a0 */
    { STEP(c,0x80A0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080A2: moveb %a5@+,%a0@ */
    { STEP(c,0x80A2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080A4: addqw #4,%a0 */
    { STEP(c,0x80A4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080A6: moveb %a5@+,%a0@ */
    { STEP(c,0x80A6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080A8: addqw #4,%a0 */
    { STEP(c,0x80A8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080AA: moveb %a5@+,%a0@ */
    { STEP(c,0x80AAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080AC: addqw #4,%a0 */
    { STEP(c,0x80ACU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080AE: moveb %a5@+,%a0@ */
    { STEP(c,0x80AEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080B0: addqw #4,%a0 */
    { STEP(c,0x80B0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080B2: moveb %a5@+,%a0@ */
    { STEP(c,0x80B2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080B4: addqw #4,%a0 */
    { STEP(c,0x80B4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080B6: moveb %a5@+,%a0@ */
    { STEP(c,0x80B6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080B8: addqw #4,%a0 */
    { STEP(c,0x80B8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080BA: moveb %a5@+,%a0@ */
    { STEP(c,0x80BAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080BC: addqw #4,%a0 */
    { STEP(c,0x80BCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080BE: moveb %a5@+,%a0@ */
    { STEP(c,0x80BEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080C0: addqw #4,%a0 */
    { STEP(c,0x80C0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080C2: moveb %a5@+,%a0@ */
    { STEP(c,0x80C2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080C4: addqw #4,%a0 */
    { STEP(c,0x80C4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080C6: moveb %a5@+,%a0@ */
    { STEP(c,0x80C6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080C8: addqw #4,%a0 */
    { STEP(c,0x80C8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080CA: moveb %a5@+,%a0@ */
    { STEP(c,0x80CAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080CC: addqw #4,%a0 */
    { STEP(c,0x80CCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080CE: moveb %a5@+,%a0@ */
    { STEP(c,0x80CEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080D0: addqw #4,%a0 */
    { STEP(c,0x80D0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080D2: moveb %a5@+,%a0@ */
    { STEP(c,0x80D2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080D4: addqw #4,%a0 */
    { STEP(c,0x80D4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080D6: moveb %a5@+,%a0@ */
    { STEP(c,0x80D6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080D8: addqw #4,%a0 */
    { STEP(c,0x80D8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080DA: moveb %a5@+,%a0@ */
    { STEP(c,0x80DAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080DC: addqw #4,%a0 */
    { STEP(c,0x80DCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080DE: moveb %a5@+,%a0@ */
    { STEP(c,0x80DEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080E0: addqw #4,%a0 */
    { STEP(c,0x80E0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080E2: moveb %a5@+,%a0@ */
    { STEP(c,0x80E2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080E4: addqw #4,%a0 */
    { STEP(c,0x80E4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080E6: moveb %a5@+,%a0@ */
    { STEP(c,0x80E6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080E8: addqw #4,%a0 */
    { STEP(c,0x80E8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080EA: moveb %a5@+,%a0@ */
    { STEP(c,0x80EAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080EC: addqw #4,%a0 */
    { STEP(c,0x80ECU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080EE: moveb %a5@+,%a0@ */
    { STEP(c,0x80EEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080F0: addqw #4,%a0 */
    { STEP(c,0x80F0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080F2: moveb %a5@+,%a0@ */
    { STEP(c,0x80F2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080F4: addqw #4,%a0 */
    { STEP(c,0x80F4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080F6: moveb %a5@+,%a0@ */
    { STEP(c,0x80F6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080F8: addqw #4,%a0 */
    { STEP(c,0x80F8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080FA: moveb %a5@+,%a0@ */
    { STEP(c,0x80FAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 0080FC: addqw #4,%a0 */
    { STEP(c,0x80FCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 0080FE: moveb %a5@+,%a0@ */
    { STEP(c,0x80FEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008100: addqw #4,%a0 */
    { STEP(c,0x8100U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008102: moveb %a5@+,%a0@ */
    { STEP(c,0x8102U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008104: addqw #4,%a0 */
    { STEP(c,0x8104U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008106: moveb %a5@+,%a0@ */
    { STEP(c,0x8106U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008108: addqw #4,%a0 */
    { STEP(c,0x8108U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00810A: moveb %a5@+,%a0@ */
    { STEP(c,0x810AU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00810C: addqw #4,%a0 */
    { STEP(c,0x810CU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00810E: moveb %a5@+,%a0@ */
    { STEP(c,0x810EU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008110: addqw #4,%a0 */
    { STEP(c,0x8110U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008112: moveb %a5@+,%a0@ */
    { STEP(c,0x8112U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008114: addqw #4,%a0 */
    { STEP(c,0x8114U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008116: moveb %a5@+,%a0@ */
    { STEP(c,0x8116U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008118: addqw #4,%a0 */
    { STEP(c,0x8118U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00811A: lea %a5@(-80),%a5 */
    { STEP(c,0x811AU,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(-80)));
    }
    /* 00811E: lea %a0@(-320),%a0 */
    { STEP(c,0x811EU,8);
    c->a[0]=(uint32_t)((c->a[0]+(uint32_t)(-320)));
    }
    /* 008122: rts  */
    { STEP(c,0x8122U,16);
    c->a[7]+=4; return;
    }
}
static void ref_fill(ZTCpu *c) {
    goto L_007F92;
L_007F92: /* lea %fp@(-18138),%a0 */
    { STEP(c,0x7F92U,8);
    c->a[0]=(uint32_t)((c->a[6]+(uint32_t)(-18138)));
    }
    /* 007F96: lea %fp@(-7898),%a4 */
    { STEP(c,0x7F96U,8);
    c->a[4]=(uint32_t)((c->a[6]+(uint32_t)(-7898)));
    }
    /* 007F9A: movew #31,%d1 */
    { STEP(c,0x7F9AU,8);
    uint32_t t1=0x1FU;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 007F9E: lea %fp@(-7642),%a5 */
    { STEP(c,0x7F9EU,8);
    c->a[5]=(uint32_t)((c->a[6]+(uint32_t)(-7642)));
    }
L_007FA2: /* lea %a5@(80),%a5 */
    { STEP(c,0x7FA2U,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(80)));
    }
    /* 007FA6: tstw %a4@+ */
    { STEP(c,0x7FA6U,8);
    uint32_t t1=c->a[4];
    FLAGS_NZ(c,RD16(c,t1),2); c->v=0; c->cf=0;
    c->a[4]+=2;
    }
    /* 007FA8: bnes 0x7fac */
    { STEP(c,0x7FA8U,10);
    if(CC_NE(c)) goto L_007FAC;
    c->cycles+=-2; /* branch not taken */
    }
    /* 007FAA: bsrs 0x7fda */
    { STEP(c,0x7FAAU,18);
    PUSH32(c,0x7FACU); ref_column(c); if(c->fault) return;
    }
L_007FAC: /* addqw #1,%a0 */
    { STEP(c,0x7FACU,8);
    uint32_t t1=0x1U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FAE: lea %a5@(-80),%a5 */
    { STEP(c,0x7FAEU,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(-80)));
    }
    /* 007FB2: tstw %a4@+ */
    { STEP(c,0x7FB2U,8);
    uint32_t t1=c->a[4];
    FLAGS_NZ(c,RD16(c,t1),2); c->v=0; c->cf=0;
    c->a[4]+=2;
    }
    /* 007FB4: bnes 0x7fb8 */
    { STEP(c,0x7FB4U,10);
    if(CC_NE(c)) goto L_007FB8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 007FB6: bsrs 0x7fda */
    { STEP(c,0x7FB6U,18);
    PUSH32(c,0x7FB8U); ref_column(c); if(c->fault) return;
    }
L_007FB8: /* addqw #1,%a0 */
    { STEP(c,0x7FB8U,8);
    uint32_t t1=0x1U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FBA: lea %a5@(80),%a5 */
    { STEP(c,0x7FBAU,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(80)));
    }
    /* 007FBE: tstw %a4@+ */
    { STEP(c,0x7FBEU,8);
    uint32_t t1=c->a[4];
    FLAGS_NZ(c,RD16(c,t1),2); c->v=0; c->cf=0;
    c->a[4]+=2;
    }
    /* 007FC0: bnes 0x7fc4 */
    { STEP(c,0x7FC0U,10);
    if(CC_NE(c)) goto L_007FC4;
    c->cycles+=-2; /* branch not taken */
    }
    /* 007FC2: bsrs 0x7fda */
    { STEP(c,0x7FC2U,18);
    PUSH32(c,0x7FC4U); ref_column(c); if(c->fault) return;
    }
L_007FC4: /* addqw #1,%a0 */
    { STEP(c,0x7FC4U,8);
    uint32_t t1=0x1U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FC6: lea %a5@(-80),%a5 */
    { STEP(c,0x7FC6U,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(-80)));
    }
    /* 007FCA: tstw %a4@+ */
    { STEP(c,0x7FCAU,8);
    uint32_t t1=c->a[4];
    FLAGS_NZ(c,RD16(c,t1),2); c->v=0; c->cf=0;
    c->a[4]+=2;
    }
    /* 007FCC: bnes 0x7fd0 */
    { STEP(c,0x7FCCU,10);
    if(CC_NE(c)) goto L_007FD0;
    c->cycles+=-2; /* branch not taken */
    }
    /* 007FCE: bsrs 0x7fda */
    { STEP(c,0x7FCEU,18);
    PUSH32(c,0x7FD0U); ref_column(c); if(c->fault) return;
    }
L_007FD0: /* addaw #317,%a0 */
    { STEP(c,0x7FD0U,12);
    uint32_t t1=0x13DU;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FD4: dbf %d1,0x7fa2 */
    { STEP(c,0x7FD4U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[1]-1); c->d[1]=(c->d[1]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_007FA2; c->cycles+=4; } else c->cycles+=2;
    }
    /* 007FD8: rts  */
    { STEP(c,0x7FD8U,16);
    c->a[7]+=4; return;
    }
}

static void ref_split(ZTCpu *c) {
    goto L_007FB4;
L_007FA2: /* lea %a5@(80),%a5 */
    { STEP(c,0x7FA2U,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(80)));
    }
    /* 007FA6: tstw %a4@+ */
    { STEP(c,0x7FA6U,8);
    uint32_t t1=c->a[4];
    FLAGS_NZ(c,RD16(c,t1),2); c->v=0; c->cf=0;
    c->a[4]+=2;
    }
    /* 007FA8: bnes 0x7fac */
    { STEP(c,0x7FA8U,10);
    if(CC_NE(c)) goto L_007FAC;
    c->cycles+=-2; /* branch not taken */
    }
    /* 007FAA: bsrs 0x7fda */
    { STEP(c,0x7FAAU,18);
    PUSH32(c,0x7FACU); ref_column(c); if(c->fault) return;
    }
L_007FAC: /* addqw #1,%a0 */
    { STEP(c,0x7FACU,8);
    uint32_t t1=0x1U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FAE: lea %a5@(-80),%a5 */
    { STEP(c,0x7FAEU,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(-80)));
    }
    /* 007FB2: tstw %a4@+ */
    { STEP(c,0x7FB2U,8);
    uint32_t t1=c->a[4];
    FLAGS_NZ(c,RD16(c,t1),2); c->v=0; c->cf=0;
    c->a[4]+=2;
    }
L_007FB4: /* bnes 0x7fb8 */
    { STEP(c,0x7FB4U,10);
    if(CC_NE(c)) goto L_007FB8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 007FB6: bsrs 0x7fda */
    { STEP(c,0x7FB6U,18);
    PUSH32(c,0x7FB8U); ref_column(c); if(c->fault) return;
    }
L_007FB8: /* addqw #1,%a0 */
    { STEP(c,0x7FB8U,8);
    uint32_t t1=0x1U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FBA: lea %a5@(80),%a5 */
    { STEP(c,0x7FBAU,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(80)));
    }
    /* 007FBE: tstw %a4@+ */
    { STEP(c,0x7FBEU,8);
    uint32_t t1=c->a[4];
    FLAGS_NZ(c,RD16(c,t1),2); c->v=0; c->cf=0;
    c->a[4]+=2;
    }
    /* 007FC0: bnes 0x7fc4 */
    { STEP(c,0x7FC0U,10);
    if(CC_NE(c)) goto L_007FC4;
    c->cycles+=-2; /* branch not taken */
    }
    /* 007FC2: bsrs 0x7fda */
    { STEP(c,0x7FC2U,18);
    PUSH32(c,0x7FC4U); ref_column(c); if(c->fault) return;
    }
L_007FC4: /* addqw #1,%a0 */
    { STEP(c,0x7FC4U,8);
    uint32_t t1=0x1U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FC6: lea %a5@(-80),%a5 */
    { STEP(c,0x7FC6U,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(-80)));
    }
    /* 007FCA: tstw %a4@+ */
    { STEP(c,0x7FCAU,8);
    uint32_t t1=c->a[4];
    FLAGS_NZ(c,RD16(c,t1),2); c->v=0; c->cf=0;
    c->a[4]+=2;
    }
    /* 007FCC: bnes 0x7fd0 */
    { STEP(c,0x7FCCU,10);
    if(CC_NE(c)) goto L_007FD0;
    c->cycles+=-2; /* branch not taken */
    }
    /* 007FCE: bsrs 0x7fda */
    { STEP(c,0x7FCEU,18);
    PUSH32(c,0x7FD0U); ref_column(c); if(c->fault) return;
    }
L_007FD0: /* addaw #317,%a0 */
    { STEP(c,0x7FD0U,12);
    uint32_t t1=0x13DU;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 007FD4: dbf %d1,0x7fa2 */
    { STEP(c,0x7FD4U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[1]-1); c->d[1]=(c->d[1]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_007FA2; c->cycles+=4; } else c->cycles+=2;
    }
    /* 007FD8: rts  */
    { STEP(c,0x7FD8U,16);
    c->a[7]+=4; return;
    }
}

static void ref_camera_in(ZTCpu*c){
    { STEP(c,0xB9A6U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29184)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00B9AA: asrw #3,%d0 */
    { STEP(c,0xB9AAU,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),3U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00B9AC: subw %d0,%fp@(-29204) */
    { STEP(c,0xB9ACU,16);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29204)));
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    WR16(c,(c->a[6]+(uint32_t)(-29204)),t3);
    }
    /* 00B9B0: movew %fp@(-29182),%d0 */
    { STEP(c,0xB9B0U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29182)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00B9B4: asrw #3,%d0 */
    { STEP(c,0xB9B4U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),3U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00B9B6: subw %d0,%fp@(-29202) */
    { STEP(c,0xB9B6U,16);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29202)));
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    WR16(c,(c->a[6]+(uint32_t)(-29202)),t3);
    }
}
static void ref_camera_out(ZTCpu*c){
    /* 00B9BC: movew %fp@(-29184),%d0 */
    { STEP(c,0xB9BCU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29184)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00B9C0: asrw #3,%d0 */
    { STEP(c,0xB9C0U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),3U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00B9C2: addw %d0,%fp@(-29204) */
    { STEP(c,0xB9C2U,16);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29204)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-29204)),t3);
    }
    /* 00B9C6: movew %fp@(-29182),%d0 */
    { STEP(c,0xB9C6U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29182)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00B9CA: asrw #3,%d0 */
    { STEP(c,0xB9CAU,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),3U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00B9CC: addw %d0,%fp@(-29202) */
    { STEP(c,0xB9CCU,16);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29202)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-29202)),t3);
    }
}
