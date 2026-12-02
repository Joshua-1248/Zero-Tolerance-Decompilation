/* R135 developer-only exact-retail-ROM Motorola 68000 differential. The
 * native Linux game NEVER links Unicorn or any emulator. This harness starts
 * directly after the hardware-only $D60A gate and stops before $D73E RTS.
 * Its original-ROM signature check prevents substitute/synthetic ROM claims.
 */
#include "native_raster_r59_scan.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ROM_SIZE (2u*1024u*1024u)
#define RAM_SIZE ZT_R59_RAM_SIZE
#define RAM_BASE ZT_R59_RAM_BASE
#define STOP_PC UINT32_C(0x0000D73E)
static uint32_t seed=UINT32_C(0xD6135135);
static uint32_t rnd(void){seed=seed*UINT32_C(1664525)+UINT32_C(1013904223);return seed;}
static void wr16(uint8_t *ram,size_t offset,uint16_t v){ram[offset]=(uint8_t)(v>>8);ram[offset+1u]=(uint8_t)v;}
static int check(uc_err err,const char *label){
    if(err==UC_ERR_OK)return 1;
    fprintf(stderr,"R135 Unicorn %s: %s\n",label,uc_strerror(err));return 0;
}
typedef struct {int reached;} Stop;
static void stop_at(uc_engine *uc,uint64_t address,uint32_t len,void *ud){
    Stop *s=(Stop *)ud;(void)len;
    if(address==STOP_PC){s->reached=1;(void)uc_emu_stop(uc);}
}
static int compare_one(uc_engine *uc,const uint8_t *rom,unsigned index){
    uint8_t native_ram[RAM_SIZE], original_frame[ZT_R59_FRAME_BYTES];
    ZTR59ScanInput in={0};
    ZTR59ScanOutput result={0};
    uc_hook hook;
    Stop stop={0};
    uint32_t pc,d0,d1,d2,d3,d4,d5,d6,a0,a3,a4,a5,a6,sp;
    uint32_t a6_input=UINT32_C(0xFF8000),sp_input=UINT32_C(0xFF7000);
    unsigned left=index%128u;
    unsigned right=left+1u+(index*11u)%128u;
    unsigned mode=(index/3u)%2u;
    unsigned depth;
    if(right>128u)right=128u;
    right--;
    for(unsigned j=0;j<RAM_SIZE;j++)native_ram[j]=(uint8_t)rnd();
    wr16(native_ram,0x0E64,(uint16_t)left);
    wr16(native_ram,0x0E68,(uint16_t)right);
    wr16(native_ram,0x0E66,(uint16_t)(index*3u%160u));
    wr16(native_ram,0x0E6A,(uint16_t)(index*7u%160u));
    wr16(native_ram,0x119A,(uint16_t)mode);
    wr16(native_ram,0x0E1A,(uint16_t)(index%5u==0?64u:
                                index%5u==1?0xFFF0u:
                                index%5u==2?0u:
                                index%5u==3?128u:8u));
    for(unsigned j=0;j<128u;j++){
        depth=(j%17u==0u)?0xFFFFu:(j%13u==0u)?128u:0u;
        wr16(native_ram,0x6126u+2u*j,(uint16_t)depth);
    }
    in.ram=native_ram;in.ram_length=RAM_SIZE;
    in.rom=rom;in.rom_length=ROM_SIZE;
    in.d0=rnd();in.d1=rnd();in.d2=rnd();in.d3=rnd();in.d4=rnd();
    in.d5=rnd();in.d6=rnd();in.a3=rnd();in.sp=sp_input;
    if(!check(uc_mem_write(uc,RAM_BASE,native_ram,RAM_SIZE),"initialize RAM")||
       !check(uc_reg_write(uc,UC_M68K_REG_D0,&in.d0),"set D0")||
       !check(uc_reg_write(uc,UC_M68K_REG_D1,&in.d1),"set D1")||
       !check(uc_reg_write(uc,UC_M68K_REG_D2,&in.d2),"set D2")||
       !check(uc_reg_write(uc,UC_M68K_REG_D3,&in.d3),"set D3")||
       !check(uc_reg_write(uc,UC_M68K_REG_D4,&in.d4),"set D4")||
       !check(uc_reg_write(uc,UC_M68K_REG_D5,&in.d5),"set D5")||
       !check(uc_reg_write(uc,UC_M68K_REG_D6,&in.d6),"set D6")||
       !check(uc_reg_write(uc,UC_M68K_REG_A3,&in.a3),"set A3")||
       !check(uc_reg_write(uc,UC_M68K_REG_A6,&a6_input),"set A6")||
       !check(uc_reg_write(uc,UC_M68K_REG_A7,&sp_input),"set SP")||
       !check(uc_hook_add(uc,&hook,UC_HOOK_CODE,stop_at,&stop,
                          UINT32_C(0xD61E),STOP_PC),"set stop hook"))return 0;
    if(zt_r59_scan_columns_native(&in,&result)){
        fputs("R135 native refused valid test input\n",stderr);
        (void)uc_hook_del(uc,hook);return 0;
    }
    uc_err err=uc_emu_start(uc,UINT32_C(0xD61E),0,0,120000u);
    (void)uc_hook_del(uc,hook);
    if(!check(err,"running original M68000")||!stop.reached){
        fprintf(stderr,"R135 original did not finish case %u\n",index);return 0;
    }
    if(!check(uc_reg_read(uc,UC_M68K_REG_D0,&d0),"read D0")||
       !check(uc_reg_read(uc,UC_M68K_REG_D1,&d1),"read D1")||
       !check(uc_reg_read(uc,UC_M68K_REG_D2,&d2),"read D2")||
       !check(uc_reg_read(uc,UC_M68K_REG_D3,&d3),"read D3")||
       !check(uc_reg_read(uc,UC_M68K_REG_D4,&d4),"read D4")||
       !check(uc_reg_read(uc,UC_M68K_REG_D5,&d5),"read D5")||
       !check(uc_reg_read(uc,UC_M68K_REG_D6,&d6),"read D6")||
       !check(uc_reg_read(uc,UC_M68K_REG_A0,&a0),"read A0")||
       !check(uc_reg_read(uc,UC_M68K_REG_A3,&a3),"read A3")||
       !check(uc_reg_read(uc,UC_M68K_REG_A4,&a4),"read A4")||
       !check(uc_reg_read(uc,UC_M68K_REG_A5,&a5),"read A5")||
       !check(uc_reg_read(uc,UC_M68K_REG_A6,&a6),"read A6")||
       !check(uc_reg_read(uc,UC_M68K_REG_A7,&sp),"read SP")||
       !check(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"read PC")||
       !check(uc_mem_read(uc,ZT_R59_FRAME_BASE,
                          original_frame,sizeof(original_frame)),"read FB"))return 0;
    if(d0!=result.d0||d1!=result.d1||d2!=result.d2||d3!=result.d3||
       d4!=result.d4||d5!=result.d5||d6!=result.d6||a0!=result.a0||
       a3!=result.a3||a4!=result.a4||a5!=result.a5||a6!=a6_input||
       sp!=result.sp||pc!=STOP_PC||
       memcmp(original_frame,native_ram+(ZT_R59_FRAME_BASE-RAM_BASE),
              sizeof(original_frame))){
        fprintf(stderr,"R135 original difference: case=%u left=%u right=%u mode=%u PC=%X D2=%08X/%08X A0=%08X/%08X A5=%08X/%08X\n",
             index,left,right,mode,pc,d2,result.d2,a0,result.a0,a5,result.a5);
        return 0;
    }
    return 1;
}
int main(int argc,char **argv){
    FILE *fp;uint8_t *rom;uc_engine *uc=NULL;
    if(argc!=2){fprintf(stderr,"Usage: %s /private/verified/ZeroTolerance.rom\n",argv[0]);return 2;}
    fp=fopen(argv[1],"rb");if(!fp){perror(argv[1]);return 2;}
    rom=malloc(ROM_SIZE);
    if(!rom||fread(rom,1,ROM_SIZE,fp)!=ROM_SIZE||fgetc(fp)!=EOF||
       !zt_test_is_exact_retail_rom(rom,ROM_SIZE)){
        fputs("R135 exact retail ROM SHA-256 rejected\n",stderr);
        free(rom);fclose(fp);return 2;
    }
    fclose(fp);
    if(!check(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open")||
       !check(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"M68000 CPU")||
       !check(uc_mem_map(uc,0,ROM_SIZE,UC_PROT_ALL),"ROM map")||
       !check(uc_mem_map(uc,RAM_BASE,RAM_SIZE,UC_PROT_ALL),"RAM map")||
       !check(uc_mem_write(uc,0,rom,ROM_SIZE),"original ROM write")){
        free(rom);if(uc)uc_close(uc);return 3;
    }
    for(unsigned i=0;i<256u;i++){
        if(!compare_one(uc,rom,i)){free(rom);uc_close(uc);return 4;}
    }
    free(rom);uc_close(uc);
    puts("PASS R135 original M68000 full scan differential: 256 cases");
    return 0;
}
