/* CD06 entry */ /* moveal %fp@(-29072),%a3 */
    { STEP(c,0xCD06U,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29072)));
    c->a[3]=(uint32_t)(t1);
    }
    /* 00CD0A: movew %a3@+,%d4 */
    { STEP(c,0xCD0AU,8);
    uint32_t t1=c->a[3];
    uint32_t t2=RD16(c,t1);
    c->a[3]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 00CD0C: extl %d4 */
    { STEP(c,0xCD0CU,4);
    c->d[4]=(uint32_t)(int32_t)(int16_t)(c->d[4]&0xFFFFU); FLAGS_NZ(c,c->d[4],4);
    c->v=0;c->cf=0;
    }
    /* 00CD0E: lsll #8,%d4 */
    { STEP(c,0xCD0EU,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],8U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CD10: lsll #1,%d4 */
    { STEP(c,0xCD10U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],1U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CD12: moveal #1240870,%a1 */
    { STEP(c,0xCD12U,12);
    uint32_t t1=0x12EF26U;
    c->a[1]=(uint32_t)(t1);
    }
    /* 00CD18: moveal %a1,%a2 */
    { STEP(c,0xCD18U,4);
    uint32_t t1=c->a[1];
    c->a[2]=(uint32_t)(t1);
    }
    /* 00CD1A: addal %d4,%a1 */
    { STEP(c,0xCD1AU,8);
    uint32_t t1=c->d[4];
    c->a[1]+=t1;
    }
    /* 00CD1C: movew %a3@+,%d4 */
    { STEP(c,0xCD1CU,8);
    uint32_t t1=c->a[3];
    uint32_t t2=RD16(c,t1);
    c->a[3]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 00CD1E: extl %d4 */
    { STEP(c,0xCD1EU,4);
    c->d[4]=(uint32_t)(int32_t)(int16_t)(c->d[4]&0xFFFFU); FLAGS_NZ(c,c->d[4],4);
    c->v=0;c->cf=0;
    }
    /* 00CD20: lsll #8,%d4 */
    { STEP(c,0xCD20U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],8U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CD22: lsll #1,%d4 */
    { STEP(c,0xCD22U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],1U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CD24: addal %d4,%a2 */
    { STEP(c,0xCD24U,8);
    uint32_t t1=c->d[4];
    c->a[2]+=t1;
    }
    /* 00CD26: lea %fp@(-18138),%a0 */
    { STEP(c,0xCD26U,8);
    c->a[0]=(uint32_t)((c->a[6]+(uint32_t)(-18138)));
    }
    /* 00CD2A: movew %fp@(-29084),%d0 */
    { STEP(c,0xCD2AU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29084)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD2E: lea %fp@(-7898),%a4 */
    { STEP(c,0xCD2EU,8);
    c->a[4]=(uint32_t)((c->a[6]+(uint32_t)(-7898)));
    }
    /* 00CD32: addaw %d0,%a4 */
    { STEP(c,0xCD32U,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->a[4]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CD34: addaw %d0,%a4 */
    { STEP(c,0xCD34U,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->a[4]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CD36: lea %fp@(-7642),%a5 */
    { STEP(c,0xCD36U,8);
    c->a[5]=(uint32_t)((c->a[6]+(uint32_t)(-7642)));
    }
    /* 00CD3A: btst #0,%d0 */
    { STEP(c,0xCD3AU,10);
    {unsigned b=(0x0U&31U); c->z=((c->d[0]>>b)&1U)==0;
    }
    }
    /* 00CD3E: bnes 0xcd44 */
    { STEP(c,0xCD3EU,10);
    if(CC_NE(c)) goto L_00CD44;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CD40: addaw #80,%a5 */
    { STEP(c,0xCD40U,12);
    uint32_t t1=0x50U;
    c->a[5]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00CD44: /* movew %d0,%d1 */
    { STEP(c,0xCD44U,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD46: andiw #3,%d0 */
    { STEP(c,0xCD46U,8);
    uint32_t t1=0x3U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00CD4A: addaw %d0,%a0 */
    { STEP(c,0xCD4AU,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CD4C: negw %d0 */
    { STEP(c,0xCD4CU,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=SUB_FLAGS(c,0U,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t2)&0xFFFFU);
    }
    /* 00CD4E: addqw #3,%d0 */
    { STEP(c,0xCD4EU,4);
    uint32_t t1=0x3U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CD50: andiw #-4,%d1 */
    { STEP(c,0xCD50U,8);
    uint32_t t1=0xFFFCU;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00CD54: extl %d1 */
    { STEP(c,0xCD54U,4);
    c->d[1]=(uint32_t)(int32_t)(int16_t)(c->d[1]&0xFFFFU); FLAGS_NZ(c,c->d[1],4);
    c->v=0;c->cf=0;
    }
    /* 00CD56: lsll #4,%d1 */
    { STEP(c,0xCD56U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[1],4U,4);
    c->d[1]=(uint32_t)(t1);
    }
    /* 00CD58: addal %d1,%a0 */
    { STEP(c,0xCD58U,8);
    uint32_t t1=c->d[1];
    c->a[0]+=t1;
    }
    /* 00CD5A: lsll #2,%d1 */
    { STEP(c,0xCD5AU,8);
    uint32_t t1=SHIFT_LSL(c,c->d[1],2U,4);
    c->d[1]=(uint32_t)(t1);
    }
    /* 00CD5C: addal %d1,%a0 */
    { STEP(c,0xCD5CU,8);
    uint32_t t1=c->d[1];
    c->a[0]+=t1;
    }
    /* 00CD5E: movew %fp@(-29080),%d5 */
    { STEP(c,0xCD5EU,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29080)));
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD62: subw %fp@(-29084),%d5 */
    { STEP(c,0xCD62U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29084)));
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CD66: addqw #1,%d5 */
    { STEP(c,0xCD66U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CD68: beqw 0xcf2e */
    { STEP(c,0xCD68U,10);
    if(CC_EQ(c)) goto L_00CF2E;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CD6C: bmiw 0xcf2e */
    { STEP(c,0xCD6CU,10);
    if(CC_MI(c)) goto L_00CF2E;
    c->cycles+=2; /* branch not taken */
    }

*empty=0;return;
L_00CF2E:*empty=1;return;
