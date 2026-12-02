/* Differential test: retail 68000 instruction execution versus recovered C.
 * Unicorn is a reference-only developer tool; the native game does not link it.
 * The original retail ROM must be supplied by the user and is never embedded.
 */
#include "raster_clip_r59.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROM_BYTES (2u * 1024u * 1024u)
#define RAM_BASE 0x00FF0000u
#define RAM_SIZE 65536u
#define START 0xD5CEu
#define STOP 0xD60Au
#define STACK 0xFF7000u
#define A2 0xFF5000u
#define A3 0xFF5100u
static uint32_t rnd_state=0x41AB1379u;
static uint32_t rnd_next(void){rnd_state=rnd_state*1664525u+1013904223u;return rnd_state;}
static void set16(uint8_t *ram,unsigned off,uint16_t v){ram[off]=(uint8_t)(v>>8);ram[off+1]=(uint8_t)v;}
static uint16_t get16(const uint8_t *ram,unsigned off){return (uint16_t)((uint16_t)ram[off]<<8|ram[off+1]);}
static int ok(uc_err error,const char *what){if(error==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",what,uc_strerror(error));return 0;}
typedef struct {uint32_t last;unsigned instructions;unsigned ready;unsigned rejected;} Trace;
static void trace_code(uc_engine *engine,uint64_t at,uint32_t size,void *userdata){
  Trace *t=(Trace *)userdata;(void)engine;(void)size;
  t->instructions++;t->last=(uint32_t)at;
  if(at==0xD604u || at==0xD602u)t->ready=1;
  if(at==0xD5D6u)t->rejected=1;
}
static int test_one(uc_engine *uc,const uint8_t *initial,unsigned id,
                    uint16_t a,uint16_t b,uint16_t c,uint16_t d,
                    unsigned *classes){
  uint8_t base[RAM_SIZE],expected[RAM_SIZE],actual[RAM_SIZE];
  uint32_t reg_a2=A2,reg_a3=A3,reg_a6=0x00FF8000u,reg_sp=STACK;
  uint32_t ret_pc=STOP,at=0,final_sp=0;
  ZTR59RasterClip s;
  ZTR59ClipResult result=0;
  Trace t={0};uc_hook hook=0;
  memcpy(base,initial,sizeof(base));
  /* The source operands are 68000 big-endian words. */
  set16(base,(A2-RAM_BASE)+12u,a);set16(base,(A2-RAM_BASE)+14u,d);
  set16(base,(A3-RAM_BASE)+12u,b);set16(base,(A3-RAM_BASE)+14u,c);
  /* Real Zero Tolerance A6=0xFF8000; negative offsets target FF0E64..6A.
   * The recovered C field names encode the displacement, not this address. */
  set16(base,STACK-RAM_BASE,(uint16_t)(ret_pc>>16));
  set16(base,STACK-RAM_BASE+2u,(uint16_t)ret_pc);
  memcpy(expected,base,sizeof(expected));
  s.at_8e64=get16(base,0x0E64);s.at_8e66=get16(base,0x0E66);
  s.at_8e68=get16(base,0x0E68);s.at_8e6a=get16(base,0x0E6A);
  if(!zt_r59_raster_clip_prefix(a,b,c,d,&s,&result))return 0;
  set16(expected,0x0E64,s.at_8e64);set16(expected,0x0E66,s.at_8e66);
  set16(expected,0x0E68,s.at_8e68);set16(expected,0x0E6A,s.at_8e6a);
  if(!ok(uc_mem_write(uc,RAM_BASE,base,RAM_SIZE),"initialize work RAM")||
     !ok(uc_reg_write(uc,UC_M68K_REG_A2,&reg_a2),"A2")||
     !ok(uc_reg_write(uc,UC_M68K_REG_A3,&reg_a3),"A3")||
     !ok(uc_reg_write(uc,UC_M68K_REG_A6,&reg_a6),"A6")||
     !ok(uc_reg_write(uc,UC_M68K_REG_A7,&reg_sp),"A7")||
     !ok(uc_hook_add(uc,&hook,UC_HOOK_CODE,trace_code,&t,START,STOP),"code hook"))return 0;
  uc_err e=uc_emu_start(uc,START,STOP,0,40);
  if(!ok(e,"execute R59 original ROM code")){
    fprintf(stderr,"case %u trace instructions %u last %06X inputs %04X %04X %04X %04X\n",
            id,t.instructions,t.last,a,b,c,d);
    uc_hook_del(uc,hook);return 0;
  }
  if(!ok(uc_reg_read(uc,UC_M68K_REG_PC,&at),"PC")||
     !ok(uc_reg_read(uc,UC_M68K_REG_A7,&final_sp),"A7")||
     !ok(uc_mem_read(uc,RAM_BASE,actual,RAM_SIZE),"read RAM"))return 0;
  uc_hook_del(uc,hook);
  /* Both paths stop at D60A, but on early RTS the stack was popped. */
  unsigned reject=result!=ZT_R59_CLIP_READY;
  if(at!=STOP || final_sp!=STACK+(reject?4u:0u) ||
     t.rejected!=reject || (t.ready==0u)!=reject ||
     memcmp(actual,expected,RAM_SIZE)!=0){
    unsigned first=0;while(first<RAM_SIZE&&actual[first]==expected[first])first++;
    fprintf(stderr,"FAIL R59 case=%u input=%04X,%04X,%04X,%04X result=%d last=%06X PC=%06X SP=%08X n=%u diff=%04X orig=%02X C=%02X\n",
            id,a,b,c,d,(int)result,t.last,at,final_sp,t.instructions,first,
            first<RAM_SIZE?actual[first]:0,first<RAM_SIZE?expected[first]:0);
    return 0;
  }
  if(result>=1 && result<=5)classes[result]++;
  return 1;
}
int main(int argc,char **argv){
  const uint16_t bounds[]={0,1,63,64,126,127,128,129,255,0x7fffu,0x8000u,0xffffu};
  unsigned cases=0,classes[6]={0};
  uint8_t *rom=NULL,ram[RAM_SIZE];
  uc_engine *uc=NULL;
  if(argc!=2){fprintf(stderr,"Usage: %s /private/path/to/original_ROM\n",argv[0]);return 2;}
  FILE *f=fopen(argv[1],"rb");if(!f){perror(argv[1]);return 2;}
  rom=malloc(ROM_BYTES);
  if(!rom||fread(rom,1,ROM_BYTES,f)!=ROM_BYTES||fgetc(f)!=EOF){
    fprintf(stderr,"ROM must be exactly 2 MiB\n");fclose(f);free(rom);return 2;
  }fclose(f);
  if(!zt_test_is_exact_retail_rom(rom,ROM_BYTES)){
    fputs("Unrecognized retail ROM SHA-256: refusing differential test\n",stderr);
    free(rom);return 2;
  }
  if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open Unicorn M68K")||
     !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"select real Motorola 68000")||
     !ok(uc_mem_map(uc,0x0,0x20000,UC_PROT_ALL),"map ROM")||
     !ok(uc_mem_map(uc,RAM_BASE,RAM_SIZE,UC_PROT_ALL),"map RAM")||
     !ok(uc_mem_write(uc,START,rom+START,STOP-START),"install exact original ROM code")){
    free(rom);if(uc)uc_close(uc);return 3;
  }free(rom);
  /* Include all five return categories in deterministic boundary cases. */
  for(unsigned i=0;i<sizeof(bounds)/sizeof(bounds[0]);i++){
    for(unsigned j=0;j<sizeof(bounds)/sizeof(bounds[0]);j++){
      uint16_t a=bounds[i],b=bounds[j];
      for(unsigned k=0;k<4;k++){
        uint16_t c=bounds[(i+j+k*3u)%12u],d=bounds[(2u*i+j+k*5u)%12u];
        for(unsigned z=0;z<RAM_SIZE;z++)ram[z]=(uint8_t)(rnd_next()>>24);
        if(!test_one(uc,ram,cases++,a,b,c,d,classes)){uc_close(uc);return 4;}
      }
    }
  }
  for(unsigned i=0;i<2500u;i++){
    uint16_t a=(uint16_t)rnd_next(),b=(uint16_t)rnd_next();
    uint16_t c=(uint16_t)rnd_next(),d=(uint16_t)rnd_next();
    if(i%5u==0u){a&=127u;b&=127u;c&=255u;d&=255u;}
    if(i%5u==1u){a&=32767u;b&=32767u;c&=32767u;d|=0x8000u;}
    for(unsigned z=0;z<RAM_SIZE;z++)ram[z]=(uint8_t)(rnd_next()>>24);
    if(!test_one(uc,ram,cases++,a,b,c,d,classes)){uc_close(uc);return 5;}
  }
  uc_close(uc);
  for(unsigned i=1;i<=5;i++)if(!classes[i]){
    fprintf(stderr,"Missing coverage for R59 result %u\n",i);return 6;
  }
  printf("PASS original ROM D5CE..D609 versus R59 C: %u cases, 5 result paths, full 64 KiB RAM state per case\n",cases);
  for(unsigned i=1;i<=5;i++)printf("  result %u: %u cases\n",i,classes[i]);
  return 0;
}
