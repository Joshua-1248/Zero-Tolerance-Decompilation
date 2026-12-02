/* Developer-only original-retail ROM differential for integrated R134 column.
 * Uses Unicorn strictly as M68000 ORIGINAL-CODE TEST ORACLE. This source is
 * NEVER linked into the two native game executables. Requires exact retail ROM.
 */
#include "native_raster_r59_column.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROM_SIZE (2u*1024u*1024u)
#define RAM_BASE UINT32_C(0xFF0000)
#define RAM_SIZE 65536u
#define RAM_FACTOR UINT32_C(0xFF0E1A)
#define RAM_DEST UINT32_C(0xFF2000)
#define RAM_SOURCE UINT32_C(0xFF1000)
#define RAM_DEPTH UINT32_C(0xFF5000)
#define RAM_SP UINT32_C(0xFF7000)
static uint32_t state=UINT32_C(0xD6913431);
static uint32_t rnd(void){state=state*UINT32_C(1664525)+UINT32_C(1013904223);return state;}
static int checked(uc_err e,const char *where) {
    if(e==UC_ERR_OK)return 1;
    fprintf(stderr,"Unicorn %s: %s\n",where,uc_strerror(e));return 0;
}
static void set_word(uint8_t *ram,uint32_t addr,uint16_t value){
    size_t at=(size_t)(addr-RAM_BASE);
    ram[at]=(uint8_t)(value>>8);ram[at+1]=(uint8_t)value;
}
typedef struct {uint32_t address;int hit;} Stop;
static void stop_at(uc_engine *uc,uint64_t address,uint32_t len,void *user){
    Stop *stop=(Stop *)user;(void)len;
    if(address==stop->address){stop->hit=1;(void)uc_emu_stop(uc);}
}
static int run_one(uc_engine *uc,unsigned index) {
    uint8_t native_ram[RAM_SIZE], emulated_ram[RAM_SIZE];
    ZTR59RasterMemoryWindow dest,source;
    ZTR59RasterColumnInput input={0};
    ZTR59RasterColumnOutput output={0};
    static const int32_t depth_cases[]={0,1,2,16,40,64,80,100,127,150,-8};
    static const uint16_t factors[]={0,1,8,32,64,128,256,0xfffeu,0xff80u};
    int32_t depth=depth_cases[index%(sizeof(depth_cases)/sizeof(depth_cases[0]))];
    uint32_t reg_d0=rnd(),reg_d5=rnd(),reg_a6=UINT32_C(0xFF8000);
    uint32_t d0,d3,d4,a0,a5,a3,a4,sp,pc;
    Stop stop={UINT32_C(0xD71C),0};
    uc_hook hook;
    for(size_t i=0;i<RAM_SIZE;i++)native_ram[i]=(uint8_t)rnd();
    input.top.d2=(uint32_t)((int64_t)depth*256);
    input.top.d3=rnd();input.top.d4=rnd();input.top.a4=RAM_DEPTH;
    input.top.depth_word=(index%9u==0u) ? (uint16_t)(depth+1) : 0u;
    input.top.vertical_factor=factors[(index/5u)%(sizeof(factors)/sizeof(factors[0]))];
    input.a0=RAM_DEST+16u+(index%8u);
    input.a5=RAM_SOURCE+16u+(index%8u);
    input.a3=rnd();input.sp=RAM_SP-8u;
    set_word(native_ram,RAM_FACTOR,input.top.vertical_factor);
    set_word(native_ram,RAM_DEPTH,input.top.depth_word);
    memcpy(emulated_ram,native_ram,RAM_SIZE);
    dest.bytes=native_ram;dest.length=RAM_SIZE;dest.base_address=RAM_BASE;
    source=dest;
    if(zt_r59_draw_column_native(&input,&dest,&source,&output)){
        fprintf(stderr,"R134 native refused valid address case %u\n",index);return 0;
    }
    if(!checked(uc_mem_write(uc,RAM_BASE,emulated_ram,RAM_SIZE),"reset RAM")||
       !checked(uc_reg_write(uc,UC_M68K_REG_D0,&reg_d0),"D0")||
       !checked(uc_reg_write(uc,UC_M68K_REG_D2,&input.top.d2),"D2")||
       !checked(uc_reg_write(uc,UC_M68K_REG_D3,&input.top.d3),"D3")||
       !checked(uc_reg_write(uc,UC_M68K_REG_D4,&input.top.d4),"D4")||
       !checked(uc_reg_write(uc,UC_M68K_REG_D5,&reg_d5),"D5")||
       !checked(uc_reg_write(uc,UC_M68K_REG_A0,&input.a0),"A0")||
       !checked(uc_reg_write(uc,UC_M68K_REG_A3,&input.a3),"A3")||
       !checked(uc_reg_write(uc,UC_M68K_REG_A4,&input.top.a4),"A4")||
       !checked(uc_reg_write(uc,UC_M68K_REG_A5,&input.a5),"A5")||
       !checked(uc_reg_write(uc,UC_M68K_REG_A6,&reg_a6),"A6"))return 0;
    sp=input.sp+8u;
    if(!checked(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"SP")||
       !checked(uc_hook_add(uc,&hook,UC_HOOK_CODE,stop_at,&stop,UINT32_C(0xD69A),UINT32_C(0xD71C)),"hook"))return 0;
    uc_err err=uc_emu_start(uc,UINT32_C(0xD69A),0,0,1500);
    if(!checked(err,"column")||!stop.hit){
        fprintf(stderr,"R134 original never reached D71C on case %u\n",index);
        (void)uc_hook_del(uc,hook);return 0;
    }
    if(!checked(uc_reg_read(uc,UC_M68K_REG_D0,&d0),"out D0")||
       !checked(uc_reg_read(uc,UC_M68K_REG_D3,&d3),"out D3")||
       !checked(uc_reg_read(uc,UC_M68K_REG_D4,&d4),"out D4")||
       !checked(uc_reg_read(uc,UC_M68K_REG_A0,&a0),"out A0")||
       !checked(uc_reg_read(uc,UC_M68K_REG_A5,&a5),"out A5")||
       !checked(uc_reg_read(uc,UC_M68K_REG_A3,&a3),"out A3")||
       !checked(uc_reg_read(uc,UC_M68K_REG_A4,&a4),"out A4")||
       !checked(uc_reg_read(uc,UC_M68K_REG_A7,&sp),"out SP")||
       !checked(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"out PC")||
       !checked(uc_mem_read(uc,RAM_DEST,emulated_ram+(RAM_DEST-RAM_BASE),512u),"output bytes")){
        (void)uc_hook_del(uc,hook);return 0;
    }
    (void)uc_hook_del(uc,hook);
    if(d0!=output.d0||d3!=output.d3||d4!=output.d4||a0!=output.a0||
       a5!=output.a5||a3!=output.a3||a4!=output.a4||sp!=output.sp||
       pc!=UINT32_C(0xD71C)||
       memcmp(native_ram+(RAM_DEST-RAM_BASE),
              emulated_ram+(RAM_DEST-RAM_BASE),512u)){
        fprintf(stderr,"R134 original differential mismatch case %u: D0 %08X/%08X D3 %08X/%08X D4 %08X/%08X A3 %08X/%08X PC %06X\n",
                index,d0,output.d0,d3,output.d3,d4,output.d4,a3,output.a3,pc);
        return 0;
    }
    return 1;
}
int main(int argc,char **argv){
    FILE *fp;
    uint8_t *rom;
    uc_engine *uc=NULL;
    if(argc!=2){fprintf(stderr,"Usage: %s /private/original/ZeroTolerance.rom\n",argv[0]);return 2;}
    fp=fopen(argv[1],"rb");if(!fp){perror(argv[1]);return 2;}
    rom=malloc(ROM_SIZE);
    if(!rom||fread(rom,1,ROM_SIZE,fp)!=ROM_SIZE||fgetc(fp)!=EOF||
       !zt_test_is_exact_retail_rom(rom,ROM_SIZE)){
        fputs("R134 exact 2MiB retail ROM fingerprint rejected\n",stderr);
        free(rom);fclose(fp);return 2;
    }
    fclose(fp);
    if(!checked(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open")||
       !checked(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"M68000 model")||
       !checked(uc_mem_map(uc,0,ROM_SIZE,UC_PROT_ALL),"ROM map")||
       !checked(uc_mem_map(uc,RAM_BASE,RAM_SIZE,UC_PROT_ALL),"RAM map")||
       !checked(uc_mem_write(uc,0,rom,ROM_SIZE),"original retail ROM bytes")){
        free(rom);if(uc)uc_close(uc);return 3;
    }
    free(rom);
    for(unsigned i=0;i<2048u;i++){
        if(!run_one(uc,i)){uc_close(uc);return 4;}
    }
    uc_close(uc);
    puts("PASS R134 original M68000 integrated column differential: 2048 cases");
    return 0;
}
