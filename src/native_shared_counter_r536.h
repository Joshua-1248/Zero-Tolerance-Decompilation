#ifndef ZT_NATIVE_SHARED_COUNTER_R536_H
#define ZT_NATIVE_SHARED_COUNTER_R536_H
#include "native_m68k_rt_r158.h"
/* Original enemy/object count, shared by both cartridge layouts. Caller
 * retains the original MOVEM and zero-count/HUD dispatch. */
static inline void zt_shared_floor_count(ZTCpu *c,uint32_t pc,int floor_off,int actor_count_off,int actor_head_off,int actor_floor_off,int map_off,int property_off){
    /* 057E18: movew %fp@(floor_off),%d5 */
    { STEP(c,pc+0x0U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(floor_off)));
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 057E1C: clrw %d6 */
    { STEP(c,pc+0x4U,4);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 057E1E: movew %fp@(actor_count_off),%d7 */
    { STEP(c,pc+0x6U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(actor_count_off)));
    c->d[7]=(c->d[7]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 057E22: beqs 0x57e4e */
    { STEP(c,pc+0xAU,10);
    if(CC_EQ(c)) goto L_057E4E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 057E24: subqw #1,%d7 */
    { STEP(c,pc+0xCU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[7]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[7]=(c->d[7]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 057E26: moveal %fp@(actor_head_off),%a0 */
    { STEP(c,pc+0xEU,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(actor_head_off)));
    c->a[0]=(uint32_t)(t1);
    }
L_057E2A: /* cmpb %a0@(50),%d5 */
    { STEP(c,pc+0x12U,12);
    uint32_t t1=RD8(c,(c->a[0]+(uint32_t)actor_floor_off));
    uint32_t t2=(c->d[5]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 057E2E: bnes 0x57e40 */
    { STEP(c,pc+0x16U,10);
    if(CC_NE(c)) goto L_057E40;
    c->cycles+=-2; /* branch not taken */
    }
    /* 057E30: movew %a0@(4),%d0 */
    { STEP(c,pc+0x18U,12);
    uint32_t t1=RD16(c,(c->a[0]+(uint32_t)(4)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 057E34: andiw #20,%d0 */
    { STEP(c,pc+0x1CU,8);
    uint32_t t1=0x14U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 057E38: cmpiw #20,%d0 */
    { STEP(c,pc+0x20U,8);
    uint32_t t1=0x14U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 057E3C: bnes 0x57e40 */
    { STEP(c,pc+0x24U,10);
    if(CC_NE(c)) goto L_057E40;
    c->cycles+=-2; /* branch not taken */
    }
    /* 057E3E: addqw #1,%d6 */
    { STEP(c,pc+0x26U,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_057E40: /* moveal %a0@,%a0 */
    { STEP(c,pc+0x28U,12);
    uint32_t t1=RD32(c,c->a[0]);
    c->a[0]=(uint32_t)(t1);
    }
    /* 057E42: cmpal #0,%a0 */
    { STEP(c,pc+0x2AU,14);
    uint32_t t1=0x0U;
    (void)SUB_FLAGS(c,c->a[0],t1,4,0);
    }
    /* 057E48: beqs 0x57e4e */
    { STEP(c,pc+0x30U,10);
    if(CC_EQ(c)) goto L_057E4E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 057E4A: dbf %d7,0x57e2a */
    { STEP(c,pc+0x32U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[7]-1); c->d[7]=(c->d[7]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_057E2A; c->cycles+=4; } else c->cycles+=2;
    }
L_057E4E: /* movew %fp@(floor_off),%d0 */
    { STEP(c,pc+0x36U,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(floor_off)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 057E52: lslw #8,%d0 */
    { STEP(c,pc+0x3AU,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[0]&0xFFFFU),8U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 057E54: lslw #2,%d0 */
    { STEP(c,pc+0x3CU,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[0]&0xFFFFU),2U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 057E56: lea %fp@(map_off),%a0 */
    { STEP(c,pc+0x3EU,8);
    c->a[0]=(uint32_t)((c->a[6]+(uint32_t)(map_off)));
    }
    /* 057E5A: addaw %d0,%a0 */
    { STEP(c,pc+0x42U,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 057E5C: lea %fp@(property_off),%a1 */
    { STEP(c,pc+0x44U,8);
    c->a[1]=(uint32_t)((c->a[6]+(uint32_t)(property_off)));
    }
    /* 057E60: movew #1023,%d7 */
    { STEP(c,pc+0x48U,8);
    uint32_t t1=0x3FFU;
    c->d[7]=(c->d[7]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 057E64: clrw %d0 */
    { STEP(c,pc+0x4CU,4);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
L_057E66: /* moveb %a0@+,%d0 */
    { STEP(c,pc+0x4EU,8);
    uint32_t t1=c->a[0];
    uint32_t t2=RD8(c,t1);
    c->a[0]+=1;
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t2)&0xFFU);
    FLAGS_NZ(c,t2,1); c->v=0; c->cf=0;
    }
    /* 057E68: moveb %a1@(0,%d0:w),%d0 */
    { STEP(c,pc+0x50U,14);
    uint32_t t1=RD8(c,(c->a[1]+(uint32_t)(0)+(uint32_t)(int32_t)(int16_t)c->d[0]));
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 057E6C: cmpib #41,%d0 */
    { STEP(c,pc+0x54U,8);
    uint32_t t1=0x29U;
    uint32_t t2=(c->d[0]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 057E70: bcss 0x57e86 */
    { STEP(c,pc+0x58U,10);
    if(CC_CS(c)) goto L_057E86;
    c->cycles+=-2; /* branch not taken */
    }
    /* 057E72: cmpib #107,%d0 */
    { STEP(c,pc+0x5AU,8);
    uint32_t t1=0x6BU;
    uint32_t t2=(c->d[0]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 057E76: bhis 0x57e86 */
    { STEP(c,pc+0x5EU,10);
    if(CC_HI(c)) goto L_057E86;
    c->cycles+=-2; /* branch not taken */
    }
    /* 057E78: cmpib #43,%d0 */
    { STEP(c,pc+0x60U,8);
    uint32_t t1=0x2BU;
    uint32_t t2=(c->d[0]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 057E7C: blss 0x57e84 */
    { STEP(c,pc+0x64U,10);
    if(CC_LS(c)) goto L_057E84;
    c->cycles+=-2; /* branch not taken */
    }
    /* 057E7E: cmpib #101,%d0 */
    { STEP(c,pc+0x66U,8);
    uint32_t t1=0x65U;
    uint32_t t2=(c->d[0]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 057E82: bcss 0x57e86 */
    { STEP(c,pc+0x6AU,10);
    if(CC_CS(c)) goto L_057E86;
    c->cycles+=-2; /* branch not taken */
    }
L_057E84: /* addqw #1,%d6 */
    { STEP(c,pc+0x6CU,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_057E86: /* dbf %d7,0x57e66 */
    { STEP(c,pc+0x6EU,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[7]-1); c->d[7]=(c->d[7]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_057E66; c->cycles+=4; } else c->cycles+=2;
    }
    /* 057E8A: cmpiw #99,%d6 */
    { STEP(c,pc+0x72U,8);
    uint32_t t1=0x63U;
    uint32_t t2=(c->d[6]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 057E8E: blss 0x57e94 */
    { STEP(c,pc+0x76U,10);
    if(CC_LS(c)) goto L_057E94;
    c->cycles+=-2; /* branch not taken */
    }
    /* 057E90: movew #99,%d6 */
    { STEP(c,pc+0x78U,8);
    uint32_t t1=0x63U;
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_057E94: return;
}
#endif
