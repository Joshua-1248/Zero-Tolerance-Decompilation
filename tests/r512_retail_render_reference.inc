/* Unmodified retail C bodies for differential test. */

#include "bzt_engine_leaves.h"

static void ref_000C44(ZTCpu *c) {
    goto L_000C44;
L_000C44: /* movel #1073741840,0xc00004 */
    { STEP(c,0xC44U,28);
    uint32_t t1=0x40000010U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 000C4E: movel #0,0xc00000 */
    { STEP(c,0xC4EU,28);
    uint32_t t1=0x0U;
    WR32(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 000C58: rts  */
    { STEP(c,0xC58U,16);
    c->a[7]+=4; return;
    }
}

static void ref_000C68(ZTCpu *c) {
    goto L_000C68;
L_000C68: /* movew #0,0xc00000 */
    { STEP(c,0xC68U,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 000C70: dbf %d7,0xc68 */
    { STEP(c,0xC70U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[7]-1); c->d[7]=(c->d[7]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_000C68; c->cycles+=4; } else c->cycles+=2;
    }
    /* 000C74: movel #2080374786,0xc00004 */
    { STEP(c,0xC74U,28);
    uint32_t t1=0x7C000002U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 000C7E: movew #0,0xc00000 */
    { STEP(c,0xC7EU,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 000C86: movew #0,0xc00000 */
    { STEP(c,0xC86U,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 000C8E: movel #1073741840,0xc00004 */
    { STEP(c,0xC8EU,28);
    uint32_t t1=0x40000010U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 000C98: movew #0,0xc00000 */
    { STEP(c,0xC98U,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 000CA0: movew #0,0xc00000 */
    { STEP(c,0xCA0U,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 000CA8: rts  */
    { STEP(c,0xCA8U,16);
    c->a[7]+=4; return;
    }
}

static void ref_001A0C(ZTCpu *c) {
    goto L_001A0C;
L_001A0C: /* movew %sr,%sp@- */
    { STEP(c,0x1A0CU,14);
    c->a[7]-=2;
    uint32_t t1=c->a[7];
    WR16(c,t1,SR_GET(c));
    }
    /* 001A0E: movew #9984,%sr */
    { STEP(c,0x1A0EU,16);
    SR_SET(c,0x2700U);
    }
    /* 001A12: movel #2013265922,0xc00004 */
    { STEP(c,0x1A12U,28);
    uint32_t t1=0x78000002U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 001A1C: movel #0,0xc00000 */
    { STEP(c,0x1A1CU,28);
    uint32_t t1=0x0U;
    WR32(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 001A26: movel #0,0xc00000 */
    { STEP(c,0x1A26U,28);
    uint32_t t1=0x0U;
    WR32(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 001A30: movew %sp@+,%sr */
    { STEP(c,0x1A30U,16);
    uint32_t t1=c->a[7];
    SR_SET(c,RD16(c,t1));
    c->a[7]+=2;
    }
    /* 001A32: rts  */
    { STEP(c,0x1A32U,16);
    c->a[7]+=4; return;
    }
}

static void ref_001C08(ZTCpu *c) {
    goto L_001C08;
L_001C08: /* movel #-1073741824,0xc00004 */
    { STEP(c,0x1C08U,28);
    uint32_t t1=0xC0000000U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 001C12: moveal #12582912,%a4 */
    { STEP(c,0x1C12U,12);
    uint32_t t1=0xC00000U;
    c->a[4]=(uint32_t)(t1);
    }
    /* 001C18: movew #31,%d0 */
    { STEP(c,0x1C18U,8);
    uint32_t t1=0x1FU;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_001C1C: /* movel %a0@+,%a4@ */
    { STEP(c,0x1C1CU,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001C1E: dbf %d0,0x1c1c */
    { STEP(c,0x1C1EU,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[0]-1); c->d[0]=(c->d[0]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_001C1C; c->cycles+=4; } else c->cycles+=2;
    }
    /* 001C22: rts  */
    { STEP(c,0x1C22U,16);
    c->a[7]+=4; return;
    }
}

static void ref_008108(ZTCpu *c) {
    goto L_008108;
L_008108: /* addqw #4,%a0 */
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

static void ref_00D7C0(ZTCpu *c) {
    goto L_00D7C0;
L_00D7C0: /* tstw %d0 */
    { STEP(c,0xD7C0U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00D7C2: bpls 0xd7c6 */
    { STEP(c,0xD7C2U,10);
    if(CC_PL(c)) goto L_00D7C6;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00D7C4: negw %d0 */
    { STEP(c,0xD7C4U,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=SUB_FLAGS(c,0U,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t2)&0xFFFFU);
    }
L_00D7C6: /* tstw %d1 */
    { STEP(c,0xD7C6U,4);
    FLAGS_NZ(c,(c->d[1]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00D7C8: bpls 0xd7cc */
    { STEP(c,0xD7C8U,10);
    if(CC_PL(c)) goto L_00D7CC;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00D7CA: negw %d1 */
    { STEP(c,0xD7CAU,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=SUB_FLAGS(c,0U,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t2)&0xFFFFU);
    }
L_00D7CC: /* movew %d0,%d2 */
    { STEP(c,0xD7CCU,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00D7CE: cmpw %d1,%d2 */
    { STEP(c,0xD7CEU,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00D7D0: bccs 0xd7d4 */
    { STEP(c,0xD7D0U,10);
    if(CC_CC(c)) goto L_00D7D4;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00D7D2: movew %d1,%d2 */
    { STEP(c,0xD7D2U,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00D7D4: /* addw %d1,%d0 */
    { STEP(c,0xD7D4U,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00D7D6: addw %d2,%d0 */
    { STEP(c,0xD7D6U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00D7D8: asrw #1,%d0 */
    { STEP(c,0xD7D8U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),1U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00D7DA: rts  */
    { STEP(c,0xD7DAU,16);
    c->a[7]+=4; return;
    }
}

static void ref_01C616(ZTCpu *c) {
    goto L_01C616;
L_01C616: /* bset #1,%fp@(-31018) */
    { STEP(c,0x1C616U,20);
    {unsigned b=(0x1U&7U); uint32_t ad=(c->a[6]+(uint32_t)(-31018)); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    WR8(c,ad,v|(1U<<b));
    }
    }
    /* 01C61C: rts  */
    { STEP(c,0x1C61CU,16);
    c->a[7]+=4; return;
    }
}

static void ref_01C61E(ZTCpu *c) {
    goto L_01C61E;
L_01C61E: /* bclr #1,%fp@(-31018) */
    { STEP(c,0x1C61EU,20);
    {unsigned b=(0x1U&7U); uint32_t ad=(c->a[6]+(uint32_t)(-31018)); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    WR8(c,ad,v&~(1U<<b));
    }
    }
    /* 01C624: rts  */
    { STEP(c,0x1C624U,16);
    c->a[7]+=4; return;
    }
}

static void ref_058660(ZTCpu *c) {
    goto L_058660;
L_058660: /* movemw %d1-%d2,%sp@- */
    { STEP(c,0x58660U,8);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->a[7]-=2; WR16(c,c->a[7],(c->d[2]&0xFFFFU));
    c->a[7]-=2; WR16(c,c->a[7],(c->d[1]&0xFFFFU));
    }
    /* 058664: andiw #255,%d1 */
    { STEP(c,0x58664U,8);
    uint32_t t1=0xFFU;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 058668: movew %d1,%d2 */
    { STEP(c,0x58668U,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 05866A: andiw #7,%d2 */
    { STEP(c,0x5866AU,8);
    uint32_t t1=0x7U;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 05866E: asrw #3,%d1 */
    { STEP(c,0x5866EU,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[1]&0xFFFFU),3U,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 058670: btst #0,%d0 */
    { STEP(c,0x58670U,10);
    {unsigned b=(0x0U&31U); c->z=((c->d[0]>>b)&1U)==0;
    }
    }
    /* 058674: beqs 0x5867c */
    { STEP(c,0x58674U,10);
    if(CC_EQ(c)) goto L_05867C;
    c->cycles+=-2; /* branch not taken */
    }
    /* 058676: bset %d2,%a1@(0,%d1:w) */
    { STEP(c,0x58676U,18);
    {unsigned b=(c->d[2]&7U); uint32_t ad=(c->a[1]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[1]); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    WR8(c,ad,v|(1U<<b));
    }
    }
    /* 05867A: bras 0x58680 */
    { STEP(c,0x5867AU,10);
    goto L_058680;
    }
L_05867C: /* bclr %d2,%a1@(0,%d1:w) */
    { STEP(c,0x5867CU,18);
    {unsigned b=(c->d[2]&7U); uint32_t ad=(c->a[1]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[1]); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    WR8(c,ad,v&~(1U<<b));
    }
    }
L_058680: /* movemw %sp@+,%d1-%d2 */
    { STEP(c,0x58680U,12);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->d[1]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    c->d[2]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    }
    /* 058684: addqw #1,%d1 */
    { STEP(c,0x58684U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 058686: rorw #1,%d0 */
    { STEP(c,0x58686U,6);
    uint32_t t1=SHIFT_ROR(c,(c->d[0]&0xFFFFU),1U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 058688: rts  */
    { STEP(c,0x58688U,16);
    c->a[7]+=4; return;
    }
}

static void ref_05868A(ZTCpu *c) {
    goto L_05868A;
L_05868A: /* rorw #1,%d0 */
    { STEP(c,0x5868AU,6);
    uint32_t t1=SHIFT_ROR(c,(c->d[0]&0xFFFFU),1U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 05868C: movemw %d1-%d2,%sp@- */
    { STEP(c,0x5868CU,8);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->a[7]-=2; WR16(c,c->a[7],(c->d[2]&0xFFFFU));
    c->a[7]-=2; WR16(c,c->a[7],(c->d[1]&0xFFFFU));
    }
    /* 058690: andiw #255,%d2 */
    { STEP(c,0x58690U,8);
    uint32_t t1=0xFFU;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 058694: movew %d2,%d1 */
    { STEP(c,0x58694U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 058696: andiw #7,%d1 */
    { STEP(c,0x58696U,8);
    uint32_t t1=0x7U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 05869A: asrw #3,%d2 */
    { STEP(c,0x5869AU,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[2]&0xFFFFU),3U,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 05869C: btst %d1,%a2@(0,%d2:w) */
    { STEP(c,0x5869CU,14);
    {unsigned b=(c->d[1]&7U); uint32_t ad=(c->a[2]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[2]); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    }
    }
    /* 0586A0: beqs 0x586a8 */
    { STEP(c,0x586A0U,10);
    if(CC_EQ(c)) goto L_0586A8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 0586A2: bset #0,%d0 */
    { STEP(c,0x586A2U,10);
    {unsigned b=(0x0U&31U); c->z=((c->d[0]>>b)&1U)==0;
    c->d[0]|=1U<<b;
    }
    }
    /* 0586A6: bras 0x586ac */
    { STEP(c,0x586A6U,10);
    goto L_0586AC;
    }
L_0586A8: /* bclr #0,%d0 */
    { STEP(c,0x586A8U,12);
    {unsigned b=(0x0U&31U); c->z=((c->d[0]>>b)&1U)==0;
    c->d[0]&=~(1U<<b);
    }
    }
L_0586AC: /* movemw %sp@+,%d1-%d2 */
    { STEP(c,0x586ACU,12);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->d[1]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    c->d[2]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    }
    /* 0586B0: addqw #1,%d2 */
    { STEP(c,0x586B0U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 0586B2: rts  */
    { STEP(c,0x586B2U,16);
    c->a[7]+=4; return;
    }
}

static void ref_0586DC(ZTCpu *c) {
    goto L_0586DC;
L_0586DC: /* moveb %a1@,%d0 */
    { STEP(c,0x586DCU,8);
    uint32_t t1=RD8(c,c->a[1]);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0586DE: eorb %d3,%d0 */
    { STEP(c,0x586DEU,4);
    uint32_t t1=(c->d[3]&0xFFU);
    uint32_t t2=(c->d[0]&0xFFU);
    uint32_t t3=t2^t1;
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t3)&0xFFU);
    FLAGS_NZ(c,t3,1); c->v=0; c->cf=0;
    }
    /* 0586E0: rorl #7,%d3 */
    { STEP(c,0x586E0U,8);
    uint32_t t1=SHIFT_ROR(c,c->d[3],7U,4);
    c->d[3]=(uint32_t)(t1);
    }
    /* 0586E2: swap %d3 */
    { STEP(c,0x586E2U,4);
    c->d[3]=(c->d[3]>>16)|(c->d[3]<<16); FLAGS_NZ(c,c->d[3],4); c->v=0; c->cf=0;
    }
    /* 0586E4: moveb %d0,%a1@+ */
    { STEP(c,0x586E4U,8);
    uint32_t t1=(c->d[0]&0xFFU);
    uint32_t t2=c->a[1];
    WR8(c,t2,t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    c->a[1]+=1;
    }
    /* 0586E6: rts  */
    { STEP(c,0x586E6U,16);
    c->a[7]+=4; return;
    }
}

static void ref_058714(ZTCpu *c) {
    goto L_058714;
L_058714: /* moveb %a2@,%d0 */
    { STEP(c,0x58714U,8);
    uint32_t t1=RD8(c,c->a[2]);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 058716: eorb %d3,%d0 */
    { STEP(c,0x58716U,4);
    uint32_t t1=(c->d[3]&0xFFU);
    uint32_t t2=(c->d[0]&0xFFU);
    uint32_t t3=t2^t1;
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t3)&0xFFU);
    FLAGS_NZ(c,t3,1); c->v=0; c->cf=0;
    }
    /* 058718: rorl #7,%d3 */
    { STEP(c,0x58718U,8);
    uint32_t t1=SHIFT_ROR(c,c->d[3],7U,4);
    c->d[3]=(uint32_t)(t1);
    }
    /* 05871A: swap %d3 */
    { STEP(c,0x5871AU,4);
    c->d[3]=(c->d[3]>>16)|(c->d[3]<<16); FLAGS_NZ(c,c->d[3],4); c->v=0; c->cf=0;
    }
    /* 05871C: moveb %d0,%a2@+ */
    { STEP(c,0x5871CU,8);
    uint32_t t1=(c->d[0]&0xFFU);
    uint32_t t2=c->a[2];
    WR8(c,t2,t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    c->a[2]+=1;
    }
    /* 05871E: rts  */
    { STEP(c,0x5871EU,16);
    c->a[7]+=4; return;
    }
}

static void ref_0C5CF0(ZTCpu *c) {
    goto L_0C5CF0;
L_0C5CF0: /* moveb %d0,%a1@(0,%d1:w) */
    { STEP(c,0xC5CF0U,14);
    uint32_t t1=(c->d[0]&0xFFU);
    WR8(c,(c->a[1]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[1]),t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0C5CF4: addqb #1,%d1 */
    { STEP(c,0xC5CF4U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,1);
    c->d[1]=(c->d[1]&0xFFFFFF00U)|((t3)&0xFFU);
    }
    /* 0C5CF6: andib #63,%d1 */
    { STEP(c,0xC5CF6U,8);
    uint32_t t1=0x3FU;
    uint32_t t2=(c->d[1]&0xFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFFFF00U)|((t3)&0xFFU);
    FLAGS_NZ(c,t3,1); c->v=0; c->cf=0;
    }
    /* 0C5CFA: moveb %d1,%a0@ */
    { STEP(c,0xC5CFAU,8);
    uint32_t t1=(c->d[1]&0xFFU);
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0C5CFC: rts  */
    { STEP(c,0xC5CFCU,16);
    c->a[7]+=4; return;
    }
}

static void (*const references[])(ZTCpu *)={ref_000C44,ref_000C68,ref_001A0C,ref_001C08,ref_008108,ref_00D7C0,ref_01C616,ref_01C61E,ref_058660,ref_05868A,ref_0586DC,ref_058714,ref_0C5CF0};
