#ifndef ZT_NATIVE_SHARED_LEAVES_R520_H
#define ZT_NATIVE_SHARED_LEAVES_R520_H
#include "native_m68k_rt_r158.h"
#include "native_shared_video_transfer_r535.h"
/* Shared original-engine routines. Entry is the active cartridge PC, not a behavior selector.
 * All instructions are from the retained retail C and verified BZT byte spans. */
static inline void zt_shared_000C44(ZTCpu *c,uint32_t entry);
static inline void zt_shared_000C68(ZTCpu *c,uint32_t entry);
static inline void zt_shared_001A0C(ZTCpu *c,uint32_t entry);
static inline void zt_shared_001C08(ZTCpu *c,uint32_t entry);
static inline void zt_shared_002728(ZTCpu *c,uint32_t entry);
static inline void zt_shared_008108(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00BFE2(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00BFF0(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00BFFA(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00C000(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00C010(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00C1DE(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00C1F6(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00C3DA(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00C3F2(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00C400(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00C5D6(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00C5EE(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00C600(ZTCpu *c,uint32_t entry);
static inline void zt_shared_00D7C0(ZTCpu *c,uint32_t entry);
static inline void zt_shared_01C616(ZTCpu *c,uint32_t entry);
static inline void zt_shared_01C61E(ZTCpu *c,uint32_t entry);
static inline void zt_shared_01F610(ZTCpu *c,uint32_t entry);
static inline void zt_shared_01F62C(ZTCpu *c,uint32_t entry);
static inline void zt_shared_01F648(ZTCpu *c,uint32_t entry);
static inline void zt_shared_01F66C(ZTCpu *c,uint32_t entry);
static inline void zt_shared_01F698(ZTCpu *c,uint32_t entry);
static inline void zt_shared_01F6AA(ZTCpu *c,uint32_t entry);
static inline void zt_shared_01F6FE(ZTCpu *c,uint32_t entry);
static inline void zt_shared_01F70A(ZTCpu *c,uint32_t entry);
static inline void zt_shared_01F750(ZTCpu *c,uint32_t entry);
static inline void zt_shared_01F84E(ZTCpu *c,uint32_t entry);
static inline void zt_shared_058660(ZTCpu *c,uint32_t entry);
static inline void zt_shared_05868A(ZTCpu *c,uint32_t entry);
static inline void zt_shared_0586DC(ZTCpu *c,uint32_t entry);
static inline void zt_shared_058714(ZTCpu *c,uint32_t entry);
static inline void zt_shared_0C5CF0(ZTCpu *c,uint32_t entry);

static inline void zt_shared_000C44(ZTCpu *c,uint32_t entry) {
    goto L_000C44;
L_000C44: /* movel #1073741840,0xc00004 */
    { STEP(c,entry+0x0U,28);
    uint32_t t1=0x40000010U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 000C4E: movel #0,0xc00000 */
    { STEP(c,entry+0xAU,28);
    uint32_t t1=0x0U;
    WR32(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 000C58: rts  */
    { STEP(c,entry+0x14U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_000C68(ZTCpu *c,uint32_t entry) {
    goto L_000C68;
L_000C68: /* movew #0,0xc00000 */
    { STEP(c,entry+0x0U,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 000C70: dbf %d7,0xc68 */
    { STEP(c,entry+0x8U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[7]-1); c->d[7]=(c->d[7]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_000C68; c->cycles+=4; } else c->cycles+=2;
    }
    /* 000C74: movel #2080374786,0xc00004 */
    { STEP(c,entry+0xCU,28);
    uint32_t t1=0x7C000002U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 000C7E: movew #0,0xc00000 */
    { STEP(c,entry+0x16U,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 000C86: movew #0,0xc00000 */
    { STEP(c,entry+0x1EU,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 000C8E: movel #1073741840,0xc00004 */
    { STEP(c,entry+0x26U,28);
    uint32_t t1=0x40000010U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 000C98: movew #0,0xc00000 */
    { STEP(c,entry+0x30U,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 000CA0: movew #0,0xc00000 */
    { STEP(c,entry+0x38U,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 000CA8: rts  */
    { STEP(c,entry+0x40U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_001A0C(ZTCpu *c,uint32_t entry) {
    goto L_001A0C;
L_001A0C: /* movew %sr,%sp@- */
    { STEP(c,entry+0x0U,14);
    c->a[7]-=2;
    uint32_t t1=c->a[7];
    WR16(c,t1,SR_GET(c));
    }
    /* 001A0E: movew #9984,%sr */
    { STEP(c,entry+0x2U,16);
    SR_SET(c,0x2700U);
    }
    zt_video_clear_scroll(c,entry+6); if(c->fault) return;
    /* 001A30: movew %sp@+,%sr */
    { STEP(c,entry+0x24U,16);
    uint32_t t1=c->a[7];
    SR_SET(c,RD16(c,t1));
    c->a[7]+=2;
    }
    /* 001A32: rts  */
    { STEP(c,entry+0x26U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_001C08(ZTCpu *c,uint32_t entry) {
    goto L_001C08;
L_001C08: /* movel #-1073741824,0xc00004 */
    { STEP(c,entry+0x0U,28);
    uint32_t t1=0xC0000000U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 001C12: moveal #12582912,%a4 */
    { STEP(c,entry+0xAU,12);
    uint32_t t1=0xC00000U;
    c->a[4]=(uint32_t)(t1);
    }
    /* 001C18: movew #31,%d0 */
    { STEP(c,entry+0x10U,8);
    uint32_t t1=0x1FU;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_001C1C: /* movel %a0@+,%a4@ */
    { STEP(c,entry+0x14U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001C1E: dbf %d0,0x1c1c */
    { STEP(c,entry+0x16U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[0]-1); c->d[0]=(c->d[0]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_001C1C; c->cycles+=4; } else c->cycles+=2;
    }
    /* 001C22: rts  */
    { STEP(c,entry+0x1AU,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_002728(ZTCpu *c,uint32_t entry) {
    goto L_002728;
L_002728: /* moveb %d2,%d0 */
    { STEP(c,entry+0x0U,4);
    uint32_t t1=(c->d[2]&0xFFU);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00272A: bras 0x2734 */
    { STEP(c,entry+0x2U,10);
    goto L_002734;
    }
L_002734: /* movew #1024,%d0 */
    { STEP(c,entry+0xCU,8);
    uint32_t t1=0x400U;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 002738: addiw #176,%d1 */
    { STEP(c,entry+0x10U,8);
    uint32_t t1=0xB0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00273C: addiw #224,%d2 */
    { STEP(c,entry+0x14U,8);
    uint32_t t1=0xE0U;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 002740: rts  */
    { STEP(c,entry+0x18U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_008108(ZTCpu *c,uint32_t entry) {
    goto L_008108;
L_008108: /* addqw #4,%a0 */
    { STEP(c,entry+0x0U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00810A: moveb %a5@+,%a0@ */
    { STEP(c,entry+0x2U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 00810C: addqw #4,%a0 */
    { STEP(c,entry+0x4U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00810E: moveb %a5@+,%a0@ */
    { STEP(c,entry+0x6U,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008110: addqw #4,%a0 */
    { STEP(c,entry+0x8U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008112: moveb %a5@+,%a0@ */
    { STEP(c,entry+0xAU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008114: addqw #4,%a0 */
    { STEP(c,entry+0xCU,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 008116: moveb %a5@+,%a0@ */
    { STEP(c,entry+0xEU,12);
    uint32_t t1=c->a[5];
    uint32_t t2=RD8(c,t1);
    c->a[5]+=1;
    WR8(c,c->a[0],t2);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 008118: addqw #4,%a0 */
    { STEP(c,entry+0x10U,8);
    uint32_t t1=0x4U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00811A: lea %a5@(-80),%a5 */
    { STEP(c,entry+0x12U,8);
    c->a[5]=(uint32_t)((c->a[5]+(uint32_t)(-80)));
    }
    /* 00811E: lea %a0@(-320),%a0 */
    { STEP(c,entry+0x16U,8);
    c->a[0]=(uint32_t)((c->a[0]+(uint32_t)(-320)));
    }
    /* 008122: rts  */
    { STEP(c,entry+0x1AU,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_00BFE2(ZTCpu *c,uint32_t entry) {
    goto L_00BFE2;
L_00BFE2: /* addqw #1,%a0 */
    { STEP(c,entry+0x0U,8);
    uint32_t t1=0x1U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BFE4: addqw #1,%d0 */
    { STEP(c,entry+0x2U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BFE6: addw %a4@,%d2 */
    { STEP(c,entry+0x4U,8);
    uint32_t t1=RD16(c,c->a[4]);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BFE8: cmpw %d7,%d2 */
    { STEP(c,entry+0x6U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00BFEA: blss 0xbff8 */
    { STEP(c,entry+0x8U,10);
    if(CC_LS(c)) goto L_00BFF8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00BFEC: movew %d2,%d3 */
    { STEP(c,entry+0xAU,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00BFEE: andw %d7,%d2 */
    { STEP(c,entry+0xCU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    zt_shared_00BFF0(c,entry+0xEU); return; /* flow continues into original entry 00BFF0 */
L_00BFF8: /* rts  */
    { STEP(c,entry+0x16U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_00BFF0(ZTCpu *c,uint32_t entry) {
    goto L_00BFF0;
L_00BFF0: /* lsrw #8,%d3 */
    { STEP(c,entry+0x0U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BFF2: addw %d3,%d1 */
    { STEP(c,entry+0x2U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00BFF4: lslw #5,%d3 */
    { STEP(c,entry+0x4U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00BFF6: addaw %d3,%a0 */
    { STEP(c,entry+0x6U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BFF8: rts  */
    { STEP(c,entry+0x8U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_00BFFA(ZTCpu *c,uint32_t entry) {
    goto L_00BFFA;
L_00BFFA: /* addaw #32,%a1 */
    { STEP(c,entry+0x0U,12);
    uint32_t t1=0x20U;
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00BFFE: addqw #1,%d5 */
    { STEP(c,entry+0x4U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    zt_shared_00C000(c,entry+0x6U); return; /* flow continues into original entry 00C000 */
}

static inline void zt_shared_00C000(ZTCpu *c,uint32_t entry) {
    goto L_00C000;
L_00C000: /* addw %a4@(2),%d6 */
    { STEP(c,entry+0x0U,12);
    uint32_t t1=RD16(c,(c->a[4]+(uint32_t)(2)));
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C004: cmpw %d7,%d6 */
    { STEP(c,entry+0x4U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C006: blss 0xc012 */
    { STEP(c,entry+0x6U,10);
    if(CC_LS(c)) goto L_00C012;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C008: movew %d6,%d3 */
    { STEP(c,entry+0x8U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C00A: andw %d7,%d6 */
    { STEP(c,entry+0xAU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C00C: lsrw #8,%d3 */
    { STEP(c,entry+0xCU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C00E: addw %d3,%d4 */
    { STEP(c,entry+0xEU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    zt_shared_00C010(c,entry+0x10U); return; /* flow continues into original entry 00C010 */
L_00C012: /* rts  */
    { STEP(c,entry+0x12U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_00C1DE(ZTCpu *c,uint32_t entry) {
    goto L_00C1DE;
L_00C1DE: /* addqw #1,%a0 */
    { STEP(c,entry+0x0U,8);
    uint32_t t1=0x1U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C1E0: addqw #1,%d0 */
    { STEP(c,entry+0x2U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C1E2: addw %a4@,%d2 */
    { STEP(c,entry+0x4U,8);
    uint32_t t1=RD16(c,c->a[4]);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C1E4: cmpw %d7,%d2 */
    { STEP(c,entry+0x6U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C1E6: blss 0xc1f4 */
    { STEP(c,entry+0x8U,10);
    if(CC_LS(c)) goto L_00C1F4;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C1E8: movew %d2,%d3 */
    { STEP(c,entry+0xAU,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C1EA: andw %d7,%d2 */
    { STEP(c,entry+0xCU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C1EC: lsrw #8,%d3 */
    { STEP(c,entry+0xEU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C1EE: subw %d3,%d1 */
    { STEP(c,entry+0x10U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C1F0: lslw #5,%d3 */
    { STEP(c,entry+0x12U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C1F2: subaw %d3,%a0 */
    { STEP(c,entry+0x14U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00C1F4: /* rts  */
    { STEP(c,entry+0x16U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_00C1F6(ZTCpu *c,uint32_t entry) {
    goto L_00C1F6;
L_00C1F6: /* subaw #32,%a1 */
    { STEP(c,entry+0x0U,12);
    uint32_t t1=0x20U;
    c->a[1]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C1FA: subqw #1,%d5 */
    { STEP(c,entry+0x4U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C1FC: addw %a4@(2),%d6 */
    { STEP(c,entry+0x6U,12);
    uint32_t t1=RD16(c,(c->a[4]+(uint32_t)(2)));
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C200: cmpw %d7,%d6 */
    { STEP(c,entry+0xAU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C202: blss 0xc20e */
    { STEP(c,entry+0xCU,10);
    if(CC_LS(c)) goto L_00C20E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C204: movew %d6,%d3 */
    { STEP(c,entry+0xEU,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C206: andw %d7,%d6 */
    { STEP(c,entry+0x10U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C208: lsrw #8,%d3 */
    { STEP(c,entry+0x12U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C20A: addw %d3,%d4 */
    { STEP(c,entry+0x14U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C20C: addaw %d3,%a1 */
    { STEP(c,entry+0x16U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00C20E: /* rts  */
    { STEP(c,entry+0x18U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_00C3DA(ZTCpu *c,uint32_t entry) {
    goto L_00C3DA;
L_00C3DA: /* subqw #1,%a0 */
    { STEP(c,entry+0x0U,8);
    uint32_t t1=0x1U;
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C3DC: subqw #1,%d0 */
    { STEP(c,entry+0x2U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C3DE: addw %a4@,%d2 */
    { STEP(c,entry+0x4U,8);
    uint32_t t1=RD16(c,c->a[4]);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C3E0: cmpw %d7,%d2 */
    { STEP(c,entry+0x6U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C3E2: blss 0xc3f0 */
    { STEP(c,entry+0x8U,10);
    if(CC_LS(c)) goto L_00C3F0;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C3E4: movew %d2,%d3 */
    { STEP(c,entry+0xAU,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C3E6: andw %d7,%d2 */
    { STEP(c,entry+0xCU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C3E8: lsrw #8,%d3 */
    { STEP(c,entry+0xEU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C3EA: subw %d3,%d1 */
    { STEP(c,entry+0x10U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C3EC: lslw #5,%d3 */
    { STEP(c,entry+0x12U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C3EE: subaw %d3,%a0 */
    { STEP(c,entry+0x14U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00C3F0: /* rts  */
    { STEP(c,entry+0x16U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_00C3F2(ZTCpu *c,uint32_t entry) {
    goto L_00C3F2;
L_00C3F2: /* subaw #32,%a1 */
    { STEP(c,entry+0x0U,12);
    uint32_t t1=0x20U;
    c->a[1]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C3F6: subqw #1,%d5 */
    { STEP(c,entry+0x4U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C3F8: addw %a4@(2),%d6 */
    { STEP(c,entry+0x6U,12);
    uint32_t t1=RD16(c,(c->a[4]+(uint32_t)(2)));
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C3FC: cmpw %d7,%d6 */
    { STEP(c,entry+0xAU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C3FE: blss 0xc40a */
    { STEP(c,entry+0xCU,10);
    if(CC_LS(c)) goto L_00C40A;
    c->cycles+=-2; /* branch not taken */
    }
    zt_shared_00C400(c,entry+0xEU); return; /* flow continues into original entry 00C400 */
L_00C40A: /* rts  */
    { STEP(c,entry+0x18U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_00C400(ZTCpu *c,uint32_t entry) {
    goto L_00C400;
L_00C400: /* movew %d6,%d3 */
    { STEP(c,entry+0x0U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C402: andw %d7,%d6 */
    { STEP(c,entry+0x2U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C404: lsrw #8,%d3 */
    { STEP(c,entry+0x4U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C406: subw %d3,%d4 */
    { STEP(c,entry+0x6U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C408: subaw %d3,%a1 */
    { STEP(c,entry+0x8U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[1]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C40A: rts  */
    { STEP(c,entry+0xAU,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_00C5D6(ZTCpu *c,uint32_t entry) {
    goto L_00C5D6;
L_00C5D6: /* subqw #1,%a0 */
    { STEP(c,entry+0x0U,8);
    uint32_t t1=0x1U;
    c->a[0]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C5D8: subqw #1,%d0 */
    { STEP(c,entry+0x2U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C5DA: addw %a4@,%d2 */
    { STEP(c,entry+0x4U,8);
    uint32_t t1=RD16(c,c->a[4]);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C5DC: cmpw %d7,%d2 */
    { STEP(c,entry+0x6U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C5DE: blss 0xc5ec */
    { STEP(c,entry+0x8U,10);
    if(CC_LS(c)) goto L_00C5EC;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C5E0: movew %d2,%d3 */
    { STEP(c,entry+0xAU,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C5E2: andw %d7,%d2 */
    { STEP(c,entry+0xCU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00C5E4: lsrw #8,%d3 */
    { STEP(c,entry+0xEU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C5E6: addw %d3,%d1 */
    { STEP(c,entry+0x10U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C5E8: lslw #5,%d3 */
    { STEP(c,entry+0x12U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C5EA: addaw %d3,%a0 */
    { STEP(c,entry+0x14U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00C5EC: /* rts  */
    { STEP(c,entry+0x16U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_00C5EE(ZTCpu *c,uint32_t entry) {
    goto L_00C5EE;
L_00C5EE: /* addaw #32,%a1 */
    { STEP(c,entry+0x0U,12);
    uint32_t t1=0x20U;
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C5F2: addqw #1,%d5 */
    { STEP(c,entry+0x4U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C5F4: addw %a4@(2),%d6 */
    { STEP(c,entry+0x6U,12);
    uint32_t t1=RD16(c,(c->a[4]+(uint32_t)(2)));
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C5F8: cmpw %d7,%d6 */
    { STEP(c,entry+0xAU,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00C5FA: blss 0xc606 */
    { STEP(c,entry+0xCU,10);
    if(CC_LS(c)) goto L_00C606;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00C5FC: movew %d6,%d3 */
    { STEP(c,entry+0xEU,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00C5FE: andw %d7,%d6 */
    { STEP(c,entry+0x10U,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    zt_shared_00C600(c,entry+0x12U); return; /* flow continues into original entry 00C600 */
L_00C606: /* rts  */
    { STEP(c,entry+0x18U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_00C600(ZTCpu *c,uint32_t entry) {
    goto L_00C600;
L_00C600: /* lsrw #8,%d3 */
    { STEP(c,entry+0x0U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00C602: subw %d3,%d4 */
    { STEP(c,entry+0x2U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00C604: subaw %d3,%a1 */
    { STEP(c,entry+0x4U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[1]-=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C606: rts  */
    { STEP(c,entry+0x6U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_00D7C0(ZTCpu *c,uint32_t entry) {
    goto L_00D7C0;
L_00D7C0: /* tstw %d0 */
    { STEP(c,entry+0x0U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00D7C2: bpls 0xd7c6 */
    { STEP(c,entry+0x2U,10);
    if(CC_PL(c)) goto L_00D7C6;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00D7C4: negw %d0 */
    { STEP(c,entry+0x4U,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=SUB_FLAGS(c,0U,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t2)&0xFFFFU);
    }
L_00D7C6: /* tstw %d1 */
    { STEP(c,entry+0x6U,4);
    FLAGS_NZ(c,(c->d[1]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 00D7C8: bpls 0xd7cc */
    { STEP(c,entry+0x8U,10);
    if(CC_PL(c)) goto L_00D7CC;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00D7CA: negw %d1 */
    { STEP(c,entry+0xAU,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=SUB_FLAGS(c,0U,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t2)&0xFFFFU);
    }
L_00D7CC: /* movew %d0,%d2 */
    { STEP(c,entry+0xCU,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00D7CE: cmpw %d1,%d2 */
    { STEP(c,entry+0xEU,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00D7D0: bccs 0xd7d4 */
    { STEP(c,entry+0x10U,10);
    if(CC_CC(c)) goto L_00D7D4;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00D7D2: movew %d1,%d2 */
    { STEP(c,entry+0x12U,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00D7D4: /* addw %d1,%d0 */
    { STEP(c,entry+0x14U,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00D7D6: addw %d2,%d0 */
    { STEP(c,entry+0x16U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00D7D8: asrw #1,%d0 */
    { STEP(c,entry+0x18U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),1U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00D7DA: rts  */
    { STEP(c,entry+0x1AU,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_01C616(ZTCpu *c,uint32_t entry) {
    goto L_01C616;
L_01C616: /* bset #1,%fp@(-31018) */
    { STEP(c,entry+0x0U,20);
    {unsigned b=(0x1U&7U); uint32_t ad=(c->a[6]+(uint32_t)(-31018)); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    WR8(c,ad,v|(1U<<b));
    }
    }
    /* 01C61C: rts  */
    { STEP(c,entry+0x6U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_01C61E(ZTCpu *c,uint32_t entry) {
    goto L_01C61E;
L_01C61E: /* bclr #1,%fp@(-31018) */
    { STEP(c,entry+0x0U,20);
    {unsigned b=(0x1U&7U); uint32_t ad=(c->a[6]+(uint32_t)(-31018)); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    WR8(c,ad,v&~(1U<<b));
    }
    }
    /* 01C624: rts  */
    { STEP(c,entry+0x6U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_01F610(ZTCpu *c,uint32_t entry) {
    goto L_01F610;
L_01F610: /* movel #-1073741824,0xc00004 */
    { STEP(c,entry+0x0U,28);
    uint32_t t1=0xC0000000U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F61A: movew #63,%d0 */
    { STEP(c,entry+0xAU,8);
    uint32_t t1=0x3FU;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_01F61E: /* movew #0,0xc00000 */
    { STEP(c,entry+0xEU,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F626: dbf %d0,0x1f61e */
    { STEP(c,entry+0x16U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[0]-1); c->d[0]=(c->d[0]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F61E; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F62A: rts  */
    { STEP(c,entry+0x1AU,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_01F62C(ZTCpu *c,uint32_t entry) {
    goto L_01F62C;
L_01F62C: /* movel #1073741824,0xc00004 */
    { STEP(c,entry+0x0U,28);
    uint32_t t1=0x40000000U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F636: movew #32767,%d0 */
    { STEP(c,entry+0xAU,8);
    uint32_t t1=0x7FFFU;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_01F63A: /* movew #0,0xc00000 */
    { STEP(c,entry+0xEU,20);
    uint32_t t1=0x0U;
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F642: dbf %d0,0x1f63a */
    { STEP(c,entry+0x16U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[0]-1); c->d[0]=(c->d[0]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F63A; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F646: rts  */
    { STEP(c,entry+0x1AU,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_01F648(ZTCpu *c,uint32_t entry) {
    goto L_01F648;
L_01F648: /* andil #3,%d0 */
    { STEP(c,entry+0x0U,16);
    uint32_t t1=0x3U;
    uint32_t t2=c->d[0];
    uint32_t t3=t2&t1;
    c->d[0]=(uint32_t)(t3);
    FLAGS_NZ(c,t3,4); c->v=0; c->cf=0;
    }
    /* 01F64E: lsll #5,%d0 */
    { STEP(c,entry+0x6U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[0],5U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 01F650: oriw #-16384,%d0 */
    { STEP(c,entry+0x8U,8);
    uint32_t t1=0xC000U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01F654: swap %d0 */
    { STEP(c,entry+0xCU,4);
    c->d[0]=(c->d[0]>>16)|(c->d[0]<<16); FLAGS_NZ(c,c->d[0],4); c->v=0; c->cf=0;
    }
    /* 01F656: movel %d0,0xc00004 */
    { STEP(c,entry+0xEU,20);
    uint32_t t1=c->d[0];
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F65C: movew #15,%d0 */
    { STEP(c,entry+0x14U,8);
    uint32_t t1=0xFU;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_01F660: /* movew %a0@+,0xc00000 */
    { STEP(c,entry+0x18U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD16(c,t1);
    c->a[0]+=2;
    WR16(c,0xC00000U,t2);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 01F666: dbf %d0,0x1f660 */
    { STEP(c,entry+0x1EU,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[0]-1); c->d[0]=(c->d[0]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F660; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F66A: rts  */
    { STEP(c,entry+0x22U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_01F66C(ZTCpu *c,uint32_t entry) {
    goto L_01F66C;
L_01F66C: /* andil #65535,%d0 */
    { STEP(c,entry+0x0U,16);
    uint32_t t1=0xFFFFU;
    uint32_t t2=c->d[0];
    uint32_t t3=t2&t1;
    c->d[0]=(uint32_t)(t3);
    FLAGS_NZ(c,t3,4); c->v=0; c->cf=0;
    }
    /* 01F672: andil #65535,%d1 */
    { STEP(c,entry+0x6U,16);
    uint32_t t1=0xFFFFU;
    uint32_t t2=c->d[1];
    uint32_t t3=t2&t1;
    c->d[1]=(uint32_t)(t3);
    FLAGS_NZ(c,t3,4); c->v=0; c->cf=0;
    }
    /* 01F678: lsll #7,%d0 */
    { STEP(c,entry+0xCU,8);
    uint32_t t1=SHIFT_LSL(c,c->d[0],7U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 01F67A: lsrw #2,%d0 */
    { STEP(c,entry+0xEU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[0]&0xFFFFU),2U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01F67C: swap %d0 */
    { STEP(c,entry+0x10U,4);
    c->d[0]=(c->d[0]>>16)|(c->d[0]<<16); FLAGS_NZ(c,c->d[0],4); c->v=0; c->cf=0;
    }
    /* 01F67E: bset #30,%d0 */
    { STEP(c,entry+0x12U,10);
    {unsigned b=(0x1EU&31U); c->z=((c->d[0]>>b)&1U)==0;
    c->d[0]|=1U<<b;
    }
    }
    /* 01F682: movel %d0,0xc00004 */
    { STEP(c,entry+0x16U,20);
    uint32_t t1=c->d[0];
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F688: lsll #3,%d1 */
    { STEP(c,entry+0x1CU,8);
    uint32_t t1=SHIFT_LSL(c,c->d[1],3U,4);
    c->d[1]=(uint32_t)(t1);
    }
    /* 01F68A: subqw #1,%d1 */
    { STEP(c,entry+0x1EU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_01F68C: /* movel %a0@+,0xc00000 */
    { STEP(c,entry+0x20U,28);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,0xC00000U,t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 01F692: dbf %d1,0x1f68c */
    { STEP(c,entry+0x26U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[1]-1); c->d[1]=(c->d[1]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F68C; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F696: rts  */
    { STEP(c,entry+0x2AU,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_01F698(ZTCpu *c,uint32_t entry) {
    goto L_01F698;
L_01F698: /* movel #1073741840,0xc00004 */
    { STEP(c,entry+0x0U,28);
    uint32_t t1=0x40000010U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F6A2: movew %d0,0xc00000 */
    { STEP(c,entry+0xAU,16);
    uint32_t t1=(c->d[0]&0xFFFFU);
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F6A8: rts  */
    { STEP(c,entry+0x10U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_01F6AA(ZTCpu *c,uint32_t entry) {
    goto L_01F6AA;
L_01F6AA: /* movel #1073872912,0xc00004 */
    { STEP(c,entry+0x0U,28);
    uint32_t t1=0x40020010U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F6B4: movew %d0,0xc00000 */
    { STEP(c,entry+0xAU,16);
    uint32_t t1=(c->d[0]&0xFFFFU);
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F6BA: rts  */
    { STEP(c,entry+0x10U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_01F6FE(ZTCpu *c,uint32_t entry) {
    goto L_01F6FE;
L_01F6FE: /* asll #1,%d0 */
    { STEP(c,entry+0x0U,8);
    uint32_t t1=SHIFT_ASL(c,c->d[0],1U,4);
    c->d[0]=(uint32_t)(t1);
    }
    /* 01F700: asll #1,%d2 */
    { STEP(c,entry+0x2U,8);
    uint32_t t1=SHIFT_ASL(c,c->d[2],1U,4);
    c->d[2]=(uint32_t)(t1);
    }
    /* 01F702: muluw %d1,%d2 */
    { STEP(c,entry+0x4U,54);
    uint32_t t1=(c->d[1]&0xFFFFU);
    MULU(c,&c->d[2],t1,entry+0x4U); if(c->fault) return;
    }
    /* 01F704: addl %d0,%d2 */
    { STEP(c,entry+0x6U,8);
    uint32_t t1=c->d[0];
    uint32_t t2=c->d[2];
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    c->d[2]=(uint32_t)(t3);
    }
    /* 01F706: moveal %d2,%a1 */
    { STEP(c,entry+0x8U,4);
    uint32_t t1=c->d[2];
    c->a[1]=(uint32_t)(t1);
    }
    /* 01F708: rts  */
    { STEP(c,entry+0xAU,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_01F70A(ZTCpu *c,uint32_t entry) {
    goto L_01F70A;
L_01F70A: /* subqw #1,%d0 */
    { STEP(c,entry+0x0U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 01F70C: subqw #1,%d1 */
    { STEP(c,entry+0x2U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 01F70E: asll #1,%d2 */
    { STEP(c,entry+0x4U,8);
    uint32_t t1=SHIFT_ASL(c,c->d[2],1U,4);
    c->d[2]=(uint32_t)(t1);
    }
L_01F710: /* movel %a1,%d4 */
    { STEP(c,entry+0x6U,4);
    uint32_t t1=c->a[1];
    c->d[4]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F712: lsll #2,%d4 */
    { STEP(c,entry+0x8U,8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],2U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 01F714: lsrw #2,%d4 */
    { STEP(c,entry+0xAU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[4]&0xFFFFU),2U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01F716: swap %d4 */
    { STEP(c,entry+0xCU,4);
    c->d[4]=(c->d[4]>>16)|(c->d[4]<<16); FLAGS_NZ(c,c->d[4],4); c->v=0; c->cf=0;
    }
    /* 01F718: bset #30,%d4 */
    { STEP(c,entry+0xEU,10);
    {unsigned b=(0x1EU&31U); c->z=((c->d[4]>>b)&1U)==0;
    c->d[4]|=1U<<b;
    }
    }
    /* 01F71C: andil #2147418115,%d4 */
    { STEP(c,entry+0x12U,16);
    uint32_t t1=0x7FFF0003U;
    uint32_t t2=c->d[4];
    uint32_t t3=t2&t1;
    c->d[4]=(uint32_t)(t3);
    FLAGS_NZ(c,t3,4); c->v=0; c->cf=0;
    }
    /* 01F722: movel %d4,0xc00004 */
    { STEP(c,entry+0x18U,20);
    uint32_t t1=c->d[4];
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 01F728: addal %d2,%a1 */
    { STEP(c,entry+0x1EU,8);
    uint32_t t1=c->d[2];
    c->a[1]+=t1;
    }
    /* 01F72A: movel %d0,%d5 */
    { STEP(c,entry+0x20U,4);
    uint32_t t1=c->d[0];
    c->d[5]=(uint32_t)(t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
L_01F72C: /* movew %a0@+,%d4 */
    { STEP(c,entry+0x22U,8);
    uint32_t t1=c->a[0];
    uint32_t t2=RD16(c,t1);
    c->a[0]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 01F72E: addw %d3,%d4 */
    { STEP(c,entry+0x24U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 01F730: movew %d4,0xc00000 */
    { STEP(c,entry+0x26U,16);
    uint32_t t1=(c->d[4]&0xFFFFU);
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F736: dbf %d5,0x1f72c */
    { STEP(c,entry+0x2CU,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[5]-1); c->d[5]=(c->d[5]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F72C; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F73A: dbf %d1,0x1f710 */
    { STEP(c,entry+0x30U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[1]-1); c->d[1]=(c->d[1]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F710; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F73E: rts  */
    { STEP(c,entry+0x34U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_01F750(ZTCpu *c,uint32_t entry) {
    goto L_01F750;
L_01F750: /* subqw #1,%d1 */
    { STEP(c,entry+0x0U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_01F752: /* movew %d0,0xc00000 */
    { STEP(c,entry+0x2U,16);
    uint32_t t1=(c->d[0]&0xFFFFU);
    WR16(c,0xC00000U,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F758: dbf %d1,0x1f752 */
    { STEP(c,entry+0x8U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[1]-1); c->d[1]=(c->d[1]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F752; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F75C: rts  */
    { STEP(c,entry+0xCU,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_01F84E(ZTCpu *c,uint32_t entry) {
    goto L_01F84E;
L_01F84E: /* movew %d0,%sp@- */
    { STEP(c,entry+0x0U,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->a[7]-=2;
    uint32_t t2=c->a[7];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01F850: movew #7,%d0 */
    { STEP(c,entry+0x2U,8);
    uint32_t t1=0x7U;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_01F854: /* movel %a0@+,%a1@+ */
    { STEP(c,entry+0x6U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    uint32_t t3=c->a[1];
    WR32(c,t3,t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    c->a[1]+=4;
    }
    /* 01F856: dbf %d0,0x1f854 */
    { STEP(c,entry+0x8U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[0]-1); c->d[0]=(c->d[0]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01F854; c->cycles+=4; } else c->cycles+=2;
    }
    /* 01F85A: movew %sp@+,%d0 */
    { STEP(c,entry+0xCU,8);
    uint32_t t1=c->a[7];
    uint32_t t2=RD16(c,t1);
    c->a[7]+=2;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 01F85C: rts  */
    { STEP(c,entry+0xEU,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_058660(ZTCpu *c,uint32_t entry) {
    goto L_058660;
L_058660: /* movemw %d1-%d2,%sp@- */
    { STEP(c,entry+0x0U,8);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->a[7]-=2; WR16(c,c->a[7],(c->d[2]&0xFFFFU));
    c->a[7]-=2; WR16(c,c->a[7],(c->d[1]&0xFFFFU));
    }
    /* 058664: andiw #255,%d1 */
    { STEP(c,entry+0x4U,8);
    uint32_t t1=0xFFU;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 058668: movew %d1,%d2 */
    { STEP(c,entry+0x8U,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 05866A: andiw #7,%d2 */
    { STEP(c,entry+0xAU,8);
    uint32_t t1=0x7U;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 05866E: asrw #3,%d1 */
    { STEP(c,entry+0xEU,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[1]&0xFFFFU),3U,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 058670: btst #0,%d0 */
    { STEP(c,entry+0x10U,10);
    {unsigned b=(0x0U&31U); c->z=((c->d[0]>>b)&1U)==0;
    }
    }
    /* 058674: beqs 0x5867c */
    { STEP(c,entry+0x14U,10);
    if(CC_EQ(c)) goto L_05867C;
    c->cycles+=-2; /* branch not taken */
    }
    /* 058676: bset %d2,%a1@(0,%d1:w) */
    { STEP(c,entry+0x16U,18);
    {unsigned b=(c->d[2]&7U); uint32_t ad=(c->a[1]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[1]); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    WR8(c,ad,v|(1U<<b));
    }
    }
    /* 05867A: bras 0x58680 */
    { STEP(c,entry+0x1AU,10);
    goto L_058680;
    }
L_05867C: /* bclr %d2,%a1@(0,%d1:w) */
    { STEP(c,entry+0x1CU,18);
    {unsigned b=(c->d[2]&7U); uint32_t ad=(c->a[1]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[1]); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    WR8(c,ad,v&~(1U<<b));
    }
    }
L_058680: /* movemw %sp@+,%d1-%d2 */
    { STEP(c,entry+0x20U,12);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->d[1]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    c->d[2]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    }
    /* 058684: addqw #1,%d1 */
    { STEP(c,entry+0x24U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 058686: rorw #1,%d0 */
    { STEP(c,entry+0x26U,6);
    uint32_t t1=SHIFT_ROR(c,(c->d[0]&0xFFFFU),1U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 058688: rts  */
    { STEP(c,entry+0x28U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_05868A(ZTCpu *c,uint32_t entry) {
    goto L_05868A;
L_05868A: /* rorw #1,%d0 */
    { STEP(c,entry+0x0U,6);
    uint32_t t1=SHIFT_ROR(c,(c->d[0]&0xFFFFU),1U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 05868C: movemw %d1-%d2,%sp@- */
    { STEP(c,entry+0x2U,8);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->a[7]-=2; WR16(c,c->a[7],(c->d[2]&0xFFFFU));
    c->a[7]-=2; WR16(c,c->a[7],(c->d[1]&0xFFFFU));
    }
    /* 058690: andiw #255,%d2 */
    { STEP(c,entry+0x6U,8);
    uint32_t t1=0xFFU;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 058694: movew %d2,%d1 */
    { STEP(c,entry+0xAU,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 058696: andiw #7,%d1 */
    { STEP(c,entry+0xCU,8);
    uint32_t t1=0x7U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 05869A: asrw #3,%d2 */
    { STEP(c,entry+0x10U,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[2]&0xFFFFU),3U,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 05869C: btst %d1,%a2@(0,%d2:w) */
    { STEP(c,entry+0x12U,14);
    {unsigned b=(c->d[1]&7U); uint32_t ad=(c->a[2]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[2]); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    }
    }
    /* 0586A0: beqs 0x586a8 */
    { STEP(c,entry+0x16U,10);
    if(CC_EQ(c)) goto L_0586A8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 0586A2: bset #0,%d0 */
    { STEP(c,entry+0x18U,10);
    {unsigned b=(0x0U&31U); c->z=((c->d[0]>>b)&1U)==0;
    c->d[0]|=1U<<b;
    }
    }
    /* 0586A6: bras 0x586ac */
    { STEP(c,entry+0x1CU,10);
    goto L_0586AC;
    }
L_0586A8: /* bclr #0,%d0 */
    { STEP(c,entry+0x1EU,12);
    {unsigned b=(0x0U&31U); c->z=((c->d[0]>>b)&1U)==0;
    c->d[0]&=~(1U<<b);
    }
    }
L_0586AC: /* movemw %sp@+,%d1-%d2 */
    { STEP(c,entry+0x22U,12);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->d[1]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    c->d[2]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    }
    /* 0586B0: addqw #1,%d2 */
    { STEP(c,entry+0x26U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 0586B2: rts  */
    { STEP(c,entry+0x28U,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_0586DC(ZTCpu *c,uint32_t entry) {
    goto L_0586DC;
L_0586DC: /* moveb %a1@,%d0 */
    { STEP(c,entry+0x0U,8);
    uint32_t t1=RD8(c,c->a[1]);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0586DE: eorb %d3,%d0 */
    { STEP(c,entry+0x2U,4);
    uint32_t t1=(c->d[3]&0xFFU);
    uint32_t t2=(c->d[0]&0xFFU);
    uint32_t t3=t2^t1;
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t3)&0xFFU);
    FLAGS_NZ(c,t3,1); c->v=0; c->cf=0;
    }
    /* 0586E0: rorl #7,%d3 */
    { STEP(c,entry+0x4U,8);
    uint32_t t1=SHIFT_ROR(c,c->d[3],7U,4);
    c->d[3]=(uint32_t)(t1);
    }
    /* 0586E2: swap %d3 */
    { STEP(c,entry+0x6U,4);
    c->d[3]=(c->d[3]>>16)|(c->d[3]<<16); FLAGS_NZ(c,c->d[3],4); c->v=0; c->cf=0;
    }
    /* 0586E4: moveb %d0,%a1@+ */
    { STEP(c,entry+0x8U,8);
    uint32_t t1=(c->d[0]&0xFFU);
    uint32_t t2=c->a[1];
    WR8(c,t2,t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    c->a[1]+=1;
    }
    /* 0586E6: rts  */
    { STEP(c,entry+0xAU,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_058714(ZTCpu *c,uint32_t entry) {
    goto L_058714;
L_058714: /* moveb %a2@,%d0 */
    { STEP(c,entry+0x0U,8);
    uint32_t t1=RD8(c,c->a[2]);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 058716: eorb %d3,%d0 */
    { STEP(c,entry+0x2U,4);
    uint32_t t1=(c->d[3]&0xFFU);
    uint32_t t2=(c->d[0]&0xFFU);
    uint32_t t3=t2^t1;
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t3)&0xFFU);
    FLAGS_NZ(c,t3,1); c->v=0; c->cf=0;
    }
    /* 058718: rorl #7,%d3 */
    { STEP(c,entry+0x4U,8);
    uint32_t t1=SHIFT_ROR(c,c->d[3],7U,4);
    c->d[3]=(uint32_t)(t1);
    }
    /* 05871A: swap %d3 */
    { STEP(c,entry+0x6U,4);
    c->d[3]=(c->d[3]>>16)|(c->d[3]<<16); FLAGS_NZ(c,c->d[3],4); c->v=0; c->cf=0;
    }
    /* 05871C: moveb %d0,%a2@+ */
    { STEP(c,entry+0x8U,8);
    uint32_t t1=(c->d[0]&0xFFU);
    uint32_t t2=c->a[2];
    WR8(c,t2,t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    c->a[2]+=1;
    }
    /* 05871E: rts  */
    { STEP(c,entry+0xAU,16);
    c->a[7]+=4; return;
    }
}

static inline void zt_shared_0C5CF0(ZTCpu *c,uint32_t entry) {
    goto L_0C5CF0;
L_0C5CF0: /* moveb %d0,%a1@(0,%d1:w) */
    { STEP(c,entry+0x0U,14);
    uint32_t t1=(c->d[0]&0xFFU);
    WR8(c,(c->a[1]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[1]),t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0C5CF4: addqb #1,%d1 */
    { STEP(c,entry+0x4U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[1]&0xFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,1);
    c->d[1]=(c->d[1]&0xFFFFFF00U)|((t3)&0xFFU);
    }
    /* 0C5CF6: andib #63,%d1 */
    { STEP(c,entry+0x6U,8);
    uint32_t t1=0x3FU;
    uint32_t t2=(c->d[1]&0xFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFFFF00U)|((t3)&0xFFU);
    FLAGS_NZ(c,t3,1); c->v=0; c->cf=0;
    }
    /* 0C5CFA: moveb %d1,%a0@ */
    { STEP(c,entry+0xAU,8);
    uint32_t t1=(c->d[1]&0xFFU);
    WR8(c,c->a[0],t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0C5CFC: rts  */
    { STEP(c,entry+0xCU,16);
    c->a[7]+=4; return;
    }
}
static inline void zt_shared_00C010(ZTCpu *c,uint32_t entry) {
    goto L_00C010;
L_00C010: /* addaw %d3,%a1 */
    { STEP(c,entry+0x0U,8);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00C012: rts  */
    { STEP(c,entry+0x2U,16);
    c->a[7]+=4; return;
    }
}
#endif
