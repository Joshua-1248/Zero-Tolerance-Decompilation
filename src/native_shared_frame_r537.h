#ifndef ZT_NATIVE_SHARED_FRAME_R537_H
#define ZT_NATIVE_SHARED_FRAME_R537_H
#include "native_m68k_rt_r158.h"
/* Common original six-instruction vertical scroll arithmetic. VDP command
 * selection remains with the caller: retail uses VSRAM, July BZT writes
 * into the address left by its VBlank handler. */
static inline void zt_shared_frame_scroll(ZTCpu*c,uint32_t pc,int base_off,int height_off){
    /* 0015F8: movew %fp@(base_off),%d2 */
    { STEP(c,pc+0x0U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(base_off)));
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 0015FC: lslw #2,%d2 */
    { STEP(c,pc+0x4U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[2]&0xFFFFU),2U,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 0015FE: movew %fp@(height_off),%d0 */
    { STEP(c,pc+0x6U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(height_off)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 001602: asrw #5,%d0 */
    { STEP(c,pc+0xAU,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),5U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 001604: addw %d0,%d2 */
    { STEP(c,pc+0xCU,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 001606: subiw #32,%d2 */
    { STEP(c,pc+0xEU,8);
    uint32_t t1=0x20U;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }

}
static inline void zt_shared_frame_sprite_reset(ZTCpu*c,uint32_t pc){
    /* 001634: movew #1,%fp@(-32702) */
    { STEP(c,pc+0x0U,16);
    uint32_t t1=0x1U;
    WR16(c,(c->a[6]+(uint32_t)(-32702)),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00163A: lea %fp@(-32700),%a0 */
    { STEP(c,pc+0x6U,8);
    c->a[0]=(uint32_t)((c->a[6]+(uint32_t)(-32700)));
    }
    /* 00163E: movel %a0,%fp@(-32706) */
    { STEP(c,pc+0xAU,16);
    uint32_t t1=c->a[0];
    WR32(c,(c->a[6]+(uint32_t)(-32706)),t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }

}
static inline void zt_shared_frame_tick_prefix(ZTCpu*c,uint32_t pc,int tick_off,int list_off,int table_off){
    /* addqw #1,%fp@(tick_off) */
    { STEP(c,pc+0x0U,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(tick_off)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(tick_off)),t3);
    }
    /* 0023C6: movew %fp@(tick_off),%d0 */
    { STEP(c,pc+0x4U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(tick_off)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 0023CA: lea %fp@(list_off),%a0 */
    { STEP(c,pc+0x8U,8);
    c->a[0]=(uint32_t)((c->a[6]+(uint32_t)(list_off)));
    }
    /* 0023CE: lea %fp@(table_off),%a1 */
    { STEP(c,pc+0xCU,8);
    c->a[1]=(uint32_t)((c->a[6]+(uint32_t)(table_off)));
    }
    /* 0023D2: movew %a0@,%d3 */
    { STEP(c,pc+0x10U,8);
    uint32_t t1=RD16(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }

}
/* Original animated-tile record loop, byte-identical between the games.
 * Entry offsets preserve the original retail generated split entry points.
 * BZT has an additional call at the terminal branch, so returns to its adapter
 * without consuming a synthetic guest stack. */
static inline void zt_shared_frame_anim_loop(ZTCpu*c,uint32_t pc,unsigned entry,int retail_return){
 switch(entry){case 0:goto L_0023D2;case 6:goto L_0023D8;case 30:goto L_0023F0;case 32:goto L_0023F2;case 42:goto L_0023FC;case 46:goto L_002400;default:FAULT(c,pc,entry);return;}
L_0023D8: /* subqb #1,%a0@(2) */
    { STEP(c,pc+0x6U,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD8(c,(c->a[0]+(uint32_t)(2)));
    uint32_t t3=SUB_FLAGS(c,t2,t1,1,1);
    WR8(c,(c->a[0]+(uint32_t)(2)),t3);
    }
    /* 0023DC: bnew 0x23fc */
    { STEP(c,pc+0xAU,10);
    if(CC_NE(c)) goto L_0023FC;
    c->cycles+=2; /* branch not taken */
    }
    /* 0023E0: moveb %a0@(3),%a0@(2) */
    { STEP(c,pc+0xEU,20);
    uint32_t t1=RD8(c,(c->a[0]+(uint32_t)(3)));
    WR8(c,(c->a[0]+(uint32_t)(2)),t1);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 0023E6: movew %a0@(4),%d0 */
    { STEP(c,pc+0x14U,12);
    uint32_t t1=RD16(c,(c->a[0]+(uint32_t)(4)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 0023EA: lea %a0@(0,%d0:w),%a2 */
    { STEP(c,pc+0x18U,12);
    c->a[2]=(uint32_t)((c->a[0]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[0]));
    }
    /* 0023EE: movew %a2@+,%d0 */
    { STEP(c,pc+0x1CU,8);
    uint32_t t1=c->a[2];
    uint32_t t2=RD16(c,t1);
    c->a[2]+=2;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    goto L_0023F0; /* flow continues into original entry 0023F0 */

L_0023F0: /* bmis 0x23f8 */
    { STEP(c,pc+0x1EU,10);
    if(CC_MI(c)) goto L_0023F8;
    c->cycles+=-2; /* branch not taken */
    }
    goto L_0023F2; /* flow continues into original entry 0023F2 */
L_0023F8: /* movew %a2@+,%a0@(4) */
    { STEP(c,pc+0x26U,16);
    uint32_t t1=c->a[2];
    uint32_t t2=RD16(c,t1);
    c->a[2]+=2;
    WR16(c,(c->a[0]+(uint32_t)(4)),t2);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    goto L_0023FC; /* flow continues into original entry 0023FC */
L_0023EE: /* movew %a2@+,%d0 */
    { STEP(c,pc+0x1CU,8);
    uint32_t t1=c->a[2];
    uint32_t t2=RD16(c,t1);
    c->a[2]+=2;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    goto L_0023F0; /* flow continues into original entry 0023F0 */
L_0023F2: /* movew %a2@+,%a1@(0,%d0:w) */
    { STEP(c,pc+0x20U,18);
    uint32_t t1=c->a[2];
    uint32_t t2=RD16(c,t1);
    c->a[2]+=2;
    WR16(c,(c->a[1]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[0]),t2);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 0023F6: bras 0x23ee */
    { STEP(c,pc+0x24U,10);
    goto L_0023EE;
    }
L_0023FC: /* lea %a0@(0,%d3:w),%a0 */
    { STEP(c,pc+0x2AU,12);
    c->a[0]=(uint32_t)((c->a[0]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[3]));
    }
    goto L_002400; /* flow continues into original entry 002400 */
L_0023D2: /* movew %a0@,%d3 */
    { STEP(c,pc+0x0U,8);
    uint32_t t1=RD16(c,c->a[0]);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 0023D4: beqw 0x2402 */
    { STEP(c,pc+0x2U,10);
    if(CC_EQ(c)) goto L_002402;
    c->cycles+=2; /* branch not taken */
    }
    goto L_0023D8; /* flow continues into original entry 0023D8 */
L_002400: /* bras 0x23d2 */
    { STEP(c,pc+0x2EU,10);
    goto L_0023D2;
    }
L_002402: /* retail RTS; July BZT adds a call here */
    if(!retail_return) return;
    { STEP(c,pc+0x30U,16);
    c->a[7]+=4; return;
    }
}
#endif
