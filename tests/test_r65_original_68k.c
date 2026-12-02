/* Reference-only M68000 differential test of ORIGINAL retail instructions.
 * Neither Unicorn nor its instruction interpreter is part of the PC port.
 */
#include "native_raster_r65.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RAM_BASE 0xFF0000u
#define RAM_SIZE 65536u
#define ROM_START 0x4766u
#define ROM_END 0x4816u
#define ROM_SIZE (2u*1024u*1024u)
static uint32_t rng_state=0xCAFED00Du;
static uint32_t rnd(void){rng_state=rng_state*1664525u+1013904223u;return rng_state;}
static int ok(uc_err e,const char *w){if(e==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",w,uc_strerror(e));return 0;}
static int run_case(uc_engine *uc,uint32_t delta,uint32_t src_off,unsigned case_id){
    uint8_t memory[RAM_SIZE],expected[RAM_SIZE],actual[RAM_SIZE];
    uint32_t a0=RAM_BASE+delta,a5=RAM_BASE+src_off,pc=0,final_a0=0,final_a5=0;
    if(delta>RAM_SIZE-ZT_R65_SCATTER_DEST_ADVANCE ||
       src_off>RAM_SIZE-ZT_R65_SCATTER_BYTES)return 0;
    for(unsigned i=0;i<RAM_SIZE;i++)memory[i]=(uint8_t)(rnd()>>24);
    memcpy(expected,memory,sizeof(expected));
    if(zt_r65_scatter_44(expected+delta,RAM_SIZE-delta,
                         expected+src_off,RAM_SIZE-src_off)!=ZT_R65_SCATTER_BYTES)return 0;
    if(!ok(uc_mem_write(uc,RAM_BASE,memory,RAM_SIZE),"reset work RAM")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A0,&a0),"A0")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A5,&a5),"A5")||
       !ok(uc_emu_start(uc,ROM_START,ROM_END,0,100),"execute original ROM scatter")||
       !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A0,&final_a0),"A0")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A5,&final_a5),"A5")||
       !ok(uc_mem_read(uc,RAM_BASE,actual,RAM_SIZE),"read work RAM"))return 0;
    if(pc!=ROM_END||final_a0!=a0+ZT_R65_SCATTER_DEST_ADVANCE||
       final_a5!=a5+ZT_R65_SCATTER_BYTES || memcmp(actual,expected,RAM_SIZE)) {
        unsigned off=0;while(off<RAM_SIZE&&actual[off]==expected[off])off++;
        fprintf(stderr,"FAIL R65 #%u src=%X dst=%X PC=%X A0=%X A5=%X diff=%X orig=%02X native=%02X\n",
                case_id,src_off,delta,pc,final_a0,final_a5,off,
                off<RAM_SIZE?actual[off]:0,off<RAM_SIZE?expected[off]:0);
        return 0;
    }
    return 1;
}
int main(int argc,char **argv){
    uint8_t code[ROM_END-ROM_START],test[190];
    uint8_t *rom=NULL;
    uc_engine *uc=NULL;
    if(argc!=2){fprintf(stderr,"Usage: %s /private/path/to/original_ROM\n",argv[0]);return 2;}
    FILE *f=fopen(argv[1],"rb");if(!f){perror(argv[1]);return 2;}
    rom=malloc(ROM_SIZE);
    if(!rom||fread(rom,1,ROM_SIZE,f)!=ROM_SIZE||fgetc(f)!=EOF){
        fprintf(stderr,"Invalid exact retail ROM size or read\n");
        fclose(f);free(rom);return 2;
    }fclose(f);
    if(!zt_test_is_exact_retail_rom(rom,ROM_SIZE)){
        fputs("Unrecognized retail ROM SHA-256: refusing differential test\n",stderr);
        free(rom);return 2;
    }
    memcpy(code,rom+ROM_START,sizeof(code));free(rom);
    for(unsigned i=0;i<ZT_R65_SCATTER_BYTES;i++){
        if(memcmp(code+4u*i,"\x10\x9D\x58\x48",4u)){
            fprintf(stderr,"Unexpected 68000 instruction bytes at %X\n",ROM_START+4u*i);return 2;
        }
    }
    if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open M68K")||
       !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"select original M68000")||
       !ok(uc_mem_map(uc,0,0x10000u,UC_PROT_ALL),"map code")||
       !ok(uc_mem_map(uc,RAM_BASE,RAM_SIZE,UC_PROT_ALL),"map RAM")||
       !ok(uc_mem_write(uc,ROM_START,code,sizeof(code)),"install original instructions")){
        if(uc)uc_close(uc);
        return 3;
    }
    /* Preserve original in-order overlap semantics, and test bounds. */
    memset(test,0x5A,sizeof(test));
    if(zt_r65_scatter_44(test,172u,test,44u)!=-1||
       zt_r65_scatter_44(test,173u,test,43u)!=-1||
       zt_r65_scatter_44(NULL,173u,test,44u)!=-1||
       zt_r65_scatter_44(test,173u,NULL,44u)!=-1){
        fputs("R65 bounds check failed\n",stderr);uc_close(uc);return 4;
    }
    for(unsigned i=0;i<4096u;i++){
        uint32_t src,dst;
        switch(i%6u){
        case 0:dst=0x3000u;src=dst;break;
        case 1:dst=0x3000u;src=dst+4u;break;
        case 2:dst=0x3000u;src=dst+172u;break;
        case 3:src=0x3000u;dst=src+4u;break;
        case 4:src=0x3000u;dst=src+43u;break;
        default:dst=rnd()%(RAM_SIZE-176u);src=rnd()%(RAM_SIZE-44u);break;
        }
        if(!run_case(uc,dst,src,i)){uc_close(uc);return 5;}
    }
    uc_close(uc);
    puts("PASS R65 original ROM 44x byte-copy scatter vs manual C: 4096 complete RAM comparisons including overlapping sources and destinations");
    return 0;
}
