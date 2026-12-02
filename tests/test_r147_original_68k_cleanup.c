/* Developer-only original-68000 ROM comparison for $C6A50 -> $1F6FE/$1F750.
 * Unicorn is a test reference and is never linked into game executables. */
#include "native_original_menu_anim_r147.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define RL 0x200000u
#define RAM 0xff0000u
#define VDP 0xc00000u
#define CTRL 0xc00004u
#define SP 0xff7e00u
#define RET 0x1ffffeu
#define START 0x0c6a50u
typedef struct {const uint8_t *rom; uint8_t ram[65536]; uint64_t digest;unsigned events,bad;} State;
static void add(State*s,uint32_t a,uint32_t v,unsigned sz){
    if(++s->events>50000u || (a!=VDP && a!=CTRL)){s->bad++;return;}
    uint64_t datum=((uint64_t)a<<32u)|v;
    s->digest=(s->digest^datum)*UINT64_C(0x100000001b3);
    s->digest=(s->digest^sz)*UINT64_C(0x100000001b3);
}
static uint8_t rd8(void*ctx,uint32_t a){State*s=ctx;a&=0xffffffu;return a<RL?s->rom[a]:s->ram[a&65535u];}
static uint16_t rd16(void*ctx,uint32_t a){return (uint16_t)((uint16_t)rd8(ctx,a)<<8u|rd8(ctx,a+1u));}
static uint32_t rd32(void*ctx,uint32_t a){return ((uint32_t)rd16(ctx,a)<<16u)|rd16(ctx,a+2u);}
static void wr8(void*ctx,uint32_t a,uint8_t x){((State*)ctx)->ram[a&65535u]=x;}
static void wr16(void*ctx,uint32_t a,uint16_t x){if(a==VDP||a==CTRL){add(ctx,a,x,2u);return;}wr8(ctx,a,(uint8_t)(x>>8u));wr8(ctx,a+1u,(uint8_t)x);}
static void wr32(void*ctx,uint32_t a,uint32_t x){if(a==VDP||a==CTRL){add(ctx,a,x,4u);return;}wr16(ctx,a,(uint16_t)(x>>16u));wr16(ctx,a+2u,(uint16_t)x);}
static void hook(uc_engine*uc,uc_mem_type t,uint64_t a,int sz,int64_t v,void*ctx){(void)uc;(void)t;add(ctx,(uint32_t)a,(uint32_t)v,(unsigned)sz);}
static void be16(uint8_t *r,uint32_t a,uint16_t x){r[a&65535u]=(uint8_t)(x>>8u);r[(a+1u)&65535u]=(uint8_t)x;}
static void be32(uint8_t *r,uint32_t a,uint32_t x){be16(r,a,(uint16_t)(x>>16u));be16(r,a+2u,(uint16_t)x);}
static int ok(uc_err e,const char*msg){if(e==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",msg,uc_strerror(e));return 0;}
int main(int argc,char**argv){
    State *ref=calloc(1,sizeof(*ref)),*nat=calloc(1,sizeof(*nat));
    uint8_t *rom=malloc(RL); uc_engine*uc=NULL; uc_hook wh;FILE*f;unsigned cases=0;
    if(argc!=2||!ref||!nat||!rom)return 2;
    f=fopen(argv[1],"rb");if(!f)return 2;
    if(fread(rom,1,RL,f)!=RL||fgetc(f)!=EOF||!zt_test_is_exact_retail_rom(rom,RL))return 2;
    fclose(f);ref->rom=nat->rom=rom;
    if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open")||
       !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"cpu")||
       !ok(uc_mem_map(uc,0,RL,UC_PROT_ALL),"ROM")||
       !ok(uc_mem_map(uc,RAM,0x10000u,UC_PROT_ALL),"RAM")||
       !ok(uc_mem_map(uc,VDP,0x1000u,UC_PROT_ALL),"VDP")||
       !ok(uc_mem_write(uc,0,rom,RL),"ROM data")||
       !ok(uc_hook_add(uc,&wh,UC_HOOK_MEM_WRITE,(uc_cb_hookmem_t)hook,ref,VDP,VDP+7u),"hook"))return 3;
    for(unsigned choice=0u;choice<4u;choice++)for(unsigned mode=0u;mode<2u;mode++){
        uint32_t a6=0xff8000u,sp=SP-4u,pc=0u;
        uint16_t sr=0x2300u;
        uint32_t d0=choice==0u?0x78680002u:choice==1u?0x78680080u:choice==2u?0x786800ffu:0x7868ffffu;
        uint32_t d2=256u;
        ZTBus bus={nat,rd8,rd16,rd32,wr8,wr16,wr32,NULL};
        memset(ref->ram,0,sizeof(ref->ram));memset(nat->ram,0,sizeof(nat->ram));
        ref->digest=nat->digest=UINT64_C(0xcbf29ce484222325);
        ref->events=nat->events=ref->bad=nat->bad=0u;
        be16(ref->ram,0xff2704u,mode?0xe082u:0xf082u);
        be32(ref->ram,SP-4u,RET);
        memcpy(nat->ram,ref->ram,sizeof(ref->ram));
        if(!ok(uc_mem_write(uc,RAM,ref->ram,sizeof(ref->ram)),"RAM init")||
           !ok(uc_reg_write(uc,UC_M68K_REG_SR,&sr),"SR")||
           !ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7")||
           !ok(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
           !ok(uc_reg_write(uc,UC_M68K_REG_D0,&d0),"D0")||
           !ok(uc_reg_write(uc,UC_M68K_REG_D2,&d2),"D2")||
           !ok(uc_emu_start(uc,START,RET,0,500000u),"original C6A50")||
           !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC")||
           !ok(uc_mem_read(uc,RAM,ref->ram,sizeof(ref->ram)),"RAM read"))return 3;
        int n=zt_native_original_menu_cleanup_c6a50(&bus,d0,(uint16_t)d2);
        if(n!=0||pc!=RET||ref->bad||nat->bad||ref->events!=nat->events||ref->digest!=nat->digest||
           rd16(ref,0xff2704u)!=rd16(nat,0xff2704u)){
            fprintf(stderr,"DIFF choice=%u mode=%u native=%d end=%x events=%u/%u digest=%016llx/%016llx mode=%x/%x\n",
                choice,mode,n,pc,ref->events,nat->events,
                (unsigned long long)ref->digest,(unsigned long long)nat->digest,
                rd16(ref,0xff2704u),rd16(nat,0xff2704u));return 4;
        }
        cases++;
    }
    printf("PASS R147 original-M68000 $C6A50 menu plane cleanup: %u full VDP-stream and RAM comparisons\n",cases);
    uc_close(uc);free(ref);free(nat);free(rom);return 0;
}
