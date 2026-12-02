/* Original retail 68000 $00D674..$00D699 versus manual native C.
 * Reference-only: Unicorn is never used by the PC runtime. This is an
 * isolated instruction comparison, NOT proof the path executed in gameplay.
 */
#include "native_raster_r59_slope.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RAM_BASE UINT32_C(0x00FF0000)
#define RAM_SIZE 65536u
#define START UINT32_C(0x0000D674)
#define END UINT32_C(0x0000D69A)
#define ROM_SIZE (2u*1024u*1024u)
#define STACK UINT32_C(0x00FF7000)
static uint32_t random_seed=UINT32_C(0xD674D69A);
static uint32_t rnd(void) {
    random_seed=random_seed*UINT32_C(1664525)+UINT32_C(1013904223);
    return random_seed;
}
static void put_word(uint8_t *ram, unsigned p, uint16_t w) {
    ram[p]=(uint8_t)(w>>8);
    ram[p+1]=(uint8_t)w;
}
static int check(uc_err e,const char *operation) {
    if(e==UC_ERR_OK)return 1;
    fprintf(stderr,"%s: %s\n",operation,uc_strerror(e));
    return 0;
}
static int run(uc_engine *uc,uint16_t start_word,uint16_t end_word,
               uint16_t width,uint32_t a5,unsigned id) {
    ZTR59SlopeInput in={start_word,end_word,width,a5};
    ZTR59SlopeOutput result={0};
    uint8_t ram[RAM_SIZE], after[RAM_SIZE];
    uint32_t a6=UINT32_C(0x00FF8000),sp=STACK,pc=0;
    uint32_t original_d1=rnd(),original_d2=rnd();
    uint32_t new_d1=0,new_d2=0,new_a5=0,new_sp=0;
    if(zt_r59_prepare_slope_native(&in,&result)!=0)return 0;
    for(unsigned i=0;i<RAM_SIZE;i++)ram[i]=(uint8_t)(rnd()>>24);
    put_word(ram,0x0E66u,start_word);
    put_word(ram,0x0E6Au,end_word);
    if(!check(uc_mem_write(uc,RAM_BASE,ram,sizeof(ram)),"write RAM")||
       !check(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
       !check(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7")||
       !check(uc_reg_write(uc,UC_M68K_REG_A5,&a5),"A5")||
       !check(uc_reg_write(uc,UC_M68K_REG_D1,&original_d1),"D1")||
       !check(uc_reg_write(uc,UC_M68K_REG_D2,&original_d2),"D2")||
       !check(uc_reg_write(uc,UC_M68K_REG_D5,&in.d5),"D5")||
       !check(uc_emu_start(uc,START,END,0,48),"original ROM slope")||
       !check(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC")||
       !check(uc_reg_read(uc,UC_M68K_REG_A7,&new_sp),"A7 after")||
       !check(uc_reg_read(uc,UC_M68K_REG_A5,&new_a5),"A5 after")||
       !check(uc_reg_read(uc,UC_M68K_REG_D1,&new_d1),"D1 after")||
       !check(uc_reg_read(uc,UC_M68K_REG_D2,&new_d2),"D2 after")||
       !check(uc_mem_read(uc,RAM_BASE,after,sizeof(after)),"read RAM"))return 0;
    if(pc!=END||new_sp!=STACK||new_d1!=result.d1||new_d2!=result.d2||
       new_a5!=result.a5||memcmp(ram,after,sizeof(ram))) {
        fprintf(stderr,"FAIL original 68000 R59 D674 case=%u start=%04X end=%04X width=%04X overflow=%u\n"
                       "  PC=%X SP=%X D1 orig=%08X C=%08X D2 orig=%08X C=%08X A5 orig=%08X C=%08X\n",
                id,start_word,end_word,width,(unsigned)result.division_overflow,
                pc,new_sp,new_d1,result.d1,new_d2,result.d2,new_a5,result.a5);
        return 0;
    }
    return 1;
}
int main(int argc,char **argv) {
    uint8_t *rom=NULL;
    uc_engine *uc=NULL;
    FILE *file=NULL;
    unsigned cases=0;
    static const uint16_t tops[]={0,1,127,255,32767,32768,65535};
    if(argc!=2){fprintf(stderr,"Usage: %s /private/original/ZeroTolerance.rom\n",argv[0]);return 2;}
    file=fopen(argv[1],"rb");if(!file){perror(argv[1]);return 2;}
    rom=malloc(ROM_SIZE);
    if(!rom||fread(rom,1,ROM_SIZE,file)!=ROM_SIZE||fgetc(file)!=EOF||
       !zt_test_is_exact_retail_rom(rom,ROM_SIZE)){
        fputs("Original retail ROM SHA-256/length mismatch\n",stderr);
        free(rom);fclose(file);return 2;
    }fclose(file);
    if(!check(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open M68000")||
       !check(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"select M68000")||
       !check(uc_mem_map(uc,0,0x20000u,UC_PROT_ALL),"map ROM")||
       !check(uc_mem_map(uc,RAM_BASE,RAM_SIZE,UC_PROT_ALL),"map RAM")||
       !check(uc_mem_write(uc,0,rom,0x20000u),"install original ROM")){
        free(rom);if(uc)uc_close(uc);return 3;
    }free(rom);
    for(unsigned w=1;w<=128u;w++)for(unsigned a=0;a<7u;a++)for(unsigned b=0;b<7u;b++){
        uint32_t a5=(w%8u==0)?UINT32_C(0x00FF62C6):UINT32_C(0x00FF6226);
        if(!run(uc,tops[a],tops[b],(uint16_t)w,a5,cases++)){
            uc_close(uc);return 4;
        }
    }
    for(unsigned n=0;n<4096u;n++){
        uint32_t a5=(n%3u==0)?UINT32_C(0x00FF62C6):rnd();
        if(!run(uc,(uint16_t)rnd(),(uint16_t)rnd(),
                (uint16_t)(rnd()%128u+1u),a5,cases++)){
            uc_close(uc);return 4;
        }
    }
    uc_close(uc);
    printf("PASS R59 original $D674..$D699: %u cases against native C\n",cases);
    return 0;
}
