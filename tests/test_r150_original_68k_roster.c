/* Developer-only exact-retail-ROM original M68000 check for $FC0 prefix.
 * Unicorn is a test-only dependency and is never linked into the game. */
#include "native_new_game_roster_r150.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define RETAIL_BYTES 0x200000u
#define RAM 0xff0000u
#define SP 0xff7efcu
#define END 0x1ffffeu
#define START 0x000fc0u
typedef struct {uint8_t ram[65536];} Ref;
static uint8_t br8(void *ctx,uint32_t a){return ((Ref*)ctx)->ram[a&0xffffu];}
static uint16_t br16(void *ctx,uint32_t a){return (uint16_t)(((uint16_t)br8(ctx,a)<<8u)|br8(ctx,a+1u));}
static uint32_t br32(void *ctx,uint32_t a){return ((uint32_t)br16(ctx,a)<<16u)|br16(ctx,a+2u);}
static void bw8(void *ctx,uint32_t a,uint8_t v){((Ref*)ctx)->ram[a&0xffffu]=v;}
static void bw16(void *ctx,uint32_t a,uint16_t v){bw8(ctx,a,(uint8_t)(v>>8u));bw8(ctx,a+1u,(uint8_t)v);}
static void bw32(void *ctx,uint32_t a,uint32_t v){bw16(ctx,a,(uint16_t)(v>>16u));bw16(ctx,a+2u,(uint16_t)v);}
static void set32(uint8_t *ram,uint32_t at,uint32_t v){ram[at]=(uint8_t)(v>>24u);ram[at+1u]=(uint8_t)(v>>16u);ram[at+2u]=(uint8_t)(v>>8u);ram[at+3u]=(uint8_t)v;}
static int ok(uc_err e,const char*what){if(e==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",what,uc_strerror(e));return 0;}
int main(int argc,char**argv){
    Ref *orig=calloc(1,sizeof(*orig)),*nat=calloc(1,sizeof(*nat));
    uint8_t*rom=malloc(RETAIL_BYTES);
    uc_engine *uc=NULL;FILE*f;
    unsigned checks=0u;
    if(argc!=2||!orig||!nat||!rom)return 2;
    f=fopen(argv[1],"rb");if(!f)return 2;
    if(fread(rom,1,RETAIL_BYTES,f)!=RETAIL_BYTES || fgetc(f)!=EOF ||
       !zt_test_is_exact_retail_rom(rom,RETAIL_BYTES))return 2;
    fclose(f);
    if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open")||
       !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"model")||
       !ok(uc_mem_map(uc,0,RETAIL_BYTES,UC_PROT_ALL),"ROM")||
       !ok(uc_mem_map(uc,RAM,0x10000u,UC_PROT_ALL),"RAM")||
       !ok(uc_mem_write(uc,0,rom,RETAIL_BYTES),"ROM bytes"))return 3;
    for(unsigned mode=0u;mode<3u;mode++)for(unsigned variant=0u;variant<5u;variant++){
        uint32_t a6=0xff8000u,sp=SP,pc=0u;
        uint16_t sr=0x2300u;
        ZTBus bus={nat,br8,br16,br32,bw8,bw16,bw32,NULL};
        memset(orig->ram,0,sizeof(orig->ram));
        orig->ram[0x06dcu]=(uint8_t)(mode>>8u);
        orig->ram[0x06ddu]=(uint8_t)mode;
        orig->ram[0x28fbu]=(uint8_t)(variant*11u);
        orig->ram[0x2732u]=0x55u;
        for(unsigned i=0u;i<5u;i++)orig->ram[0x28ecu+i]=(uint8_t)(i+variant+2u);
        set32(orig->ram,SP&0xffffu,END);
        memcpy(nat->ram,orig->ram,sizeof(orig->ram));
        if(!ok(uc_mem_write(uc,RAM,orig->ram,sizeof(orig->ram)),"RAM init")||
           !ok(uc_reg_write(uc,UC_M68K_REG_SR,&sr),"SR")||
           !ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"SP")||
           !ok(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
           !ok(uc_emu_start(uc,START,END,0,2000000u),"original FC0")||
           !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC")||
           !ok(uc_mem_read(uc,RAM,orig->ram,sizeof(orig->ram)),"RAM final"))return 3;
        int result=zt_native_new_game_roster_fc0(&bus);
        if(pc!=END || result!=(mode==0?1:0))return 4;
        for(unsigned i=0x28ecu;i<=0x28fcu;i++){
            if(orig->ram[i]!=nat->ram[i]){
                fprintf(stderr,"ORIGINAL DIFF mode=%u variant=%u at RAM %04x %02x/%02x\n",
                       mode,variant,i,orig->ram[i],nat->ram[i]);return 4;
            }
        }
        if(orig->ram[0x2732u]!=nat->ram[0x2732u])return 4;
        if(mode!=0u&&memcmp(orig->ram,nat->ram,sizeof(orig->ram))!=0){
            fprintf(stderr,"FULL RAM DIFF mode %u variant %u\n",mode,variant);
            return 4;
        }
        checks++;
    }
    printf("PASS original $FC0 M68000 native new-game roster comparisons: %u (10 full-RAM, 5 prefix-only; password decoder remains pending)\n",checks);
    uc_close(uc);free(orig);free(nat);free(rom);return 0;
}
