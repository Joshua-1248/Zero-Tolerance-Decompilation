/* Original $0C6520-$0C6684 vs native C, M68000-only developer-side check.
 * Requires the user's verified ROM and a separate Unicorn library. Neither
 * cartridge data nor a CPU interpreter is part of the native executable. */
#include "native_original_builder_r144.h"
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
#define START 0x0c6520u
#define MAX_WRITES 40000u
typedef struct {const uint8_t *rom; uint8_t ram[65536]; uint64_t digest;unsigned events;unsigned bad;} State;
static void add(State*s,uint32_t a,uint32_t v,unsigned sz){
    if(++s->events>MAX_WRITES|| (a!=VDP && a!=CTRL)){s->bad++;return;}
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
    const uint16_t shifts[]={0u,1u,255u,511u,512u,1023u,0xabcdu};
    State *ref=calloc(1,sizeof(*ref)),*nat=calloc(1,sizeof(*nat));
    uint8_t *rom=malloc(RL); uc_engine*uc=NULL;uc_hook wh; FILE *f;unsigned cases=0u;
    if(argc!=2||!ref||!nat||!rom)return 2;
    f=fopen(argv[1],"rb"); if(!f)return 2;
    if(fread(rom,1,RL,f)!=RL||fgetc(f)!=EOF||!zt_test_is_exact_retail_rom(rom,RL))return 2;
    fclose(f);ref->rom=nat->rom=rom;
    if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open")||
       !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"cpu")||
       !ok(uc_mem_map(uc,0,RL,UC_PROT_ALL),"ROM")||
       !ok(uc_mem_map(uc,RAM,0x10000u,UC_PROT_ALL),"RAM")||
       !ok(uc_mem_map(uc,VDP,0x1000u,UC_PROT_ALL),"VDP")||
       !ok(uc_mem_write(uc,0,rom,RL),"ROM data")||
       !ok(uc_hook_add(uc,&wh,UC_HOOK_MEM_WRITE,(uc_cb_hookmem_t)hook,ref,VDP,VDP+7u),"hook"))return 3;
    for(unsigned c=0;c<sizeof(shifts)/sizeof(shifts[0]);c++){
        uint32_t a6=0xff8000u,sp=SP-4u,pc=0u;
        uint16_t sr=0x2300u;
        ZTBus bus={nat,rd8,rd16,rd32,wr8,wr16,wr32,NULL};
        memset(ref->ram,0,sizeof(ref->ram));memset(nat->ram,0,sizeof(nat->ram));
        ref->digest=nat->digest=UINT64_C(0xcbf29ce484222325);
        ref->events=nat->events=ref->bad=nat->bad=0;
        be16(ref->ram,0xff2706u,shifts[c]);
        be32(ref->ram,SP-4u,RET);
        be32(ref->ram,0xff06f2u,0x78000002u);
        memcpy(nat->ram,ref->ram,sizeof(ref->ram));
        if(!ok(uc_mem_write(uc,RAM,ref->ram,sizeof(ref->ram)),"init RAM")||
           !ok(uc_reg_write(uc,UC_M68K_REG_SR,&sr),"SR")||
           !ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7")||
           !ok(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
           !ok(uc_emu_start(uc,START,RET,0,10000000u),"orig builder")||
           !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"end PC")||
           !ok(uc_mem_read(uc,RAM,ref->ram,sizeof(ref->ram)),"read RAM"))return 3;
        int n=zt_native_original_builder_c6520(&bus);
        if(n!=0||pc!=RET||ref->bad||nat->bad||ref->digest!=nat->digest||ref->events!=nat->events||
           memcmp(ref->ram+0x776,nat->ram+0x776,128u)||
           memcmp(ref->ram+0x26f6,nat->ram+0x26f6,10u)){
          fprintf(stderr,"R144 mismatch shift %x n=%d pc=%x bad=%u/%u ev=%u/%u digest=%016llx/%016llx ram=%d/%d\n",
                  shifts[c],n,pc,ref->bad,nat->bad,ref->events,nat->events,
                  (unsigned long long)ref->digest,(unsigned long long)nat->digest,
                  memcmp(ref->ram+0x776,nat->ram+0x776,128u),
                  memcmp(ref->ram+0x26f6,nat->ram+0x26f6,10u));return 4;
        }
        printf("PASS shift=%04x, %u original VDP writes\n",shifts[c],ref->events);
        cases++;
    }
    printf("PASS R144 original 68000 menu builder %u full transfers, VDP/RAM comparisons\n",cases);
    uc_close(uc);free(ref);free(nat);free(rom);return 0;
}
