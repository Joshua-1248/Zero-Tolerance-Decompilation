#ifndef ZT_NATIVE_SHARED_VIDEO_TRANSFER_R535_H
#define ZT_NATIVE_SHARED_VIDEO_TRANSFER_R535_H
#include "native_m68k_rt_r158.h"
/* Exact original 32-byte CRAM clear and two-VBlank request. */
static inline void zt_video_clear_request(ZTCpu*c,uint32_t pc){
 STEP(c,pc,28);WR32(c,0xc00004u,0xc0000000u);FLAGS_NZ(c,0xc0000000u,4);c->v=c->cf=0;
 STEP(c,pc+10,4);c->d[0]=31;FLAGS_NZ(c,31,4);c->v=c->cf=0;
 do {STEP(c,pc+12,28);WR32(c,0xc00000u,0);FLAGS_NZ(c,0,4);c->v=c->cf=0;
  STEP(c,pc+22,12);uint16_t w=(uint16_t)(c->d[0]-1);c->d[0]=(c->d[0]&0xffff0000u)|w;if(w==0xffffu){c->cycles+=4;break;}
 }while(1);
 STEP(c,pc+26,16);WR16(c,c->a[6]-32766u,2);FLAGS_NZ(c,2,2);c->v=c->cf=0;
}
/* Shared body of the exact scroll-clear leaf; stack/SR wrapper belongs to
 * the original caller. The cold adapter does not invent guest stack data. */
static inline void zt_video_clear_scroll(ZTCpu*c,uint32_t pc){
 STEP(c,pc,28);WR32(c,0xc00004u,0x78000002u);FLAGS_NZ(c,0x78000002u,4);c->v=c->cf=0;
 for(unsigned i=0;i<2;i++){STEP(c,pc+10+10*i,28);WR32(c,0xc00000u,0);FLAGS_NZ(c,0,4);c->v=c->cf=0;}
}
/* Original seven MOVE.W immediate-to-control-port commands. Half raster
 * address and cartridge source differ; split entries preserve retail CFG. */
