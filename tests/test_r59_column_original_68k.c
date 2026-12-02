/* Original M68000 0xD61E..D674 vs manual renderer math. Development-only. */
#include "native_raster_r59_math.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define RAM_BASE 0xFF0000u
#define RAM_SIZE 65536u
#define START 0xD61Eu
#define STOP 0xD674u
#define STACK 0xFF7000u
#define ROM_SIZE (2u*1024u*1024u)
static uint32_t rng_seed=0x12541274u;
static uint32_t random32(void){rng_seed=1664525u*rng_seed+1013904223u;return rng_seed;}
static void put_word(uint8_t *ram,unsigned a,uint16_t w){ram[a]=(uint8_t)(w>>8);ram[a+1]=(uint8_t)w;}
static void put_long(uint8_t *ram,unsigned a,uint32_t w){put_word(ram,a,(uint16_t)(w>>16));put_word(ram,a+2u,(uint16_t)w);}
static int check(uc_err e,const char *name){if(e==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",name,uc_strerror(e));return 0;}
static int test(uc_engine *uc,uint16_t left,uint16_t right,uint16_t mode,unsigned seq){
    uint8_t ram[RAM_SIZE],result_ram[RAM_SIZE];
    ZTR59ColumnInput in={0};ZTR59ColumnOutput out={0};
    uint32_t regs[]={UC_M68K_REG_D0,UC_M68K_REG_D1,UC_M68K_REG_D5,UC_M68K_REG_D6,
                     UC_M68K_REG_A0,UC_M68K_REG_A4,UC_M68K_REG_A5};
    uint32_t wants[7],got[7],a6=0xFF8000u,sp=STACK,pc=0,after_sp=0;
    /* Test variable upper halves of incoming D registers as well as XY. */
    in.left=left;in.right=right;in.mode=mode;
    in.d0=random32();in.d1=random32();in.d5=random32();in.d6=random32();
    if(zt_r59_prepare_column_native(&in,&out)!=0)return 0;
    wants[0]=out.d0;wants[1]=out.d1;wants[2]=out.d5;wants[3]=out.d6;
    wants[4]=out.a0;wants[5]=out.a4;wants[6]=out.a5;
    for(unsigned z=0;z<RAM_SIZE;z++)ram[z]=(uint8_t)(random32()>>24);
    put_word(ram,0x0E64u,left);put_word(ram,0x0E68u,right);
    put_word(ram,0x119Au,mode);put_long(ram,STACK-RAM_BASE,STOP);
    if(!check(uc_mem_write(uc,RAM_BASE,ram,RAM_SIZE),"RAM")||
       !check(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
       !check(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7"))return 0;
    /* Set original input register values before executing the retail instructions. */
    uint32_t orig[]={in.d0,in.d1,in.d5,in.d6};
    for(unsigned i=0;i<4;i++)if(!check(uc_reg_write(uc,(int)regs[i],&orig[i]),"original register"))return 0;
    if(!check(uc_emu_start(uc,START,STOP,0,100),"execute original renderer math")||
       !check(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC")||
       !check(uc_reg_read(uc,UC_M68K_REG_A7,&after_sp),"SP")||
       !check(uc_mem_read(uc,RAM_BASE,result_ram,RAM_SIZE),"RAM after math"))return 0;
    for(unsigned i=0;i<7;i++)if(!check(uc_reg_read(uc,(int)regs[i],&got[i]),"output register"))return 0;
    if(pc!=STOP||after_sp!=STACK+(out.short_column?4u:0u)||
       memcmp(got,wants,sizeof(wants))!=0||memcmp(ram,result_ram,RAM_SIZE)!=0){
        fprintf(stderr,"R59 stage mismatch seq=%u left=%u right=%u mode=%u next=%X sp=%X expected_sp=%X\n",
                seq,left,right,mode,pc,after_sp,STACK+(out.short_column?4u:0u));
        for(unsigned i=0;i<7;i++)fprintf(stderr,"  reg %u C=%08X original=%08X\n",i,wants[i],got[i]);
        return 0;
    }
    return 1;
}
int main(int argc,char **argv){
    uint8_t *rom=NULL;
    uc_engine *uc=NULL;unsigned tests=0;
    if(argc!=2){fprintf(stderr,"Usage: %s /private/original/ZeroTolerance.rom\n",argv[0]);return 2;}
    FILE *fp=fopen(argv[1],"rb");if(!fp){perror(argv[1]);return 2;}
    rom=malloc(ROM_SIZE);
    if(!rom||fread(rom,1,ROM_SIZE,fp)!=ROM_SIZE||fgetc(fp)!=EOF||
       !zt_test_is_exact_retail_rom(rom,ROM_SIZE)){
        fputs("Original retail ROM SHA-256/length mismatch\n",stderr);free(rom);fclose(fp);return 2;
    }fclose(fp);
    if(!check(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open M68K")||
       !check(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"select actual 68000")||
       !check(uc_mem_map(uc,0,0x20000u,UC_PROT_ALL),"map ROM")||
       !check(uc_mem_map(uc,RAM_BASE,RAM_SIZE,UC_PROT_ALL),"map RAM")||
       !check(uc_mem_write(uc,0,rom,0x20000u),"write original ROM")){
        free(rom);
        if(uc)uc_close(uc);
        return 3;
    }free(rom);
    /* Test every clipped left/right pair with alternated mode. */
    for(uint16_t left=0;left<128u;left++)for(uint16_t right=0;right<128u;right++){
        if(!test(uc,left,right,(uint16_t)((left+right)&1u),tests++)){
            uc_close(uc);return 4;
        }
    }
    uc_close(uc);
    printf("PASS R59 original renderer register preparation (D61E..D673): %u cases including empty columns and 32-bit register preservation\n",tests);
    return 0;
}
