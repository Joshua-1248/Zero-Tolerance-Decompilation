/* Original retail ROM M68000 $000BAE vs native C. Developer only. */
#include "native_original_mode_r143.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define ROMLEN 0x200000u
#define RAM 0xFF0000u
#define SP 0xFF7000u
#define RETURN 0x1FFFFEu
#define VDP 0xC00000u
#define CTRL 0xC00004u
#define START 0x000BAEu
typedef struct {uint32_t address,data;unsigned size;} Event;
typedef struct {const uint8_t *rom;uint8_t ram[65536];Event e[270];unsigned events;} State;
static void add(State*s,uint32_t a,uint32_t v,unsigned n){if(s->events<270u)s->e[s->events++]=(Event){a,v,n};else abort();}
static uint8_t rd8(void*ctx,uint32_t a){State*s=ctx;return a<ROMLEN?s->rom[a]:s->ram[a&65535u];}
static uint16_t rd16(void*ctx,uint32_t a){return (uint16_t)((uint16_t)rd8(ctx,a)<<8u|rd8(ctx,a+1u));}
static uint32_t rd32(void*ctx,uint32_t a){return (uint32_t)rd16(ctx,a)<<16u|rd16(ctx,a+2u);}
static void wr8(void*ctx,uint32_t a,uint8_t n){State*s=ctx;s->ram[a&65535u]=n;}
static void wr16(void*ctx,uint32_t a,uint16_t n){if(a==VDP||a==CTRL){add(ctx,a,n,2);return;}wr8(ctx,a,(uint8_t)(n>>8));wr8(ctx,a+1u,(uint8_t)n);}
static void wr32(void*ctx,uint32_t a,uint32_t n){if(a==VDP||a==CTRL){add(ctx,a,n,4);return;}wr16(ctx,a,(uint16_t)(n>>16));wr16(ctx,a+2u,(uint16_t)n);}
static void hook(uc_engine *uc,uc_mem_type type,uint64_t a,int size,int64_t val,void*arg){(void)uc;(void)type;if(a==VDP||a==CTRL)add(arg,(uint32_t)a,(uint32_t)val,(unsigned)size);}
static int ok(uc_err err,const char*label){if(err==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",label,uc_strerror(err));return 0;}
static void set16(uint8_t*ram,unsigned addr,uint16_t n){ram[addr&65535u]=(uint8_t)(n>>8u);ram[(addr+1u)&65535u]=(uint8_t)n;}
int main(int argc,char**argv){
  static const uint32_t sources[]={0x2072u,0x2172u,0x20F2u,0x21F2u};
  static const uint32_t counts[]={0u,1u,15u,31u,63u,127u};
  uint8_t*rom=malloc(ROMLEN);State*ref=calloc(1,sizeof(*ref)),*nat=calloc(1,sizeof(*nat));uc_engine*uc=NULL;uc_hook wh;FILE*f;unsigned ncases=0;
  if(argc!=2||!rom||!ref||!nat)return 2;
  f=fopen(argv[1],"rb");if(!f)return 2;
  if(fread(rom,1,ROMLEN,f)!=ROMLEN||fgetc(f)!=EOF||!zt_test_is_exact_retail_rom(rom,ROMLEN))return 2;
  fclose(f);ref->rom=nat->rom=rom;
  if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open")||
     !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"CPU")||
     !ok(uc_mem_map(uc,0,ROMLEN,UC_PROT_ALL),"ROM map")||
     !ok(uc_mem_map(uc,RAM,sizeof(ref->ram),UC_PROT_ALL),"RAM map")||
     !ok(uc_mem_map(uc,VDP,0x1000u,UC_PROT_ALL),"VDP map")||
     !ok(uc_mem_write(uc,0,rom,ROMLEN),"ROM write")||
     !ok(uc_hook_add(uc,&wh,UC_HOOK_MEM_WRITE,(void*)hook,ref,VDP,VDP+8u),"write hook"))return 3;
  for(unsigned source=0;source<sizeof(sources)/sizeof(sources[0]);source++)
  for(unsigned i=0;i<sizeof(counts)/sizeof(counts[0]);i++) {
    uint32_t a0=sources[source],d0=0xABCD0000u|counts[i],a6=0xFF8000u,sp=SP-4u,pc=0;
    uint32_t got_a0=0,got_d0=0;uint16_t sr=0x2300u;
    ZT44MenuRegs regs={0};ZTBus bus={nat,rd8,rd16,rd32,wr8,wr16,wr32,NULL};
    memset(ref->ram,0,sizeof(ref->ram));memset(nat->ram,0,sizeof(nat->ram));
    ref->events=nat->events=0u;
    set16(ref->ram,SP-4u,(uint16_t)(RETURN>>16));set16(ref->ram,SP-2u,(uint16_t)RETURN);
    if(!ok(uc_mem_write(uc,RAM,ref->ram,sizeof(ref->ram)),"RAM")||
       !ok(uc_reg_write(uc,UC_M68K_REG_SR,&sr),"SR")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A0,&a0),"A0")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D0,&d0),"D0")||
       !ok(uc_emu_start(uc,START,RETURN,0,1000),"68000 $BAE")||
       !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A0,&got_a0),"final A0")||
       !ok(uc_reg_read(uc,UC_M68K_REG_D0,&got_d0),"final D0"))return 3;
    regs.a0=a0;regs.d0=d0;
    if(pc!=RETURN||zt_native_original_cram_bae(&bus,&regs)!=0||got_a0!=regs.a0||got_d0!=regs.d0||ref->events!=nat->events){
      fprintf(stderr,"mismatch src=%x count=%u pc=%x A0 %x/%x D0 %x/%x events %u/%u\n",a0,counts[i],pc,got_a0,regs.a0,got_d0,regs.d0,ref->events,nat->events);return 4;
    }
    for(unsigned j=0;j<ref->events;j++) if(ref->e[j].address!=nat->e[j].address||ref->e[j].data!=nat->e[j].data||ref->e[j].size!=nat->e[j].size){
      fprintf(stderr,"VDP mismatch at %u\n",j);return 4;
    }
    ncases++;
  }
  printf("PASS R143 $000BAE original M68000 vs native C %u ROM-backed palette scenarios\n",ncases);
  uc_close(uc);free(rom);free(ref);free(nat);return 0;
}