static inline void zt_video_raster_dma_commands(ZTCpu*c,uint32_t pc,uint32_t source,unsigned half,unsigned first,unsigned end){
 const uint16_t words[]={0x9300u,0x940au,(uint16_t)(0x9500u|((source>>1)&255u)),(uint16_t)(0x9600u|((source>>9)&255u)),(uint16_t)(0x9700u|((source>>17)&127u)),(uint16_t)(half?0x5420u:0x4020u),0x0080u};
 for(unsigned i=first;i<end;i++){STEP(c,pc+4*i,12);WR16(c,c->a[0],words[i]);FLAGS_NZ(c,words[i],2);c->v=c->cf=0;}
}
/* Original request/status/release body, after bus grant. */
static inline void zt_video_dma_request_status(ZTCpu*c,uint32_t pc){
 STEP(c,pc,20);WR8(c,0xa01b20u,1);FLAGS_NZ(c,1,1);c->v=c->cf=0;
 STEP(c,pc+8,16);uint32_t v=RD8(c,0xa01b21u);c->d[0]=(c->d[0]&0xffffff00u)|v;FLAGS_NZ(c,v,1);c->v=c->cf=0;
 STEP(c,pc+14,20);WR16(c,0xa11100u,0);FLAGS_NZ(c,0,2);c->v=c->cf=0;
}
/* Exact original gameplay palette-step body, parameterized by cartridge. */
static inline void zt_video_palette_step(ZTCpu *c,uint32_t pc,int delta) {
    goto L_01CC04;
L_01CC04: /* clrw %d0 */
    { STEP(c,pc+0x0U,4);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((0U)&0xFFFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 01CC06: bchg #1,%fp@(-30723) */
    { STEP(c,pc+0x2U,20);
    {unsigned b=(0x1U&7U); uint32_t ad=(c->a[6]+(uint32_t)(-30723+delta)); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    WR8(c,ad,v^(1U<<b));
    }
    }
    /* 01CC0C: bnew 0x1ccd6 */
    { STEP(c,pc+0x8U,10);
    if(CC_NE(c)) goto L_01CCD6;
    c->cycles+=2; /* branch not taken */
    }
    /* 01CC10: cmpiw #20,%fp@(-30730) */
    { STEP(c,pc+0xCU,16);
    uint32_t t1=0x14U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-30730+delta)));
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 01CC16: beqw 0x1ccd6 */
    { STEP(c,pc+0x12U,10);
    if(CC_EQ(c)) goto L_01CCD6;
    c->cycles+=2; /* branch not taken */
    }
    /* 01CC1A: lea %fp@(-30986),%a0 */
    { STEP(c,pc+0x16U,8);
    c->a[0]=(uint32_t)((c->a[6]+(uint32_t)(-30986+delta)));
    }
    /* 01CC1E: moveal %fp@(-30728),%a1 */
    { STEP(c,pc+0x1AU,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-30728+delta)));
    c->a[1]=(uint32_t)(t1);
    }
    /* 01CC22: addqb #1,%fp@(-30724) */
    { STEP(c,pc+0x1EU,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD8(c,(c->a[6]+(uint32_t)(-30724+delta)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,1);
    WR8(c,(c->a[6]+(uint32_t)(-30724+delta)),t3);
    }
    /* 01CC26: cmpib #3,%fp@(-30724) */
    { STEP(c,pc+0x22U,16);
    uint32_t t1=0x3U;
    uint32_t t2=RD8(c,(c->a[6]+(uint32_t)(-30724+delta)));
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 01CC2C: bnes 0x1cc32 */
    { STEP(c,pc+0x28U,10);
    if(CC_NE(c)) goto L_01CC32;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC2E: clrb %fp@(-30724) */
    { STEP(c,pc+0x2AU,16);
    WR8(c,(c->a[6]+(uint32_t)(-30724+delta)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
L_01CC32: /* movew %a1@,%d1 */
    { STEP(c,pc+0x2EU,8);
    uint32_t t1=RD16(c,c->a[1]);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC34: movew %a0@,%d2 */
    { STEP(c,pc+0x30U,8);
    uint32_t t1=RD16(c,c->a[0]);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC36: movew %d2,%d3 */
    { STEP(c,pc+0x32U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC38: cmpib #1,%fp@(-30724) */
    { STEP(c,pc+0x34U,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD8(c,(c->a[6]+(uint32_t)(-30724+delta)));
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 01CC3E: beqs 0x1cc64 */
    { STEP(c,pc+0x3AU,10);
    if(CC_EQ(c)) goto L_01CC64;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC40: cmpib #2,%fp@(-30724) */
    { STEP(c,pc+0x3CU,16);
    uint32_t t1=0x2U;
    uint32_t t2=RD8(c,(c->a[6]+(uint32_t)(-30724+delta)));
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    /* 01CC46: beqs 0x1cc84 */
    { STEP(c,pc+0x42U,10);
    if(CC_EQ(c)) goto L_01CC84;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC48: andiw #14,%d1 */
    { STEP(c,pc+0x44U,8);
    uint32_t t1=0xEU;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CC4C: andiw #14,%d3 */
    { STEP(c,pc+0x48U,8);
    uint32_t t1=0xEU;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CC50: cmpw %d1,%d3 */
    { STEP(c,pc+0x4CU,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=(c->d[3]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 01CC52: beqs 0x1cc60 */
    { STEP(c,pc+0x4EU,10);
    if(CC_EQ(c)) goto L_01CC60;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC54: st %d0 */
    { STEP(c,pc+0x50U,6);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((((1)?0xFFU:0U))&0xFFU);
    }
    /* 01CC56: bgts 0x1cc5e */
    { STEP(c,pc+0x52U,10);
    if(CC_GT(c)) goto L_01CC5E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC58: addqw #2,%d3 */
    { STEP(c,pc+0x54U,4);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 01CC5A: movew %d3,%d6 */
    { STEP(c,pc+0x56U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC5C: bras 0x1cca4 */
    { STEP(c,pc+0x58U,10);
    goto L_01CCA4;
    }
L_01CC5E: /* subqw #2,%d3 */
    { STEP(c,pc+0x5AU,4);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_01CC60: /* movew %d3,%d6 */
    { STEP(c,pc+0x5CU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC62: bras 0x1cca4 */
    { STEP(c,pc+0x5EU,10);
    goto L_01CCA4;
    }
L_01CC64: /* andiw #224,%d1 */
    { STEP(c,pc+0x60U,8);
    uint32_t t1=0xE0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CC68: andiw #224,%d3 */
    { STEP(c,pc+0x64U,8);
    uint32_t t1=0xE0U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CC6C: lsrw #4,%d1 */
    { STEP(c,pc+0x68U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[1]&0xFFFFU),4U,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01CC6E: lsrw #4,%d3 */
    { STEP(c,pc+0x6AU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),4U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01CC70: cmpw %d1,%d3 */
    { STEP(c,pc+0x6CU,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=(c->d[3]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 01CC72: beqs 0x1cc80 */
    { STEP(c,pc+0x6EU,10);
    if(CC_EQ(c)) goto L_01CC80;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC74: st %d0 */
    { STEP(c,pc+0x70U,6);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((((1)?0xFFU:0U))&0xFFU);
    }
    /* 01CC76: bgts 0x1cc7e */
    { STEP(c,pc+0x72U,10);
    if(CC_GT(c)) goto L_01CC7E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC78: addqw #2,%d3 */
    { STEP(c,pc+0x74U,4);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 01CC7A: movew %d3,%d6 */
    { STEP(c,pc+0x76U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC7C: bras 0x1ccb0 */
    { STEP(c,pc+0x78U,10);
    goto L_01CCB0;
    }
L_01CC7E: /* subqw #2,%d3 */
    { STEP(c,pc+0x7AU,4);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_01CC80: /* movew %d3,%d6 */
    { STEP(c,pc+0x7CU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC82: bras 0x1ccb0 */
    { STEP(c,pc+0x7EU,10);
    goto L_01CCB0;
    }
L_01CC84: /* andiw #3584,%d1 */
    { STEP(c,pc+0x80U,8);
    uint32_t t1=0xE00U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CC88: andiw #3584,%d3 */
    { STEP(c,pc+0x84U,8);
    uint32_t t1=0xE00U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CC8C: lsrw #8,%d1 */
    { STEP(c,pc+0x88U,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[1]&0xFFFFU),8U,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01CC8E: lsrw #8,%d3 */
    { STEP(c,pc+0x8AU,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[3]&0xFFFFU),8U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01CC90: cmpw %d1,%d3 */
    { STEP(c,pc+0x8CU,4);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=(c->d[3]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 01CC92: beqs 0x1cca0 */
    { STEP(c,pc+0x8EU,10);
    if(CC_EQ(c)) goto L_01CCA0;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC94: st %d0 */
    { STEP(c,pc+0x90U,6);
    c->d[0]=(c->d[0]&0xFFFFFF00U)|((((1)?0xFFU:0U))&0xFFU);
    }
    /* 01CC96: bgts 0x1cc9e */
    { STEP(c,pc+0x92U,10);
    if(CC_GT(c)) goto L_01CC9E;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CC98: addqw #2,%d3 */
    { STEP(c,pc+0x94U,4);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 01CC9A: movew %d3,%d6 */
    { STEP(c,pc+0x96U,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CC9C: bras 0x1ccc0 */
    { STEP(c,pc+0x98U,10);
    goto L_01CCC0;
    }
L_01CC9E: /* subqw #2,%d3 */
    { STEP(c,pc+0x9AU,4);
    uint32_t t1=0x2U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_01CCA0: /* movew %d3,%d6 */
    { STEP(c,pc+0x9CU,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCA2: bras 0x1ccc0 */
    { STEP(c,pc+0x9EU,10);
    goto L_01CCC0;
    }
L_01CCA4: /* movew %d2,%d4 */
    { STEP(c,pc+0xA0U,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCA6: andiw #3808,%d4 */
    { STEP(c,pc+0xA2U,8);
    uint32_t t1=0xEE0U;
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CCAA: orw %d6,%d4 */
    { STEP(c,pc+0xA6U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CCAC: movew %d4,%a0@ */
    { STEP(c,pc+0xA8U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    WR16(c,c->a[0],t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCAE: bras 0x1ccce */
    { STEP(c,pc+0xAAU,10);
    goto L_01CCCE;
    }
L_01CCB0: /* movew %d2,%d4 */
    { STEP(c,pc+0xACU,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCB2: andiw #3598,%d4 */
    { STEP(c,pc+0xAEU,8);
    uint32_t t1=0xE0EU;
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CCB6: movew %d6,%d5 */
    { STEP(c,pc+0xB2U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCB8: lslw #4,%d5 */
    { STEP(c,pc+0xB4U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[5]&0xFFFFU),4U,2);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01CCBA: orw %d5,%d4 */
    { STEP(c,pc+0xB6U,4);
    uint32_t t1=(c->d[5]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CCBC: movew %d4,%a0@ */
    { STEP(c,pc+0xB8U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    WR16(c,c->a[0],t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCBE: bras 0x1ccce */
    { STEP(c,pc+0xBAU,10);
    goto L_01CCCE;
    }
L_01CCC0: /* movew %d2,%d4 */
    { STEP(c,pc+0xBCU,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCC2: andiw #238,%d4 */
    { STEP(c,pc+0xBEU,8);
    uint32_t t1=0xEEU;
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CCC6: movew %d6,%d5 */
    { STEP(c,pc+0xC2U,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 01CCC8: lslw #8,%d5 */
    { STEP(c,pc+0xC4U,6);
    uint32_t t1=SHIFT_LSL(c,(c->d[5]&0xFFFFU),8U,2);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 01CCCA: orw %d5,%d4 */
    { STEP(c,pc+0xC6U,4);
    uint32_t t1=(c->d[5]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 01CCCC: movew %d4,%a0@ */
    { STEP(c,pc+0xC8U,8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    WR16(c,c->a[0],t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_01CCCE: /* addqw #2,%a0 */
    { STEP(c,pc+0xCAU,8);
    uint32_t t1=0x2U;
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 01CCD0: addqw #2,%a1 */
    { STEP(c,pc+0xCCU,8);
    uint32_t t1=0x2U;
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 01CCD2: dbf %d7,0x1cc32 */
    { STEP(c,pc+0xCEU,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[7]-1); c->d[7]=(c->d[7]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_01CC32; c->cycles+=4; } else c->cycles+=2;
    }
L_01CCD6: /* tstw %d0 */
    { STEP(c,pc+0xD2U,4);
    FLAGS_NZ(c,(c->d[0]&0xFFFFU),2); c->v=0; c->cf=0;
    }
    /* 01CCD8: bnes 0x1cce8 */
    { STEP(c,pc+0xD4U,10);
    if(CC_NE(c)) goto L_01CCE8;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CCDA: cmpiw #20,%fp@(-30730) */
    { STEP(c,pc+0xD6U,16);
    uint32_t t1=0x14U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-30730+delta)));
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 01CCE0: beqs 0x1ccec */
    { STEP(c,pc+0xDCU,10);
    if(CC_EQ(c)) goto L_01CCEC;
    c->cycles+=-2; /* branch not taken */
    }
    /* 01CCE2: addqw #1,%fp@(-30730) */
    { STEP(c,pc+0xDEU,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-30730+delta)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-30730+delta)),t3);
    }
    /* 01CCE6: rts  */
    { STEP(c,pc+0xE2U,16);
    c->a[7]+=4; return;
    }
L_01CCE8: /* clrw %fp@(-30730) */
    { STEP(c,pc+0xE4U,16);
    WR16(c,(c->a[6]+(uint32_t)(-30730+delta)),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
L_01CCEC: /* rts  */
    { STEP(c,pc+0xE8U,16);
    c->a[7]+=4; return;
    }
}

/* Original unrolled 32-longword CRAM transfer. */
static inline void zt_video_palette_upload(ZTCpu*c,uint32_t pc,int stage){
    /* 001C82: movel #-1073741824,0xc00004 */
    { STEP(c,pc+0x0U,28);
    uint32_t t1=0xC0000000U;
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
    /* 001C8C: lea %fp@(-30986),%a0 */
    { STEP(c,pc+0xAU,8);
    c->a[0]=(uint32_t)((c->a[6]+(uint32_t)stage));
    }
    /* 001C90: movew #3,%d7 */
    { STEP(c,pc+0xEU,8);
    uint32_t t1=0x3U;
    c->d[7]=(c->d[7]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_001C94: /* movel %a0@+,%a4@ */
    { STEP(c,pc+0x12U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001C96: movel %a0@+,%a4@ */
    { STEP(c,pc+0x14U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001C98: movel %a0@+,%a4@ */
    { STEP(c,pc+0x16U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001C9A: movel %a0@+,%a4@ */
    { STEP(c,pc+0x18U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001C9C: movel %a0@+,%a4@ */
    { STEP(c,pc+0x1AU,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001C9E: movel %a0@+,%a4@ */
    { STEP(c,pc+0x1CU,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001CA0: movel %a0@+,%a4@ */
    { STEP(c,pc+0x1EU,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001CA2: movel %a0@+,%a4@ */
    { STEP(c,pc+0x20U,20);
    uint32_t t1=c->a[0];
    uint32_t t2=RD32(c,t1);
    c->a[0]+=4;
    WR32(c,c->a[4],t2);
    FLAGS_NZ(c,t2,4); c->v=0; c->cf=0;
    }
    /* 001CA4: dbf %d7,0x1c94 */
    { STEP(c,pc+0x22U,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[7]-1); c->d[7]=(c->d[7]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_001C94; c->cycles+=4; } else c->cycles+=2;
    }
}
#endif
