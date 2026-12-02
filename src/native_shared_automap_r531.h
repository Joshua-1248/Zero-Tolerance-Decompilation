#ifndef ZT_NATIVE_SHARED_AUTOMAP_R531_H
#define ZT_NATIVE_SHARED_AUTOMAP_R531_H
#include "native_m68k_rt_r158.h"
/* Original automap centre clamp. Preserve fractional position, registers,
 * flags, and instruction boundaries. July replaces the literal high bound
 * with D2; its preceding dimension-dependent setup is a variant detail. */
static inline void zt_automap_clamp_axis(ZTCpu *c,uint32_t pc,int input,int output,int dynamic){
 uint32_t value,upper;
 STEP(c,pc,12);value=RD16(c,c->a[6]+(uint32_t)input);c->d[0]=(c->d[0]&0xffff0000u)|value;FLAGS_NZ(c,value,2);c->v=0;c->cf=0;
 STEP(c,pc+4,8);(void)SUB_FLAGS(c,c->d[0]&65535u,0x500u,2,0);
 STEP(c,pc+8,10);
 if(CC_CS(c)){
  c->cycles-=2;
  STEP(c,pc+10,4);value=c->d[0]&255u;c->d[3]=(c->d[3]&0xffffff00u)|value;FLAGS_NZ(c,value,1);c->v=0;c->cf=0;
  STEP(c,pc+12,8);c->d[0]=(c->d[0]&0xffff0000u)|0x500u;FLAGS_NZ(c,0x500u,2);c->v=0;c->cf=0;
  STEP(c,pc+16,4);value=c->d[3]&255u;c->d[0]=(c->d[0]&0xffffff00u)|value;FLAGS_NZ(c,value,1);c->v=0;c->cf=0;
  STEP(c,pc+18,10);
 }else{
  STEP(c,pc+20,dynamic?4:8);upper=dynamic?c->d[2]&65535u:0x1b00u;(void)SUB_FLAGS(c,c->d[0]&65535u,upper,2,0);
  STEP(c,pc+(dynamic?22:24),10);
  if(!CC_CS(c)){
   c->cycles-=2;
   STEP(c,pc+(dynamic?24:26),4);value=c->d[0]&255u;c->d[3]=(c->d[3]&0xffffff00u)|value;FLAGS_NZ(c,value,1);c->v=0;c->cf=0;
   STEP(c,pc+(dynamic?26:28),dynamic?4:8);value=dynamic?c->d[2]&65535u:0x1b00u;c->d[0]=(c->d[0]&0xffff0000u)|value;FLAGS_NZ(c,value,2);c->v=0;c->cf=0;
   STEP(c,pc+(dynamic?28:32),4);value=c->d[3]&255u;c->d[0]=(c->d[0]&0xffffff00u)|value;FLAGS_NZ(c,value,1);c->v=0;c->cf=0;
  }
 }
 STEP(c,pc+(dynamic?30:34),12);value=c->d[0]&65535u;WR16(c,c->a[6]+(uint32_t)output,value);FLAGS_NZ(c,value,2);c->v=0;c->cf=0;
}
/* Retail $E874..$E884 and July $F3A6..$F3B6 / $F580..$F590.
 * A0 already contains the local 32x32 map base. */
static inline void zt_automap_local_cell(ZTCpu*c,uint32_t pc,int x,int y){
 uint32_t v;
 STEP(c,pc,12);v=RD16(c,c->a[6]+(uint32_t)x);c->d[0]=(c->d[0]&0xffff0000u)|v;FLAGS_NZ(c,v,2);c->v=0;c->cf=0;
 STEP(c,pc+4,6);v=SHIFT_LSR(c,c->d[0]&65535u,8,2);c->d[0]=(c->d[0]&0xffff0000u)|v;
 STEP(c,pc+6,8);c->a[0]+=(uint32_t)(int32_t)(int16_t)c->d[0];
 STEP(c,pc+8,12);v=RD16(c,c->a[6]+(uint32_t)y);c->d[0]=(c->d[0]&0xffff0000u)|v;FLAGS_NZ(c,v,2);c->v=0;c->cf=0;
 STEP(c,pc+12,6);v=SHIFT_LSR(c,c->d[0]&65535u,8,2);c->d[0]=(c->d[0]&0xffff0000u)|v;
 STEP(c,pc+14,6);v=SHIFT_LSL(c,c->d[0]&65535u,5,2);c->d[0]=(c->d[0]&0xffff0000u)|v;
 STEP(c,pc+16,8);c->a[0]+=(uint32_t)(int32_t)(int16_t)c->d[0];
}
/* Retail $E930..$E945 and July $F362..$F377. The eight marker
 * words differ, so read the selected cartridge's original table. */
