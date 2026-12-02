#ifndef ZT_NATIVE_SHARED_CLIP_R526_H
#define ZT_NATIVE_SHARED_CLIP_R526_H
#include "native_m68k_rt_r158.h"
/* CCB6..CCF1 / D4E4..D51F: identical instructions except A6-relative
 * endpoint fields (+42). Preserve early RTS and split retail entry PCs. */
static inline void zt_shared_clip_r526(ZTCpu*c,unsigned entry,unsigned stop,int july,unsigned*accepted){
 *accepted=0;
 switch(entry){
 case 0xccb6u:goto L_00CCB6;
 case 0xccbcu:goto L_00CCBC;
 case 0xccc0u:goto L_00CCC0;
 case 0xccc8u:goto L_00CCC8;
 case 0xccceu:goto L_00CCCE;
 case 0xccd0u:goto L_00CCD0;
 case 0xccecu:goto L_00CCEC;
 default:FAULT(c,entry,0xbad526u);return;}
L_00CCB6: /* movew %a2@(12),%fp@(-29082) */
    { STEP(c,0xCCB6U+(july?0x82eu:0u),20);
    uint32_t t1=RD16(c,(c->a[2]+(uint32_t)(12)));
    WR16(c,(c->a[6]+(uint32_t)(-29082+(july?42:0))),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    L_00CCBC: if(stop==0xccbcu){*accepted=1;return;} /* 00CCBC: bpls 0xccc0 */
    { STEP(c,0xCCBCU+(july?0x82eu:0u),10);
    if(CC_PL(c)) goto L_00CCC0;
    c->cycles+=-2; /* branch not taken */
    }
L_00CCBE: /* rts  */
    { STEP(c,0xCCBEU+(july?0x82eu:0u),16);
    c->a[7]+=4; *accepted=0;return;
    }
L_00CCC0: if(stop==0xccc0u){*accepted=1;return;} /* movew %a3@(12),%fp@(-29078) */
    { STEP(c,0xCCC0U+(july?0x82eu:0u),20);
    uint32_t t1=RD16(c,(c->a[3]+(uint32_t)(12)));
    WR16(c,(c->a[6]+(uint32_t)(-29078+(july?42:0))),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CCC6: bmis 0xccbe */
    { STEP(c,0xCCC6U+(july?0x82eu:0u),10);
    if(CC_MI(c)) goto L_00CCBE;
    c->cycles+=-2; /* branch not taken */
    }
L_00CCC8: /* 00CCC8: movew %a3@(14),%fp@(-29080) */
    { STEP(c,0xCCC8U+(july?0x82eu:0u),20);
    uint32_t t1=RD16(c,(c->a[3]+(uint32_t)(14)));
    WR16(c,(c->a[6]+(uint32_t)(-29080+(july?42:0))),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00CCCE: if(stop==0xccceu){*accepted=1;return;} /* 00CCCE: bmis 0xccbe */
    { STEP(c,0xCCCEU+(july?0x82eu:0u),10);
    if(CC_MI(c)) goto L_00CCBE;
    c->cycles+=-2; /* branch not taken */
    }
L_00CCD0: /* 00CCD0: movew %a2@(14),%fp@(-29084) */
    { STEP(c,0xCCD0U+(july?0x82eu:0u),20);
    uint32_t t1=RD16(c,(c->a[2]+(uint32_t)(14)));
    WR16(c,(c->a[6]+(uint32_t)(-29084+(july?42:0))),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
    /* 00CCD6: bpls 0xccdc */
    { STEP(c,0xCCD6U+(july?0x82eu:0u),10);
    if(CC_PL(c)) goto L_00CCDC;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CCD8: clrw %fp@(-29084) */
    { STEP(c,0xCCD8U+(july?0x82eu:0u),16);
    WR16(c,(c->a[6]+(uint32_t)(-29084+(july?42:0))),0U);
    c->n=0;c->z=1;c->v=0;c->cf=0;
    }
L_00CCDC: /* cmpiw #128,%fp@(-29084) */
    { STEP(c,0xCCDCU+(july?0x82eu:0u),16);
    uint32_t t1=0x80U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29084+(july?42:0))));
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00CCE2: bges 0xccbe */
    { STEP(c,0xCCE2U+(july?0x82eu:0u),10);
    if(CC_GE(c)) goto L_00CCBE;
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CCE4: cmpiw #128,%fp@(-29080) */
    { STEP(c,0xCCE4U+(july?0x82eu:0u),16);
    uint32_t t1=0x80U;
    uint32_t t2=RD16(c,(c->a[6]+(uint32_t)(-29080+(july?42:0))));
    (void)SUB_FLAGS(c,t2,t1,2,0);
    }
    /* 00CCEA: blts 0xccf2 */
    { STEP(c,0xCCEAU+(july?0x82eu:0u),10);
    if(CC_LT(c)) goto L_00CCF2;
    c->cycles+=-2; /* branch not taken */
    }
L_00CCEC: /* 00CCEC: movew #127,%fp@(-29080) */
    { STEP(c,0xCCECU+(july?0x82eu:0u),16);
    uint32_t t1=0x7FU;
    WR16(c,(c->a[6]+(uint32_t)(-29080+(july?42:0))),t1);
    FLAGS_NZ(c,t1,2); c->v=0; c->cf=0;
    }
L_00CCF2: *accepted=1;return;
}
/* CE0A..CE27 / D634..D651: same four-way mode decision. */
enum {ZT_SPAN_MODE_NORMAL,ZT_SPAN_MODE_SPECIAL,ZT_SPAN_MODE_SCALED,ZT_SPAN_MODE_MASKED};
static inline void zt_shared_span_mode_r526(ZTCpu*c,int july,unsigned*path){
 *path=ZT_SPAN_MODE_NORMAL;
/* tstw %fp@(-28302) */
    { STEP(c,0xCE0AU+(july?0x82au:0u),12);
    FLAGS_NZ(c,RD16(c,(c->a[6]+(uint32_t)(-28302+(july?70:0)))),2); c->v=0; c->cf=0;
    }
    /* 00CE0E: bnew 0xd0c4 */
    { STEP(c,0xCE0EU+(july?0x82au:0u),10);
    if(CC_NE(c)) {*path=ZT_SPAN_MODE_SPECIAL;return;}
    c->cycles+=2; /* branch not taken */
    }
    /* 00CE12: tstw %fp@(-29158) */
    { STEP(c,0xCE12U+(july?0x82au:0u),12);
    FLAGS_NZ(c,RD16(c,(c->a[6]+(uint32_t)(-29158+(july?14:0)))),2); c->v=0; c->cf=0;
    }
    /* 00CE16: bnew 0xd186 */
    { STEP(c,0xCE16U+(july?0x82au:0u),10);
    if(CC_NE(c)) {*path=ZT_SPAN_MODE_SCALED;return;}
    c->cycles+=2; /* branch not taken */
    }
    /* 00CE1A: tstw %fp@(-28578) */
    { STEP(c,0xCE1AU+(july?0x82au:0u),12);
    FLAGS_NZ(c,RD16(c,(c->a[6]+(uint32_t)(-28578+(july?54:0)))),2); c->v=0; c->cf=0;
    }
    /* 00CE1E: bpls 0xce28 */
    { STEP(c,0xCE1EU+(july?0x82au:0u),10);
    if(CC_PL(c)) {*path=ZT_SPAN_MODE_NORMAL;return;}
    c->cycles+=-2; /* branch not taken */
    }
    /* 00CE20: tstw %fp@(-28576) */
    { STEP(c,0xCE20U+(july?0x82au:0u),12);
    FLAGS_NZ(c,RD16(c,(c->a[6]+(uint32_t)(-28576+(july?54:0)))),2); c->v=0; c->cf=0;
    }
    /* 00CE24: bplw 0xcf30 */
    { STEP(c,0xCE24U+(july?0x82au:0u),10);
    if(CC_PL(c)) {*path=ZT_SPAN_MODE_MASKED;return;}
    c->cycles+=2; /* branch not taken */
    }
 }
#endif
