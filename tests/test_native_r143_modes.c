/* ROM-independent R143 mode gate/palette & VDP initialization tests.
   Original ROM-backed differential coverage lives in test_r143_original_68k_cram.c. */
#include "native_original_mode_r143.h"
#include "native_original_vdp_setup_r143.h"
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#define ROM 0x200000u
#define WRAM 0x10000u
typedef struct {unsigned char ram[WRAM];unsigned char *rom; ZTNativeMenuVDP vdp;unsigned follow[3];} Fake;
static unsigned char r8(void*c,uint32_t a){Fake*f=c;a&=0xffffffu;return a<ROM?f->rom[a]:f->ram[a&65535u];}
static uint16_t r16(void*c,uint32_t a){return (uint16_t)((uint16_t)r8(c,a)<<8u|r8(c,a+1u));}
static uint32_t r32(void*c,uint32_t a){return (uint32_t)r16(c,a)<<16u|r16(c,a+2u);}
static void w8(void*c,uint32_t a,uint8_t n){Fake*f=c;f->ram[a&65535u]=n;}
static void w16(void*c,uint32_t a,uint16_t n){Fake*f=c;if(a==0xC00004u){zt_native_menu_vdp_control(&f->vdp,n);return;}if(a==0xC00000u){zt_native_menu_vdp_data_write(&f->vdp,n);return;}w8(c,a,(uint8_t)(n>>8));w8(c,a+1,(uint8_t)n);}
static void w32(void*c,uint32_t a,uint32_t n){Fake*f=c;if(a==0xC00004u||a==0xC00000u){zt_native_menu_vdp_write32(&f->vdp,a,n);return;}w16(c,a,(uint16_t)(n>>16));w16(c,a+2,(uint16_t)n);}
static int next(void*opaque,const ZTBus*b,uint32_t pc,ZT44MenuRegs*regs){Fake*f=opaque;
  switch(pc){case 0x011286u:f->follow[0]++;return zt_native_original_palette_11286(b,regs,next,opaque);
             case 0x000BAEu:f->follow[1]++;return zt_native_original_cram_bae(b,regs);
             case 0x00D494u:f->follow[2]++;return zt_native_original_scale_d494(b,regs);
             default:return -1;}}
int main(void){Fake *f=calloc(1,sizeof(*f)); assert(f);f->rom=calloc(1,ROM);assert(f->rom);
  const ZTBus b={f,r8,r16,r32,w8,w16,w32,NULL};ZT44MenuRegs r={0};
  for(unsigned i=0;i<ROM;i++) f->rom[i]=(uint8_t)((i*17u+11u)&255u);
  for(unsigned choice=0;choice<2;choice++){
    memset(f->ram,0,WRAM);zt_native_menu_vdp_reset(&f->vdp);memset(f->follow,0,sizeof(f->follow));
    w16(f,zt41_addr(-22758),(uint16_t)choice);
    r=(ZT44MenuRegs){0};r.d0=0x12340002u;
    assert(zt_native_original_mode_1d46(&b,&r,next,f)==0);
    assert(f->follow[0]==1u&&f->follow[1]==1u&&f->follow[2]==1u);
    assert(r.a0==(choice?0x2172u:0x2072u)+128u);
    assert((r.d0&0xffffu)==0u);
    assert(r16(f,zt41_addr(-29006))==2u);
    assert(r32(f,zt41_addr(-29014))==0x4436u);
    assert(r32(f,zt41_addr(-29010))==0x14EE66u);
    assert(r16(f,zt41_addr(-29004))==16u);
    assert(r32(f,zt41_addr(-28522))==0xED8Cu);
    assert(f->vdp.transfers==64u);
    assert(f->vdp.cram[0]==f->rom[choice?0x2172u:0x2072u]);
    assert(f->ram[zt41_addr(-7642)&0xffffu]==f->rom[0x14EE66u]);
  }
  /* Original FF0002 hardware gate must not be bypassed. */
  w16(f,zt41_addr(-32766),1u);r=(ZT44MenuRegs){0};r.d0=63u;r.a0=0x2072u;
  assert(zt_native_original_cram_bae(&b,&r)==-2);
  w16(f,zt41_addr(-32766),0u);
  /* Signed test gate, unsigned requested mode clamp and original slot memory. */
  for(unsigned gate=0;gate<2;gate++)for(unsigned mode=0;mode<7;mode++) {
    memset(f->ram,0,WRAM);memset(f->follow,0,sizeof(f->follow));
    w16(f,zt41_addr(-28578),0xffffu);w16(f,zt41_addr(-28576),gate?0u:0xffffu);
    w16(f,zt41_addr(-29006),0xffffu);
    r=(ZT44MenuRegs){0};r.d0=0xABCD0000u|mode;
    assert(zt_native_original_mode_1d46(&b,&r,next,f)==0);
    assert(r16(f,zt41_addr(-29006))==(mode<=4u?mode:0u));
    assert((r.d0>>16u)==0xABCDu);
    assert(f->follow[2]==1u);
    assert(r16(f,zt41_addr(-29004))==(gate?16u:(mode==0u||mode>4u?16u:mode==3u?12u:5u)));
  }
  for(unsigned value=0;value<2;value++){
    memset(f->ram,0,WRAM);zt_native_menu_vdp_reset(&f->vdp);
    w16(f,0xFF291Cu,value?0x2100u:0u);
    assert(zt_native_original_vdp_setup_r143(&b,0x01F578u)==0);
    assert(f->vdp.reg[11]==(value?8u:0u));
    assert(f->vdp.reg[15]==2u);
    assert(r32(f,0xFF06F2u)==0x78000002u);
  }
  zt_native_menu_vdp_reset(&f->vdp);
  memset(f->vdp.cram,0x77,sizeof(f->vdp.cram));
  assert(zt_native_original_vdp_setup_r143(&b,0x01F610u)==0);
  for(unsigned i=0;i<sizeof(f->vdp.cram);i++)assert(f->vdp.cram[i]==0u);
  memset(f->vdp.vram,0xFF,sizeof(f->vdp.vram));
  assert(zt_native_original_vdp_setup_r143(&b,0x01F62Cu)==0);
  for(unsigned i=0;i<sizeof(f->vdp.vram);i++)assert(f->vdp.vram[i]==0u);
  assert(zt_native_original_vdp_setup_r143(&b,0x13579u)==-2);
  printf("PASS R143 native video mode/palette, busy gate, CRAM/VRAM, VDP setup\n");
  free(f->rom);free(f);return 0;
}