static inline void zt_automap_heading_marker(ZTCpu*c,uint32_t pc,int heading,uint32_t table){
 uint32_t v;
 STEP(c,pc,16);c->a[2]=RD32(c,c->a[6]-32706u);
 STEP(c,pc+4,8);c->a[0]=table;
 STEP(c,pc+8,12);v=RD16(c,c->a[6]+(uint32_t)heading);c->d[0]=(c->d[0]&0xffff0000u)|v;FLAGS_NZ(c,v,2);c->v=0;c->cf=0;
 STEP(c,pc+12,8);v=c->d[0]&7u;c->d[0]=(c->d[0]&0xffff0000u)|v;FLAGS_NZ(c,v,2);c->v=0;c->cf=0;
 STEP(c,pc+16,6);v=SHIFT_ASL(c,c->d[0]&65535u,1,2);c->d[0]=(c->d[0]&0xffff0000u)|v;
 STEP(c,pc+18,14);v=RD16(c,c->a[0]+(uint32_t)(int32_t)(int16_t)c->d[0]);c->d[5]=(c->d[5]&0xffff0000u)|v;FLAGS_NZ(c,v,2);c->v=0;c->cf=0;
}
/* Retail $E3C8/$E3F8 and July $ED70/$EDAA. */
static inline void zt_automap_cell_property(ZTCpu*c,uint32_t pc,int props){
 uint32_t v;
 STEP(c,pc,8);c->a[5]=c->a[6]+(uint32_t)props;
 STEP(c,pc+4,4);c->d[3]&=0xffff0000u;c->n=0;c->z=1;c->v=0;c->cf=0;
 STEP(c,pc+6,8);v=RD8(c,c->a[0]);c->d[3]=(c->d[3]&0xffffff00u)|v;FLAGS_NZ(c,v,1);c->v=0;c->cf=0;
 STEP(c,pc+8,14);v=RD8(c,c->a[5]+(uint32_t)(int32_t)(int16_t)c->d[3]);c->d[3]=(c->d[3]&0xffffff00u)|v;FLAGS_NZ(c,v,1);c->v=0;c->cf=0;
}
/* R533: common automap VDP row command ($E8EE/$F446). */
static inline void zt_automap_row_control(ZTCpu*c,uint32_t pc){
    /* 00E8EE: addiw #128,%d2 */
    { STEP(c,pc+0u,8);
    uint32_t t1=0x80U;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    /* 00E8F2: movew %d2,%d0 */
    { STEP(c,pc+4u,4);
    uint32_t t1=(c->d[2]&0xFFFFU);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E8F4: movew %d0,%d1 */
    { STEP(c,pc+6u,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E8F6: andiw #16383,%d1 */
    { STEP(c,pc+8u,8);
    uint32_t t1=0x3FFFU;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00E8FA: oriw #16384,%d1 */
    { STEP(c,pc+12u,8);
    uint32_t t1=0x4000U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    /* 00E8FE: swap %d1 */
    { STEP(c,pc+16u,4);
    c->d[1]=(c->d[1]>>16)|(c->d[1]<<16); FLAGS_NZ(c,c->d[1],4); c->v=0; c->cf=0;
    }
    /* 00E900: lsrw #8,%d0 */
    { STEP(c,pc+18u,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[0]&0xFFFFU),8U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E902: lsrw #6,%d0 */
    { STEP(c,pc+20u,6);
    uint32_t t1=SHIFT_LSR(c,(c->d[0]&0xFFFFU),6U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    /* 00E904: movew %d0,%d1 */
    { STEP(c,pc+22u,4);
    uint32_t t1=(c->d[0]&0xFFFFU);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00E906: movel %d1,0xc00004 */
    { STEP(c,pc+24u,20);
    uint32_t t1=c->d[1];
    WR32(c,0xC00004U,t1);
    FLAGS_NZ(c,t1,4); c->v=0; c->cf=0;
    }
}
/* $E238/$EC66: cartridge-selected tile-class lookup, without RTS. */
static inline void zt_automap_tile_class(ZTCpu*c,uint32_t pc,uint32_t table){
 STEP(c,pc,14);uint32_t t=RD8(c,table+(uint32_t)(int32_t)(int16_t)c->d[3]);
 c->d[3]=(c->d[3]&0xffffff00u)|t;FLAGS_NZ(c,t,1);c->v=0;c->cf=0;
}
/* Retail $E91E/$E922 and July $F50A/$F50E; tile base differs. */
static inline void zt_automap_tile_write(ZTCpu*c,uint32_t pc,uint16_t base){
 STEP(c,pc,8);uint32_t t=ADD_FLAGS(c,c->d[3]&65535u,base,2);
 c->d[3]=(c->d[3]&0xffff0000u)|t;
 STEP(c,pc+4,16);WR16(c,0xc00000u,t);FLAGS_NZ(c,t,2);c->v=0;c->cf=0;
}
/* player marker routine: retail $E966, July $F28C. Entry is the original retail-relative offset. */
static inline void zt_automap_player_marker_r534(ZTCpu *c,uint32_t pc,unsigned entry,int july) {
 switch(entry) {
 case 0u: goto L_00E966;
 case 56u: goto L_00E99E;
 case 152u: goto L_00E9FE;
 case 154u: goto L_00EA00;
 default: FAULT(c,pc,0x534u); return;
 }
L_00E966:
    { STEP(c,pc+0u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-29188:-29202)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+4u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-29192:-29206)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+8u,4);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((0U)&0xFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    { STEP(c,pc+10u,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+12u,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),5U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    { STEP(c,pc+14u,8);
    uint32_t t1=0x12EU;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+18u,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+20u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+24u,8);
    uint32_t t1=0x0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+28u,8);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+30u,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-32702)),t3);
    }
    { STEP(c,pc+34u,8);
    uint32_t t1=(c->d[5]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+36u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-29190:-29204)));
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+40u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-29194:-29208)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+44u,4);
    c->d[3]=(c->d[3]&0xFFFFFF00U)|((0U)&0xFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    { STEP(c,pc+46u,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+48u,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[2]&0xFFFFU),5U,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    { STEP(c,pc+50u,8);
    uint32_t t1=0x10EU;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+54u,8);
    uint32_t t1=(c->d[2]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
L_00E99E:
    { STEP(c,pc+56u,16);
    {unsigned b=(0x0U&7U); uint32_t ad=(c->a[6]+(uint32_t)(july?-28959:-29001)); uint32_t v=RD8(c,ad); c->z=((v>>b)&1U)==0;
    }
    }
    { STEP(c,pc+62u,10);
    if(CC_EQ(c)) goto L_00EA32;
    c->cycles+=2; /* branch not taken */
    }
    { STEP(c,pc+66u,8);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->a[7]-=2; WR16(c,c->a[7],(c->d[2]&0xFFFFU));
    c->a[7]-=2; WR16(c,c->a[7],(c->d[0]&0xFFFFU));
    }
    { STEP(c,pc+70u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-29168:-29182)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+74u,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),6U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    { STEP(c,pc+76u,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+78u,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+80u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+84u,8);
    uint32_t t1=0x0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+88u,8);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+90u,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-32702)),t3);
    }
    { STEP(c,pc+94u,12);
    uint32_t t1=(july?0xE2F2U:0xE34FU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+98u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-29170:-29184)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+102u,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),6U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    { STEP(c,pc+104u,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+106u,8);
    uint32_t t1=(c->d[2]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+108u,12);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->d[0]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    c->d[2]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    }
    { STEP(c,pc+112u,8);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->a[7]-=2; WR16(c,c->a[7],(c->d[2]&0xFFFFU));
    c->a[7]-=2; WR16(c,c->a[7],(c->d[0]&0xFFFFU));
    }
    { STEP(c,pc+116u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-29168:-29182)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+120u,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    { STEP(c,pc+122u,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+124u,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+126u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+130u,8);
    uint32_t t1=0x0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+134u,8);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+136u,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-32702)),t3);
    }
    { STEP(c,pc+140u,12);
    uint32_t t1=(july?0xE2F2U:0xE34FU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+144u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-29170:-29184)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+148u,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    { STEP(c,pc+150u,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_00E9FE:
    { STEP(c,pc+152u,8);
    uint32_t t1=(c->d[2]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
L_00EA00:
    { STEP(c,pc+154u,12);
    c->cycles+=8; /* MOVEM per-register transfers */
    c->d[0]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    c->d[2]=(uint32_t)(int32_t)(int16_t)RD16(c,c->a[7]); c->a[7]+=2;
    }
    { STEP(c,pc+158u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-29168:-29182)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+162u,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    { STEP(c,pc+164u,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+166u,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),1U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    { STEP(c,pc+168u,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+170u,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+172u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+176u,8);
    uint32_t t1=0x0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+180u,8);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+182u,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-32702)),t3);
    }
    { STEP(c,pc+186u,12);
    uint32_t t1=(july?0xE2F2U:0xE34FU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+190u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-29170:-29184)));
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+194u,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),5U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    { STEP(c,pc+196u,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+198u,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[3]&0xFFFFU),1U,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    { STEP(c,pc+200u,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+202u,8);
    uint32_t t1=(c->d[2]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
L_00EA32:
    { STEP(c,pc+204u,16);
    c->a[7]+=4; return;
    }
}
/* actor marker routine: retail $EB5A, July $F6B0. Entry is the original retail-relative offset. */
static inline void zt_automap_actor_marker_r534(ZTCpu *c,uint32_t pc,unsigned entry,int july) {
 switch(entry) {
 case 0u: goto L_00EB5A;
 case 20u: goto L_00EB6E;
 case 42u: goto L_00EB84;
 case 60u: goto L_00EB96;
 case 78u: goto L_00EBA8;
 default: FAULT(c,pc,0x534u); return;
 }
L_00EB5A:
    { STEP(c,pc+0u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-22470:-23320)));
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+4u,10);
    if(CC_EQ(c)) goto L_00EBDE;
    c->cycles+=2; /* branch not taken */
    }
    { STEP(c,pc+8u,4);
    uint32_t t1=0x1U;
    uint32_t t2=(c->d[2]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[2]=(c->d[2]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+10u,16);
    uint32_t t1=RD32(c,(c->a[6]+(uint32_t)(july?-22468:-23318)));
    c->a[0]=(uint32_t)(t1);
    }
    { STEP(c,pc+14u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-29194:-29208)));
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+18u,4);
    c->d[6]=(c->d[6]&0xFFFFFF00U)|((0U)&0xFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
L_00EB6E:
    { STEP(c,pc+20u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-29192:-29206)));
    c->d[7]=(c->d[7]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+24u,4);
    c->d[7]=(c->d[7]&0xFFFFFF00U)|((0U)&0xFFU);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
    { STEP(c,pc+26u,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+28u,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+30u,8);
    uint32_t t1=0x500U;
    uint32_t t2=(c->d[6]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[6]=(c->d[6]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+34u,8);
    uint32_t t1=0x500U;
    uint32_t t2=(c->d[7]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[7]=(c->d[7]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+38u,8);
    uint32_t t1=0x500U;
    uint32_t t2=(c->d[3]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[3]=(c->d[3]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_00EB84:
    { STEP(c,pc+42u,8);
    uint32_t t1=0x500U;
    uint32_t t2=(c->d[4]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[4]=(c->d[4]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
L_00EB88:
    { STEP(c,pc+46u,12);
    uint32_t t1=RD16(c,(c->a[0]+(uint32_t)(4)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+50u,8);
    uint32_t t1=0x10U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=t2&t1;
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+54u,10);
    if(CC_EQ(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    { STEP(c,pc+56u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(july?-28590:-28632)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00EB96:
    { STEP(c,pc+60u,12);
    uint32_t t1=RD8(c,(c->a[0]+(uint32_t)(july?54:50)));
    uint32_t t2=(c->d[0]&0xFFU);
    (void)SUB_FLAGS(c,t2,t1,1,0);
    }
    { STEP(c,pc+64u,10);
    if(CC_NE(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    { STEP(c,pc+66u,12);
    uint32_t t1=RD16(c,(c->a[0]+(uint32_t)(july?36:32)));
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+70u,12);
    uint32_t t1=RD16(c,(c->a[0]+(uint32_t)(july?38:34)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+74u,4);
    uint32_t t1=(c->d[4]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    { STEP(c,pc+76u,10);
    if(CC_GE(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
L_00EBA8:
    { STEP(c,pc+78u,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    { STEP(c,pc+80u,10);
    if(CC_LT(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    { STEP(c,pc+82u,4);
    uint32_t t1=(c->d[3]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    { STEP(c,pc+84u,10);
    if(CC_GE(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    { STEP(c,pc+86u,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    { STEP(c,pc+88u,10);
    if(CC_LT(c)) goto L_00EBD8;
    c->cycles+=-2; /* branch not taken */
    }
    { STEP(c,pc+90u,4);
    uint32_t t1=(c->d[6]&0xFFFFU);
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+92u,4);
    uint32_t t1=(c->d[7]&0xFFFFU);
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=SUB_FLAGS(c,t2,t1,2,1);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+94u,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[1]&0xFFFFU),5U,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    { STEP(c,pc+96u,8);
    uint32_t t1=0x106U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+100u,8);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+102u,12);
    uint32_t t1=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t1)&0xFFFFU);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+106u,8);
    uint32_t t1=0x0U;
    uint32_t t2=(c->d[1]&0xFFFFU);
    uint32_t t3=t2|t1;
    c->d[1]=(c->d[1]&0xFFFF0000U)|((t3)&0xFFFFU);
    FLAGS_NZ(c,t3,2); c->v=0; c->cf=0;
    }
    { STEP(c,pc+110u,8);
    uint32_t t1=(c->d[1]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+112u,16);
    uint32_t t1=0x1U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-32702)));
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    WR16(c,(c->a[6]+(uint32_t)(-32702)),t3);
    }
    { STEP(c,pc+116u,8);
    uint32_t t1=(c->d[5]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
    { STEP(c,pc+118u,6);
    uint32_t t1=SHIFT_ASR(c,(c->d[0]&0xFFFFU),5U,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t1)&0xFFFFU);
    }
    { STEP(c,pc+120u,8);
    uint32_t t1=0xE6U;
    uint32_t t2=(c->d[0]&0xFFFFU);
    uint32_t t3=ADD_FLAGS(c,t2,t1,2);
    c->d[0]=(c->d[0]&0xFFFF0000U)|((t3)&0xFFFFU);
    }
    { STEP(c,pc+124u,8);
    uint32_t t1=(c->d[0]&0xFFFFU);
    uint32_t t2=c->a[2];
    WR16(c,t2,t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    c->a[2]+=2;
    }
L_00EBD8:
    { STEP(c,pc+126u,12);
    uint32_t t1=RD32(c,c->a[0]);
    c->a[0]=(uint32_t)(t1);
    }
    { STEP(c,pc+128u,12);
    if(!(0)){ uint16_t w=(uint16_t)(c->d[2]-1); c->d[2]=(c->d[2]&0xFFFF0000U)|w; if(w!=0xFFFFU) goto L_00EB88; c->cycles+=4; } else c->cycles+=2;
    }
L_00EBDE:
    { STEP(c,pc+132u,16);
    c->a[7]+=4; return;
    }
}
#endif
