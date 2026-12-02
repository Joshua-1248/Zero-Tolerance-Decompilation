/* Scoped bridge to recovered original injury routine. Experimental targets
 * globalize the two entries when linking; generated source is not edited. */
#include "zt_mp_combat.h"
#include "../../src/native_m68k_rt_r158.h"
#include <limits.h>
extern void f_00D800(ZTCpu *);
extern void f_00D7DC(ZTCpu *);
static uint32_t discard_read(ZTCpu *c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void discard_write(ZTCpu *c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
int zt_mp_combat_native_hit(void *u,uint8_t *r,const uint8_t *rom,size_t len,unsigned fire,uint16_t magnitude,uint16_t dx,uint16_t dy){
    (void)u;if(!r||!rom||len!=2097152||fire>1||r[0x0002]||r[0x0003])return -1;
    ZTCpu c={0};c.ram=r;c.rom=rom;c.rom_len=(uint32_t)len;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=discard_read;c.io_write=discard_write;c.d[0]=magnitude;c.d[3]=dx;c.d[4]=dy;
    if(fire)f_00D7DC(&c);else f_00D800(&c);
    return !c.fault&&c.a[7]==0xfff004?1:-1;
}
