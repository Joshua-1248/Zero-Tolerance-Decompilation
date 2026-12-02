/* Development-only original retail-ROM M68000 differential for R131.
 * Checks the entry/exit register effects of $D69A..$D6C7 and
 * $D71C..$D73D.  Stops BEFORE any real raster callback executes.
 * Unicorn is used only as the original-code reference, never in the port.
 */
#include "native_raster_r59_span.h"
#include "native_raster_r59_advance.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define RAM_BASE UINT32_C(0xFF0000)
#define RAM_SIZE 65536u
#define ROM_SIZE (2u*1024u*1024u)
#define STACK UINT32_C(0xFF7000)
#define A4_INITIAL UINT32_C(0xFF4000)
static uint32_t random_seed=UINT32_C(0xD6A9D73D);
static uint32_t rnd(void){random_seed=random_seed*UINT32_C(1664525)+UINT32_C(1013904223);return random_seed;}
static void put16(uint8_t *ram,unsigned index,uint16_t v){ram[index]=(uint8_t)(v>>8);ram[index+1u]=(uint8_t)v;}
static void put32(uint8_t *ram,unsigned index,uint32_t v){put16(ram,index,(uint16_t)(v>>16));put16(ram,index+2u,(uint16_t)v);}
static int ok(uc_err e,const char *s){if(e==UC_ERR_OK)return 1;fprintf(stderr,"Unicorn %s: %s\n",s,uc_strerror(e));return 0;}
typedef struct {uint32_t exits[3];unsigned count;uint32_t hit;} Stop;
static void stop_at_exit(uc_engine *uc,uint64_t at,uint32_t size,void *user){
    Stop *s=(Stop *)user;
    (void)size;
    for(unsigned i=0;i<s->count;i++)if((uint32_t)at==s->exits[i]){
        s->hit=(uint32_t)at;
        (void)uc_emu_stop(uc);
        return;
    }
}
static int run_top(uc_engine *uc,uint16_t depth,uint16_t factor,uint32_t d2,unsigned id){
    ZTR59TopSpanInput in={0};ZTR59TopSpanOutput out={0};
    uint8_t ram[RAM_SIZE];
    uint32_t a6=UINT32_C(0xFF8000),sp=STACK,pc=0,got_sp=0,original_d0=rnd(),original_d5=rnd();
    uint32_t d0=0,d3=0,d4=0,a4=0,d5=0;
    Stop stop={{UINT32_C(0xD6C8),UINT32_C(0xD6E4),UINT32_C(0xD71C)},3,0};
    uc_hook hook=0;
    in.d2=d2;in.d3=rnd();in.d4=rnd();in.a4=A4_INITIAL;
    in.depth_word=depth;in.vertical_factor=factor;
    if(zt_r59_plan_top_span_native(&in,&out))return 0;
    memset(ram,0,sizeof(ram));
    put16(ram,(unsigned)(A4_INITIAL-RAM_BASE),depth);
    put16(ram,0x0E1Au,factor);
    if(!ok(uc_mem_write(uc,RAM_BASE,ram,sizeof(ram)),"RAM for top")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A4,&in.a4),"A4")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D0,&original_d0),"D0")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D2,&in.d2),"D2")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D3,&in.d3),"D3")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D4,&in.d4),"D4")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D5,&original_d5),"D5")||
       !ok(uc_hook_add(uc,&hook,UC_HOOK_CODE,stop_at_exit,&stop,1,0),"exit hook"))return 0;
    uc_err run=uc_emu_start(uc,UINT32_C(0xD69A),UINT32_C(0xD73E),0,40);
    if(!ok(run,"top run")||
       !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A7,&got_sp),"SP")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A4,&a4),"A4")||
       !ok(uc_reg_read(uc,UC_M68K_REG_D0,&d0),"D0")||
       !ok(uc_reg_read(uc,UC_M68K_REG_D3,&d3),"D3")||
       !ok(uc_reg_read(uc,UC_M68K_REG_D4,&d4),"D4")||
       !ok(uc_reg_read(uc,UC_M68K_REG_D5,&d5),"D5")){
        (void)uc_hook_del(uc,hook);return 0;
    }
    (void)uc_hook_del(uc,hook);
    if(stop.hit!=out.next_pc||pc!=out.next_pc||got_sp!=STACK-8u||
       a4!=out.a4||d0!=out.d0||d3!=out.d3||d4!=out.d4||d5!=original_d5){
        fprintf(stderr,"Top original mismatch id=%u depth=%04X factor=%04X d2=%08X PC=%08X/%08X SP=%08X D0=%08X/%08X D3=%08X/%08X D4=%08X/%08X A4=%08X/%08X\n",
                id,depth,factor,d2,pc,out.next_pc,got_sp,
                d0,out.d0,d3,out.d3,d4,out.d4,a4,out.a4);return 0;
    }
    return 1;
}
static int run_advance(uc_engine *uc,const ZTR59AdvanceInput *in,unsigned id){
    ZTR59AdvanceOutput out={0};
    uint8_t ram[RAM_SIZE];
    uint32_t pc=0,got_sp=0,d0=0,d2=0,d5=0,a0=0,a5=0,sp=STACK;
    uint32_t overwritten_d0=rnd(),overwritten_d5=rnd();
    Stop stop={{UINT32_C(0xD68A),UINT32_C(0xD73E),0},2,0};
    uc_hook hook=0;
    if(zt_r59_advance_column_native(in,&out))return 0;
    memset(ram,0,sizeof(ram));
    /* MOVEM.L (A7)+, D0/D5 at $D722 expects these saved register words. */
    put32(ram,(unsigned)(STACK-RAM_BASE),in->d0);
    put32(ram,(unsigned)(STACK-RAM_BASE)+4u,in->d5);
    if(!ok(uc_mem_write(uc,RAM_BASE,ram,sizeof(ram)),"RAM for advance")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A0,&in->a0),"A0")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A5,&in->a5),"A5")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D0,&overwritten_d0),"temporary D0")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D1,&in->d1),"D1")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D2,&in->d2),"D2")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D5,&overwritten_d5),"temporary D5")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D6,&in->d6),"D6")||
       !ok(uc_hook_add(uc,&hook,UC_HOOK_CODE,stop_at_exit,&stop,1,0),"exit hook"))return 0;
    uc_err run=uc_emu_start(uc,UINT32_C(0xD71C),UINT32_C(0xD73E),0,40);
    if(!ok(run,"advance run")||
       !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A7,&got_sp),"SP")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A0,&a0),"A0")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A5,&a5),"A5")||
       !ok(uc_reg_read(uc,UC_M68K_REG_D0,&d0),"D0")||
       !ok(uc_reg_read(uc,UC_M68K_REG_D2,&d2),"D2")||
       !ok(uc_reg_read(uc,UC_M68K_REG_D5,&d5),"D5")){
        (void)uc_hook_del(uc,hook);return 0;
    }
    (void)uc_hook_del(uc,hook);
    if(pc!=out.next_pc||got_sp!=STACK+8u||a0!=out.a0||a5!=out.a5||
       d0!=out.d0||d2!=out.d2||d5!=out.d5||
       (out.next_pc!=UINT32_C(0xD73E)&&stop.hit!=out.next_pc)){
        fprintf(stderr,"Advance original mismatch id=%u PC=%08X/%08X stop=%08X SP=%08X D0=%08X/%08X D2=%08X/%08X D5=%08X/%08X A0=%08X/%08X A5=%08X/%08X\n",
                id,pc,out.next_pc,stop.hit,got_sp,d0,out.d0,d2,out.d2,
                d5,out.d5,a0,out.a0,a5,out.a5);return 0;
    }
    return 1;
}
int main(int argc,char **argv){
    uint8_t *rom=NULL;uc_engine *uc=NULL;FILE *f=NULL;unsigned cases=0;
    static const uint16_t edges[]={0,1,40,80,127,128,255,32767,32768,65535};
    if(argc!=2){fprintf(stderr,"Usage: %s /private/original/ZeroTolerance.rom\n",argv[0]);return 2;}
    f=fopen(argv[1],"rb");if(!f){perror(argv[1]);return 2;}
    rom=malloc(ROM_SIZE);
    if(!rom||fread(rom,1,ROM_SIZE,f)!=ROM_SIZE||fgetc(f)!=EOF||
       !zt_test_is_exact_retail_rom(rom,ROM_SIZE)){
        fputs("Exact 2 MiB retail Genesis ROM SHA-256 mismatch\n",stderr);
        free(rom);fclose(f);return 2;
    }fclose(f);
    if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open M68000")||
       !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"select original M68000")||
       !ok(uc_mem_map(uc,0,0x20000u,UC_PROT_ALL),"map ROM")||
       !ok(uc_mem_map(uc,RAM_BASE,RAM_SIZE,UC_PROT_ALL),"map RAM")||
       !ok(uc_mem_write(uc,0,rom,0x20000u),"install exact ROM")){
        free(rom);if(uc)uc_close(uc);return 3;
    }free(rom);
    for(unsigned i=0;i<10u;i++)for(unsigned j=0;j<10u;j++)for(unsigned k=0;k<10u;k++){
        ZTR59AdvanceInput in={rnd(),rnd(),rnd(),rnd(),rnd(),rnd(),rnd()};
        if(!run_top(uc,edges[i],edges[j],(uint32_t)edges[k]*256u,cases)||
           !run_advance(uc,&in,cases)) {uc_close(uc);return 4;}
        cases++;
    }
    for(unsigned i=0;i<4096u;i++){
        ZTR59AdvanceInput in={rnd(),rnd(),rnd(),rnd(),rnd(),rnd(),rnd()};
        uint32_t d2=(i%2u)?rnd():((uint32_t)(uint16_t)rnd()<<8);
        if(i%7u==0u)in.d5=(in.d5&UINT32_C(0xffff0000))|1u;
        if(!run_top(uc,(uint16_t)rnd(),(uint16_t)rnd(),d2,cases)||
           !run_advance(uc,&in,cases)) {uc_close(uc);return 5;}
        cases++;
    }
    uc_close(uc);
    printf("PASS R131 original M68000 top-span/column-advance: %u cases for each fragment\n",cases);
    return 0;
}
