/* Developer-only exact original Genesis Motorola 68000 vs native-C $01F85E.
 * Cartridge ROM and Unicorn are NOT linked to, nor bundled with, the game. */
#include "native_original_palette_r145.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define RL 0x200000u
#define RAM 0xff0000u
#define PORT 0xc00000u
#define CTRL 0xc00004u
#define SP 0xff7e00u
#define RET 0x1ffffeu
#define START 0x01f85eu
#define FRAME_PC 0x01f606u

typedef struct {const uint8_t*rom;uint8_t ram[65536];unsigned events;uint64_t digest;unsigned bad,frames;} State;
static void add(State*s,uint32_t a,uint32_t v,unsigned sz){
 if(a!=PORT&&a!=CTRL){s->bad++;return;}
 s->events++;
 uint64_t q=((uint64_t)a<<32)|v;
 s->digest=(s->digest^q)*UINT64_C(0x100000001b3);
 s->digest=(s->digest^sz)*UINT64_C(0x100000001b3);
}
static uint8_t rd8(void*ctx,uint32_t a){State*s=ctx;a&=0xffffffu;return a<RL?s->rom[a]:s->ram[a&65535u];}
static uint16_t rd16(void*ctx,uint32_t a){return (uint16_t)(((uint16_t)rd8(ctx,a)<<8u)|rd8(ctx,a+1u));}
static uint32_t rd32(void*ctx,uint32_t a){return ((uint32_t)rd16(ctx,a)<<16u)|rd16(ctx,a+2u);}
static void wr8(void*ctx,uint32_t a,uint8_t v){State*s=ctx;s->ram[a&65535u]=v;}
static void wr16(void*ctx,uint32_t a,uint16_t v){if(a==PORT||a==CTRL){add(ctx,a,v,2u);return;}wr8(ctx,a,(uint8_t)(v>>8));wr8(ctx,a+1u,(uint8_t)v);}
static void wr32(void*ctx,uint32_t a,uint32_t v){if(a==PORT||a==CTRL){add(ctx,a,v,4u);return;}wr16(ctx,a,(uint16_t)(v>>16));wr16(ctx,a+2u,(uint16_t)v);}
static void behook(uc_engine*uc,uc_mem_type type,uint64_t a,int size,int64_t val,void*ctx){
 (void)uc;(void)type;add(ctx,(uint32_t)a,(uint32_t)val,(unsigned)size);
}
static void setword(uint8_t *ram,uint32_t a,uint16_t w){ram[a&65535u]=(uint8_t)(w>>8u);ram[(a+1u)&65535u]=(uint8_t)w;}
static void setlong(uint8_t *ram,uint32_t a,uint32_t w){setword(ram,a,(uint16_t)(w>>16u));setword(ram,a+2u,(uint16_t)w);}
static void codehook(uc_engine *uc,uint64_t pc,uint32_t size,void*ctx){
 State*s=ctx;(void)size;
 if(pc==FRAME_PC){
   uint16_t n=(uint16_t)(rd16(s,RAM)+4u);
   uint8_t b[2]={(uint8_t)(n>>8u),(uint8_t)n};
   if(uc_mem_write(uc,RAM,b,2u)!=UC_ERR_OK){s->bad++;return;}
   setword(s->ram,RAM,n);
   s->frames+=4u;
 }
}
static int step(void*ctx,const ZTBus*b){
 State*s=ctx;setword(s->ram,RAM,(uint16_t)(rd16(s,RAM)+1u));
 (void)b;s->frames++;return 0;
}
static int ok(uc_err e,const char*msg){if(e==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",msg,uc_strerror(e));return 0;}
int main(int argc,char**argv){
 State*ref=calloc(1,sizeof(*ref)),*nat=calloc(1,sizeof(*nat));
 uint8_t*rom=malloc(RL);uc_engine*uc=NULL;uc_hook wh,ch;FILE*f;unsigned total=0;
 if(argc!=2||!ref||!nat||!rom)return 2;
 f=fopen(argv[1],"rb");if(!f)return 2;
 if(fread(rom,1,RL,f)!=RL||fgetc(f)!=EOF||!zt_test_is_exact_retail_rom(rom,RL))return 2;
 fclose(f);ref->rom=nat->rom=rom;
 if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open")||
    !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"CPU")||
    !ok(uc_mem_map(uc,0,RL,UC_PROT_ALL),"ROM")||
    !ok(uc_mem_map(uc,RAM,0x10000u,UC_PROT_ALL),"RAM")||
    !ok(uc_mem_map(uc,PORT,0x1000u,UC_PROT_ALL),"VDP")||
    !ok(uc_mem_write(uc,0,rom,RL),"ROM bytes")||
    !ok(uc_hook_add(uc,&wh,UC_HOOK_MEM_WRITE,(void*)behook,ref,PORT,CTRL+4u),"VDP hook")||
    !ok(uc_hook_add(uc,&ch,UC_HOOK_CODE,(void*)codehook,ref,FRAME_PC,FRAME_PC),"frame hook"))return 3;
 for(unsigned scenario=0;scenario<6u;scenario++){
   uint32_t a6=0xff8000u,sp=SP-4u,a0=0xff0776u,d1=4u,pc=0u;
   uint16_t sr=0x2300u;
   ZTBus bus={nat,rd8,rd16,rd32,wr8,wr16,wr32,NULL};
   memset(ref->ram,0,sizeof(ref->ram));
   ref->bad=nat->bad=0;
   ref->digest=nat->digest=UINT64_C(0xcbf29ce484222325);
   ref->events=nat->events=ref->frames=nat->frames=0;
   setlong(ref->ram,SP-4u,RET);
   for(unsigned i=0;i<64u;i++){
      unsigned r=(scenario==0)?7u:(scenario==1)?0u:(i+scenario*2u)%8u;
      unsigned g=(scenario==0)?7u:(scenario==1)?0u:(i*3u+scenario)%8u;
      unsigned b=(scenario==0)?7u:(scenario==1)?0u:(i*5u+scenario*3u)%8u;
      setword(ref->ram,0xff0776u+i*2u,(uint16_t)((r<<9u)|(g<<5u)|(b<<1u)));
   }
   memcpy(nat->ram,ref->ram,sizeof(ref->ram));
   if(!ok(uc_mem_write(uc,RAM,ref->ram,sizeof(ref->ram)),"RAM start")||
      !ok(uc_reg_write(uc,UC_M68K_REG_SR,&sr),"SR")||
      !ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7")||
      !ok(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
      !ok(uc_reg_write(uc,UC_M68K_REG_A0,&a0),"A0")||
      !ok(uc_reg_write(uc,UC_M68K_REG_D1,&d1),"D1")||
      !ok(uc_emu_start(uc,START,RET,0,1000000u),"original palette")||
      !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"final PC")||
      !ok(uc_mem_read(uc,RAM,ref->ram,sizeof(ref->ram)),"final RAM"))return 3;
   unsigned frames=0u,updates=0u;
   int native=zt_native_original_palette_1f85e(&bus,a0,(uint16_t)d1,step,nat,&frames,&updates);
   if(native!=0||pc!=RET||ref->bad||nat->bad||ref->events!=nat->events||
      ref->digest!=nat->digest||memcmp(ref->ram+0x06F6u,nat->ram+0x06F6u,128u)!=0||
      ref->frames!=nat->frames||frames!=ref->frames){
     for(unsigned z=0;z<128u;z++)if(ref->ram[0x06F6u+z]!=nat->ram[0x06F6u+z]){fprintf(stderr,"RAM first mismatch at offset %u: orig %02x native %02x\n",z,ref->ram[0x06F6u+z],nat->ram[0x06F6u+z]);break;}
     fprintf(stderr,"DIFF scenario=%u native=%d pc=%x events=%u/%u hash=%llx/%llx frames=%u/%u bad=%u/%u\n",
       scenario,native,pc,ref->events,nat->events,(unsigned long long)ref->digest,
       (unsigned long long)nat->digest,ref->frames,nat->frames,ref->bad,nat->bad);
     return 4;
   }
   total++;
 }
 printf("PASS R145 $01F85E original-M68000 vs native C: %u ROM-backed palette/frame/VDP scenarios\n",total);
 uc_close(uc);free(ref);free(nat);free(rom);return 0;
}
