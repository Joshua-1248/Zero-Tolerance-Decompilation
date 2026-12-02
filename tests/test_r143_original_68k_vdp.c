/* Original Motorola 68000 $1F578 / $1F610 / $1F62C VDP writes.
 * ROM is developer-supplied at test time and not part of release output. */
#include "native_original_vdp_setup_r143.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define ROMLEN 0x200000u
#define RAM 0xFF0000u
#define VDP 0xC00000u
#define CTRL 0xC00004u
#define SP 0xFF7000u
#define RET 0x1FFFFEu
typedef struct {const uint8_t*rom;uint8_t ram[65536];uint64_t digest;unsigned events;} State;
static void event(State*s,uint32_t a,uint32_t val,unsigned size){
    s->digest=(s->digest * UINT64_C(0x100000001B3)) ^ ((uint64_t)a<<20) ^ ((uint64_t)val<<1) ^ size;
    ++s->events;
}
static uint8_t r8(void*ctx,uint32_t a){State*s=ctx;return a<ROMLEN?s->rom[a]:s->ram[a&65535u];}
static uint16_t r16(void*ctx,uint32_t a){return (uint16_t)((uint16_t)r8(ctx,a)<<8u|r8(ctx,a+1u));}
static uint32_t r32(void*ctx,uint32_t a){return (uint32_t)r16(ctx,a)<<16u|r16(ctx,a+2u);}
static void w8(void*ctx,uint32_t a,uint8_t n){State*s=ctx;s->ram[a&65535u]=n;}
static void w16(void*ctx,uint32_t a,uint16_t v){if(a==VDP||a==CTRL){event(ctx,a,v,2);return;}w8(ctx,a,(uint8_t)(v>>8u));w8(ctx,a+1u,(uint8_t)v);}
static void w32(void*ctx,uint32_t a,uint32_t v){if(a==VDP||a==CTRL){event(ctx,a,v,4);return;}w16(ctx,a,(uint16_t)(v>>16u));w16(ctx,a+2u,(uint16_t)v);}
static void hook(uc_engine*uc,uc_mem_type type,uint64_t a,int size,int64_t val,void*arg){(void)uc;(void)type;if(a==VDP||a==CTRL)event(arg,(uint32_t)a,(uint32_t)val,(unsigned)size);}
static int ok(uc_err err,const char*msg){if(err==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",msg,uc_strerror(err));return 0;}
static void set16(uint8_t*r,uint32_t a,uint16_t v){r[a&65535u]=(uint8_t)(v>>8u);r[(a+1u)&65535u]=(uint8_t)v;}
int main(int argc,char**argv){
    static const uint32_t pcs[]={0x01F578u,0x01F610u,0x01F62Cu};
    uint8_t*rom=malloc(ROMLEN);State*ref=calloc(1,sizeof(*ref)),*nat=calloc(1,sizeof(*nat));
    uc_engine*uc=NULL;uc_hook wh;FILE*f;unsigned cases=0;
    if(argc!=2||!rom||!ref||!nat)return 2;
    f=fopen(argv[1],"rb");if(!f)return 2;
    if(fread(rom,1,ROMLEN,f)!=ROMLEN||fgetc(f)!=EOF||!zt_test_is_exact_retail_rom(rom,ROMLEN))return 2;
    fclose(f);ref->rom=nat->rom=rom;
    if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open")||
       !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"M68000")||
       !ok(uc_mem_map(uc,0,ROMLEN,UC_PROT_ALL),"ROM")||
       !ok(uc_mem_map(uc,RAM,65536u,UC_PROT_ALL),"RAM")||
       !ok(uc_mem_map(uc,VDP,0x1000u,UC_PROT_ALL),"VDP")||
       !ok(uc_mem_write(uc,0,rom,ROMLEN),"ROM image")||
       !ok(uc_hook_add(uc,&wh,UC_HOOK_MEM_WRITE,(void*)hook,ref,VDP,VDP+8u),"hook"))return 3;
    for(unsigned k=0;k<3u;k++)for(unsigned variant=0;variant<2u;variant++){
        uint32_t sp=SP-4u,pc=0,a6=0xFF8000u;
        uint16_t sr=0x2300u;
        ZTBus b={nat,r8,r16,r32,w8,w16,w32,NULL};
        memset(ref->ram,0,sizeof(ref->ram));
        set16(ref->ram,SP-4u,(uint16_t)(RET>>16));set16(ref->ram,SP-2u,(uint16_t)RET);
        set16(ref->ram,0xFF291Cu,variant?0x2100u:0u);
        memcpy(nat->ram,ref->ram,sizeof(ref->ram));
        ref->digest=nat->digest=0u;ref->events=nat->events=0u;
        if(!ok(uc_mem_write(uc,RAM,ref->ram,sizeof(ref->ram)),"RAM init")||
           !ok(uc_reg_write(uc,UC_M68K_REG_SR,&sr),"SR")||
           !ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7")||
           !ok(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
           !ok(uc_emu_start(uc,pcs[k],RET,0,200000u),"original $1F5xx")||
           !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC")||
           !ok(uc_mem_read(uc,RAM,ref->ram,sizeof(ref->ram)),"RAM out"))return 3;
        if(pc!=RET||zt_native_original_vdp_setup_r143(&b,pcs[k])!=0||ref->digest!=nat->digest||ref->events!=nat->events ||r32(ref,0xFF06F2u)!=r32(nat,0xFF06F2u)){
            fprintf(stderr,"mismatch pc=%x variant=%u orig_pc=%x event %u/%u digest %llx/%llx RAM %x/%x\n",pcs[k],variant,pc,ref->events,nat->events,(unsigned long long)ref->digest,(unsigned long long)nat->digest,r32(ref,0xFF06F2u),r32(nat,0xFF06F2u));return 4;
        }
        cases++;
    }
    printf("PASS R143 original $1F578/$1F610/$1F62C VDP writes/RAM %u M68000 comparisons\n",cases);
    uc_close(uc);free(rom);free(ref);free(nat);return 0;
}
