#ifndef ZT_NATIVE_SHARED_SETUP_R523_H
#define ZT_NATIVE_SHARED_SETUP_R523_H
#include "native_m68k_rt_r158.h"
/* Retail CD70..CE09 and July D59C..D633. Same native setup, relocated FP
 * fields and cartridge-specific atlas pointer. CE00 is an original interior entry. */
static inline uint32_t zt_setup_pc_r523(uint32_t pc,int july){return pc+(july?(pc<=0xcdecu?0x82cu:0x82au):0u);}
static inline void zt_shared_span_setup_r523(ZTCpu*c,unsigned entry,int july,unsigned *next){
 if(next)*next=0;
 if(entry==0xce00u)goto L_00CE00;
 if(entry!=0xcd70u){FAULT(c,entry,0xbadu);return;}
    /* 00CD70: movew %fp@(-29080),%fp@(-29066) */
    { STEP(c,zt_setup_pc_r523(0xCD70U,july),20);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29080+(july?42:0))));
    WR16(c,(c->a[6]+(uint32_t)(-29066+(july?42:0))),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD76: movew %fp@(-29078),%d1 */
    { STEP(c,zt_setup_pc_r523(0xCD76U,july),12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29078+(july?42:0))));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD7A: extl %d1 */
    { STEP(c,zt_setup_pc_r523(0xCD7AU,july),4);
    c->d[1]=(uint32_t)(int32_t)(int16_t)(c->d[1]&0xFFFFU); FLAGS_NZ(c,c->d[1],4);
    c->v=0;c->cf=0;
    }
    /* 00CD7C: lsll #8,%d1 */
    { STEP(c,zt_setup_pc_r523(0xCD7CU,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[1],8U,4);
    c->d[1]=(uint32_t)(t1);
    }
    /* 00CD7E: movew %fp@(-29082),%d2 */
    { STEP(c,zt_setup_pc_r523(0xCD7EU,july),12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29082+(july?42:0))));
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD82: extl %d2 */
    { STEP(c,zt_setup_pc_r523(0xCD82U,july),4);
    c->d[2]=(uint32_t)(int32_t)(int16_t)(c->d[2]&0xFFFFU); FLAGS_NZ(c,c->d[2],4);
    c->v=0;c->cf=0;
    }
    /* 00CD84: lsll #8,%d2 */
    { STEP(c,zt_setup_pc_r523(0xCD84U,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[2],8U,4);
    c->d[2]=(uint32_t)(t1);
    }
    /* 00CD86: subl %d2,%d1 */
    { STEP(c,zt_setup_pc_r523(0xCD86U,july),8);
    uint32_t t1=c->d[2];
    uint32_t t2=c->d[1];
    uint32_t t3=SUB_FLAGS(c,t2,t1,4,1);
    c->d[1]=(uint32_t)(t3);
    }
    /* 00CD88: divsw %d5,%d1 */
    { STEP(c,zt_setup_pc_r523(0xCD88U,july),140);
    uint32_t t1=(c->d[5]&0xFFFFU);
    DIVS(c,&c->d[1],t1,zt_setup_pc_r523(0xCD88U,july)); if(c->fault) return;
    }
    /* 00CD8A: extl %d1 */
    { STEP(c,zt_setup_pc_r523(0xCD8AU,july),4);
    c->d[1]=(uint32_t)(int32_t)(int16_t)(c->d[1]&0xFFFFU); FLAGS_NZ(c,c->d[1],4);
    c->v=0;c->cf=0;
    }
    /* 00CD8C: movew %fp@(-29090),%d6 */
    { STEP(c,zt_setup_pc_r523(0xCD8CU,july),12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29090+(july?42:0))));
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD90: subw %fp@(-29092),%d6 */
    { STEP(c,zt_setup_pc_r523(0xCD90U,july),12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29092+(july?42:0))));
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CD94: lslw #6,%d6 */
    { STEP(c,zt_setup_pc_r523(0xCD94U,july),6);
    uint32_t t1=SHIFT_LSL(c,(c->d[6]&0xFFFFU),6U,2);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CD96: extl %d6 */
    { STEP(c,zt_setup_pc_r523(0xCD96U,july),4);
    c->d[6]=(uint32_t)(int32_t)(int16_t)(c->d[6]&0xFFFFU); FLAGS_NZ(c,c->d[6],4);
    c->v=0;c->cf=0;
    }
    /* 00CD98: divsw %d5,%d6 */
    { STEP(c,zt_setup_pc_r523(0xCD98U,july),140);
    uint32_t t1=(c->d[5]&0xFFFFU);
    DIVS(c,&c->d[6],t1,zt_setup_pc_r523(0xCD98U,july)); if(c->fault) return;
    }
    /* 00CD9A: clrw %fp@(-29088) */
    { STEP(c,zt_setup_pc_r523(0xCD9AU,july),16);
    WR16(c,(c->a[6]+(uint32_t)(-29088+(july?42:0))),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CD9E: movew %fp@(-29092),%d4 */
    { STEP(c,zt_setup_pc_r523(0xCD9EU,july),12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29092+(july?42:0))));
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CDA2: movew %d4,%fp@(-29086) */
    { STEP(c,zt_setup_pc_r523(0xCDA2U,july),12);
    uint32_t t1=(c->d[4]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29086+(july?42:0))),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CDA6: lslw #6,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDA6U,july),6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFFFU),6U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CDA8: addw %d6,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDA8U,july),4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CDAA: movew %d4,%fp@(-29092) */
    { STEP(c,zt_setup_pc_r523(0xCDAAU,july),12);
    uint32_t t1=(c->d[4]&0xFFFFU);
    WR16(c,(c->a[6]+(uint32_t)(-29092+(july?42:0))),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CDAE: cmpiw #255,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDAEU,july),8);
    uint32_t t1=0xFFU;
    uint32_t t2=(c->d[4]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00CDB2: blss 0xce0a */
    { STEP(c,zt_setup_pc_r523(0xCDB2U,july),10);
    if(CC_LS(c)) goto L_00CE0A;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CDB4: clrb %fp@(-29092) */
    { STEP(c,zt_setup_pc_r523(0xCDB4U,july),16);
    WR8(c,(c->a[6]+(uint32_t)(-29092+(july?42:0))),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CDB8: asrw #3,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDB8U,july),6);
    uint32_t t1=SHIFT_ASR(c,(c->d[4]&0xFFFFU),3U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CDBA: andiw #-32,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDBAU,july),8);
    uint32_t t1=0xFFE0U;
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00CDBE: addaw %d4,%a1 */
    { STEP(c,zt_setup_pc_r523(0xCDBEU,july),8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CDC0: addaw %d4,%a2 */
    { STEP(c,zt_setup_pc_r523(0xCDC0U,july),8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[2]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CDC2: asrw #1,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDC2U,july),6);
    uint32_t t1=SHIFT_ASR(c,(c->d[4]&0xFFFFU),1U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CDC4: addw %d4,%fp@(-29088) */
    { STEP(c,zt_setup_pc_r523(0xCDC4U,july),16);
    uint32_t t1=(c->d[4]&0xFFFFU);
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29088+(july?42:0))));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-29088+(july?42:0))),t3);
    }
    /* 00CDC8: tstb %fp@(-29088) */
    { STEP(c,zt_setup_pc_r523(0xCDC8U,july),12);
    FLAGS_NZ(c,RD8(c,(c->a[6]+(uint32_t)(-29088+(july?42:0)))),1); c->v=0; c->cf=0;
    }
    /* 00CDCC: beqw 0xce0a */
    { STEP(c,zt_setup_pc_r523(0xCDCCU,july),10);
    if(CC_EQ(c)) goto L_00CE0A;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CDD0: clrl %d4 */
    { STEP(c,zt_setup_pc_r523(0xCDD0U,july),6);
    c->d[4]=(uint32_t)(0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CDD2: moveb %fp@(-29088),%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDD2U,july),12);
    uint32_t t1=RD8(c,(c->a[6]+(uint32_t)(-29088+(july?42:0))));
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((t1)&0xFFU);
    FLAGS_NZ(c,t1,1); c->v=0; c->cf=0;
    }
    /* 00CDD6: clrb %fp@(-29088) */
    { STEP(c,zt_setup_pc_r523(0xCDD6U,july),16);
    WR8(c,(c->a[6]+(uint32_t)(-29088+(july?42:0))),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    /* 00CDDA: lslb #2,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDDAU,july),6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFU),2U,1);
    c->d[4]=(c->d[4]&0xFFFFFF00U)|((t1)&0xFFU);
    }
    /* 00CDDC: addl %d4,%fp@(-29072) */
    { STEP(c,zt_setup_pc_r523(0xCDDCU,july),24);
    uint32_t t1=c->d[4];
    uint32_t t2=RD32(c,(c->a[6]+(uint32_t)(-29072+(july?42:0))));
    uint32_t t3=ADD_FLAGS(c,t2,t1,4);
    WR32(c,(c->a[6]+(uint32_t)(-29072+(july?42:0))),t3);
    }
    /* 00CDE0: moveal %fp@(-29072),%a3 */
    { STEP(c,zt_setup_pc_r523(0xCDE0U,july),16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29072+(july?42:0))));
    c->a[3]=(uint32_t)(t1);
    }
    /* 00CDE4: movew %a3@+,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDE4U,july),8);
    uint32_t t1=c->a[3];
    if(july&&(t1<0xff0000u||t1>0xfffffeu||(t1&1u))){FAULT(c,c->last_pc,t1);return;}
    uint32_t t2=RD16(c,t1);
    c->a[3]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 00CDE6: extl %d4 */
    { STEP(c,zt_setup_pc_r523(0xCDE6U,july),4);
    c->d[4]=(uint32_t)(int32_t)(int16_t)(c->d[4]&0xFFFFU); FLAGS_NZ(c,c->d[4],4);
    c->v=0;c->cf=0;
    }
    /* 00CDE8: lsll #8,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDE8U,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],8U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CDEA: lsll #1,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDEAU,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],1U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CDEC: moveal #1240870,%a1 */
    { STEP(c,zt_setup_pc_r523(0xCDECU,july),july?16:12);
    uint32_t t1=july?RD32(c,c->a[6]+(uint32_t)-17096):0x12EF26U;
    c->a[1]=(uint32_t)(t1);
    }
    /* 00CDF2: moveal %a1,%a2 */
    { STEP(c,zt_setup_pc_r523(0xCDF2U,july),4);
    uint32_t t1=c->a[1];
    c->a[2]=(uint32_t)(t1);
    }
    /* 00CDF4: addal %d4,%a1 */
    { STEP(c,zt_setup_pc_r523(0xCDF4U,july),8);
    uint32_t t1=c->d[4];
    c->a[1]+=t1;
    }
    /* 00CDF6: movew %a3@+,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDF6U,july),8);
    uint32_t t1=c->a[3];
    if(july&&(t1<0xff0000u||t1>0xfffffeu||(t1&1u))){FAULT(c,c->last_pc,t1);return;}
    uint32_t t2=RD16(c,t1);
    c->a[3]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 00CDF8: extl %d4 */
    { STEP(c,zt_setup_pc_r523(0xCDF8U,july),4);
    c->d[4]=(uint32_t)(int32_t)(int16_t)(c->d[4]&0xFFFFU); FLAGS_NZ(c,c->d[4],4);
    c->v=0;c->cf=0;
    }
    /* 00CDFA: lsll #8,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDFAU,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],8U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CDFC: lsll #1,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCDFCU,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],1U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CDFE: addal %d4,%a2 */
    { STEP(c,zt_setup_pc_r523(0xCDFEU,july),8);
    uint32_t t1=c->d[4];
    c->a[2]+=t1;
    }
L_00CE00:
 if(next&&entry!=0xce00u){*next=0xce00u;return;}
    /* 00CE00: movew %fp@(-29088),%d4 */
    { STEP(c,zt_setup_pc_r523(0xCE00U,july),12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29088+(july?42:0))));
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CE04: lslw #1,%d4 */
    { STEP(c,zt_setup_pc_r523(0xCE04U,july),6);
    uint32_t t1=SHIFT_LSL(c,(c->d[4]&0xFFFFU),1U,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00CE06: addaw %d4,%a1 */
    { STEP(c,zt_setup_pc_r523(0xCE06U,july),8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[1]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CE08: addaw %d4,%a2 */
    { STEP(c,zt_setup_pc_r523(0xCE08U,july),8);
    uint32_t t1=(c->d[4]&0xFFFFU);
    c->a[2]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00CE0A: return;
}
/* Retail CD06..CD6F and July D534..D59B: normal span pointers,
 * texture records, raster lanes and width calculation. The caller owns
 * the cartridge-specific prelude and the early return continuation. */
static inline uint32_t zt_pointer_pc_r523(uint32_t pc,int july){return pc+(july?(pc<=0xcd12u?0x82eu:0x82cu):0u);}
static inline void zt_shared_span_pointers_r523(ZTCpu*c,int july,unsigned*empty){
 *empty=0;
/* CD06 entry */ /* moveal %fp@(-29072),%a3 */
    { STEP(c,zt_pointer_pc_r523(0xCD06U,july),16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(-29072+(july?42:0))));
    c->a[3]=(uint32_t)(t1);
    }
    /* 00CD0A: movew %a3@+,%d4 */
    { STEP(c,zt_pointer_pc_r523(0xCD0AU,july),8);
    uint32_t t1=c->a[3];
    if(july&&(t1<0xff0000u||t1>0xfffffeu||(t1&1u))){FAULT(c,c->last_pc,t1);return;}
    uint32_t t2=RD16(c,t1);
    c->a[3]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 00CD0C: extl %d4 */
    { STEP(c,zt_pointer_pc_r523(0xCD0CU,july),4);
    c->d[4]=(uint32_t)(int32_t)(int16_t)(c->d[4]&0xFFFFU); FLAGS_NZ(c,c->d[4],4);
    c->v=0;c->cf=0;
    }
    /* 00CD0E: lsll #8,%d4 */
    { STEP(c,zt_pointer_pc_r523(0xCD0EU,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],8U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CD10: lsll #1,%d4 */
    { STEP(c,zt_pointer_pc_r523(0xCD10U,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],1U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CD12: moveal #1240870,%a1 */
    { STEP(c,zt_pointer_pc_r523(0xCD12U,july),july?16:12);
    uint32_t t1=july?RD32(c,c->a[6]+(uint32_t)-17096):0x12EF26U;
    c->a[1]=(uint32_t)(t1);
    }
    /* 00CD18: moveal %a1,%a2 */
    { STEP(c,zt_pointer_pc_r523(0xCD18U,july),4);
    uint32_t t1=c->a[1];
    c->a[2]=(uint32_t)(t1);
    }
    /* 00CD1A: addal %d4,%a1 */
    { STEP(c,zt_pointer_pc_r523(0xCD1AU,july),8);
    uint32_t t1=c->d[4];
    c->a[1]+=t1;
    }
    /* 00CD1C: movew %a3@+,%d4 */
    { STEP(c,zt_pointer_pc_r523(0xCD1CU,july),8);
    uint32_t t1=c->a[3];
    if(july&&(t1<0xff0000u||t1>0xfffffeu||(t1&1u))){FAULT(c,c->last_pc,t1);return;}
    uint32_t t2=RD16(c,t1);
    c->a[3]+=2;
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t2)&0xFFFFU);
    FLAGS_NZ(c,t2,2); c->v=0; c->cf=0;
    }
    /* 00CD1E: extl %d4 */
    { STEP(c,zt_pointer_pc_r523(0xCD1EU,july),4);
    c->d[4]=(uint32_t)(int32_t)(int16_t)(c->d[4]&0xFFFFU); FLAGS_NZ(c,c->d[4],4);
    c->v=0;c->cf=0;
    }
    /* 00CD20: lsll #8,%d4 */
    { STEP(c,zt_pointer_pc_r523(0xCD20U,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],8U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CD22: lsll #1,%d4 */
    { STEP(c,zt_pointer_pc_r523(0xCD22U,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[4],1U,4);
    c->d[4]=(uint32_t)(t1);
    }
    /* 00CD24: addal %d4,%a2 */
    { STEP(c,zt_pointer_pc_r523(0xCD24U,july),8);
    uint32_t t1=c->d[4];
    c->a[2]+=t1;
    }
    /* 00CD26: lea %fp@(-18138),%a0 */
    { STEP(c,zt_pointer_pc_r523(0xCD26U,july),8);
    c->a[0]=(uint32_t)((c->a[6]+(uint32_t)(july?-7606:-18138)));
    }
    /* 00CD2A: movew %fp@(-29084),%d0 */
    { STEP(c,zt_pointer_pc_r523(0xCD2AU,july),12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29084+(july?42:0))));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD2E: lea %fp@(-7898),%a4 */
    { STEP(c,zt_pointer_pc_r523(0xCD2EU,july),8);
    c->a[4]=(uint32_t)((c->a[6]+(uint32_t)(july?2634:-7898)));
    }
    /* 00CD32: addaw %d0,%a4 */
    { STEP(c,zt_pointer_pc_r523(0xCD32U,july),8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->a[4]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CD34: addaw %d0,%a4 */
    { STEP(c,zt_pointer_pc_r523(0xCD34U,july),8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->a[4]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CD36: lea %fp@(-7642),%a5 */
    { STEP(c,zt_pointer_pc_r523(0xCD36U,july),8);
    c->a[5]=(uint32_t)((c->a[6]+(uint32_t)(july?2890:-7642)));
    }
    /* 00CD3A: btst #0,%d0 */
    { STEP(c,zt_pointer_pc_r523(0xCD3AU,july),10);
    {unsigned b=(0x0U&31U); c->z=((c->d[0]>>b)&1U)==0;
    }
    }
    /* 00CD3E: bnes 0xcd44 */
    { STEP(c,zt_pointer_pc_r523(0xCD3EU,july),10);
    if(CC_NE(c)) goto L_00CD44;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CD40: addaw #80,%a5 */
    { STEP(c,zt_pointer_pc_r523(0xCD40U,july),12);
    uint32_t t1=0x50U;
    c->a[5]+=(uint32_t)(int32_t)(int16_t)t1;
    }
L_00CD44: /* movew %d0,%d1 */
    { STEP(c,zt_pointer_pc_r523(0xCD44U,july),4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD46: andiw #3,%d0 */
    { STEP(c,zt_pointer_pc_r523(0xCD46U,july),8);
    uint32_t t1=0x3U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00CD4A: addaw %d0,%a0 */
    { STEP(c,zt_pointer_pc_r523(0xCD4AU,july),8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->a[0]+=(uint32_t)(int32_t)(int16_t)t1;
    }
    /* 00CD4C: negw %d0 */
    { STEP(c,zt_pointer_pc_r523(0xCD4CU,july),4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=SUB_FLAGS(c,0U,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t2)&0xFFFFU);
    }
    /* 00CD4E: addqw #3,%d0 */
    { STEP(c,zt_pointer_pc_r523(0xCD4EU,july),4);
    uint32_t t1=0x3U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CD50: andiw #-4,%d1 */
    { STEP(c,zt_pointer_pc_r523(0xCD50U,july),8);
    uint32_t t1=0xFFFCU;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00CD54: extl %d1 */
    { STEP(c,zt_pointer_pc_r523(0xCD54U,july),4);
    c->d[1]=(uint32_t)(int32_t)(int16_t)(c->d[1]&0xFFFFU); FLAGS_NZ(c,c->d[1],4);
    c->v=0;c->cf=0;
    }
    /* 00CD56: lsll #4,%d1 */
    { STEP(c,zt_pointer_pc_r523(0xCD56U,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[1],4U,4);
    c->d[1]=(uint32_t)(t1);
    }
    /* 00CD58: addal %d1,%a0 */
    { STEP(c,zt_pointer_pc_r523(0xCD58U,july),8);
    uint32_t t1=c->d[1];
    c->a[0]+=t1;
    }
    /* 00CD5A: lsll #2,%d1 */
    { STEP(c,zt_pointer_pc_r523(0xCD5AU,july),8);
    uint32_t t1=SHIFT_LSL(c,c->d[1],2U,4);
    c->d[1]=(uint32_t)(t1);
    }
    /* 00CD5C: addal %d1,%a0 */
    { STEP(c,zt_pointer_pc_r523(0xCD5CU,july),8);
    uint32_t t1=c->d[1];
    c->a[0]+=t1;
    }
    /* 00CD5E: movew %fp@(-29080),%d5 */
    { STEP(c,zt_pointer_pc_r523(0xCD5EU,july),12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29080+(july?42:0))));
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CD62: subw %fp@(-29084),%d5 */
    { STEP(c,zt_pointer_pc_r523(0xCD62U,july),12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-29084+(july?42:0))));
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CD66: addqw #1,%d5 */
    { STEP(c,zt_pointer_pc_r523(0xCD66U,july),4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[5]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[5]=(c->d[5]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00CD68: beqw 0xcf2e */
    { STEP(c,zt_pointer_pc_r523(0xCD68U,july),10);
    if(CC_EQ(c)) goto L_00CF2E;
    c->cycles+=2; /* branch not taken */
    }
    /* 00CD6C: bmiw 0xcf2e */
    { STEP(c,zt_pointer_pc_r523(0xCD6CU,july),10);
    if(CC_MI(c)) goto L_00CF2E;
    c->cycles+=2; /* branch not taken */
    }
return;
L_00CF2E:*empty=1;return;
}
#endif
