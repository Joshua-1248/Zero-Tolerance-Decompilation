/* Development/reference ONLY: actual original retail 68000 vs native-C R132.
 * The exact user-supplied 2 MiB cartridge image is required and validated.
 * Unicorn is not linked into any native game binary. CPU model M68000.
 */
#include "native_raster_r59_dispatch.h"
#include "native_raster_r59_copy.h"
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
#define TEST_SOURCE UINT32_C(0xFF1000)
#define TEST_DEST UINT32_C(0xFF2000)
#define RETURN_PC UINT32_C(0xFF9000)
static uint32_t seed = UINT32_C(0x13246222);
static uint32_t rnd(void) {seed=seed*UINT32_C(1664525)+UINT32_C(1013904223);return seed;}
static void put32(uint8_t *p,uint32_t v) {
    p[0]=(uint8_t)(v>>24);p[1]=(uint8_t)(v>>16);p[2]=(uint8_t)(v>>8);p[3]=(uint8_t)v;
}
static int ok(uc_err code,const char *place) {
    if(code==UC_ERR_OK)return 1;
    fprintf(stderr,"Unicorn %s: %s\n",place,uc_strerror(code));return 0;
}
typedef struct {uint32_t a,b,hit;} Stops;
static void stop_at(uc_engine *uc,uint64_t at,uint32_t len,void *data) {
    Stops *s=(Stops *)data;
    (void)len;
    if((uint32_t)at==s->a||(uint32_t)at==s->b) {
        s->hit=(uint32_t)at;
        (void)uc_emu_stop(uc);
    }
}
static int run_upper(uc_engine *uc,unsigned rows,unsigned case_id) {
    ZTR59UpperDispatchInput in={0};
    ZTR59RasterDispatchOutput out={0};
    uint32_t d4,a0,a5,a3,sp,pc;
    uc_hook hook=0;
    Stops stops={UINT32_C(0xD6DE),0,0};
    in.d4=(rnd()&UINT32_C(0xffff0000))|rows;
    in.a0=TEST_DEST+16u;in.a5=TEST_SOURCE+16u;in.sp=STACK;in.a3=rnd();
    if(zt_r59_prepare_upper_dispatch_native(&in,&out))return 0;
    if(!ok(uc_reg_write(uc,UC_M68K_REG_D4,&in.d4),"upper D4")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A0,&in.a0),"upper A0")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A5,&in.a5),"upper A5")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A3,&in.a3),"upper A3")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A7,&in.sp),"upper SP")||
       !ok(uc_hook_add(uc,&hook,UC_HOOK_CODE,stop_at,&stops,1,0),"upper hook"))return 0;
    uc_err res=uc_emu_start(uc,UINT32_C(0xD6C8),0,0,24);
    if(!ok(res,"upper execution")||
       !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"upper PC")||
       !ok(uc_reg_read(uc,UC_M68K_REG_D4,&d4),"upper D4 read")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A0,&a0),"upper A0 read")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A5,&a5),"upper A5 read")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A3,&a3),"upper A3 read")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A7,&sp),"upper SP read")) {
        (void)uc_hook_del(uc,hook);return 0;
    }
    (void)uc_hook_del(uc,hook);
    if(pc!=out.next_pc||d4!=out.d4||a0!=out.a0||a5!=out.a5||
       a3!=out.a3||sp!=out.sp||stops.hit!=out.next_pc) {
        fprintf(stderr,"R132 upper original diff id=%u rows=%u PC=%08X/%08X D4=%08X/%08X A3=%08X/%08X SP=%08X/%08X\n",
                case_id,rows,pc,out.next_pc,d4,out.d4,a3,out.a3,sp,out.sp);
        return 0;
    }
    return 1;
}
static int run_lower(uc_engine *uc,const ZTR59LowerDispatchInput *in,unsigned case_id) {
    ZTR59RasterDispatchOutput out={0};
    uint32_t d4,a0,a5,a3,sp,pc;
    uc_hook hook=0;
    Stops stops={UINT32_C(0xD716),UINT32_C(0xD71C),0};
    if(zt_r59_prepare_lower_dispatch_native(in,&out))return 0;
    if(!ok(uc_reg_write(uc,UC_M68K_REG_D0,&in->d0),"lower D0")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D3,&in->d3),"lower D3")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D4,&in->d4),"lower D4")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A0,&in->a0),"lower A0")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A5,&in->a5),"lower A5")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A3,&in->a3),"lower A3")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A7,&in->sp),"lower SP")||
       !ok(uc_hook_add(uc,&hook,UC_HOOK_CODE,stop_at,&stops,1,0),"lower hook"))return 0;
    uc_err res=uc_emu_start(uc,UINT32_C(0xD6E4),0,0,40);
    if(!ok(res,"lower execution")||
       !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"lower PC")||
       !ok(uc_reg_read(uc,UC_M68K_REG_D4,&d4),"lower D4 read")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A0,&a0),"lower A0 read")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A5,&a5),"lower A5 read")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A3,&a3),"lower A3 read")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A7,&sp),"lower SP read")) {
        (void)uc_hook_del(uc,hook);return 0;
    }
    (void)uc_hook_del(uc,hook);
    if(pc!=out.next_pc||d4!=out.d4||a0!=out.a0||a5!=out.a5||
       a3!=out.a3||sp!=out.sp||stops.hit!=out.next_pc) {
        fprintf(stderr,"R132 lower original diff id=%u PC=%08X/%08X D4=%08X/%08X A0=%08X/%08X A5=%08X/%08X A3=%08X/%08X SP=%08X/%08X\n",
                case_id,pc,out.next_pc,d4,out.d4,a0,out.a0,a5,out.a5,a3,out.a3,sp,out.sp);
        return 0;
    }
    return 1;
}
static int run_copy(uc_engine *uc,unsigned rows,int alias,unsigned case_id) {
    uint8_t ram[RAM_SIZE],expected[RAM_SIZE];
    uint32_t a0=TEST_DEST,a5=TEST_SOURCE,sp=STACK,pc=0;
    uc_hook hook=0;
    Stops stops={RETURN_PC,0,0};
    unsigned src_offset=TEST_SOURCE-RAM_BASE,dst_offset=TEST_DEST-RAM_BASE;
    if(alias) {
        a5=TEST_DEST+2u;src_offset=dst_offset+2u;
    }
    for(unsigned i=0;i<RAM_SIZE;i++)ram[i]=(uint8_t)rnd();
    put32(ram+(unsigned)(STACK-RAM_BASE),RETURN_PC);
    memcpy(expected,ram,sizeof(expected));
    if(zt_r59_vertical_copy_native(expected+dst_offset,RAM_SIZE-dst_offset,
                                   expected+src_offset,RAM_SIZE-src_offset,rows))return 0;
    if(!ok(uc_mem_write(uc,RAM_BASE,ram,sizeof(ram)),"copy init RAM")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A0,&a0),"copy A0")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A5,&a5),"copy A5")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"copy SP")||
       !ok(uc_hook_add(uc,&hook,UC_HOOK_CODE,stop_at,&stops,1,0),"copy hook"))return 0;
    uint32_t pc_start=UINT32_C(0x4766)+(80u-rows)*4u;
    uc_err res=uc_emu_start(uc,pc_start,0,0,190);
    if(!ok(res,"copy original execution")||
       !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"copy PC")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A0,&a0),"copy A0 read")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A5,&a5),"copy A5 read")||
       !ok(uc_reg_read(uc,UC_M68K_REG_A7,&sp),"copy SP read")||
       !ok(uc_mem_read(uc,RAM_BASE,ram,sizeof(ram)),"copy RAM read")) {
        (void)uc_hook_del(uc,hook);return 0;
    }
    (void)uc_hook_del(uc,hook);
    if(pc!=RETURN_PC||a0!=TEST_DEST+4u*rows||
       a5!=(alias?TEST_DEST+2u:TEST_SOURCE)+rows||sp!=STACK+4u||
       memcmp(expected,ram,sizeof(ram))) {
        fprintf(stderr,"R132 vertical copy original diff id=%u rows=%u alias=%d PC=%08X A0=%08X A5=%08X SP=%08X\n",
                case_id,rows,alias,pc,a0,a5,sp);
        return 0;
    }
    return 1;
}
int main(int argc,char **argv) {
    FILE *f=NULL;
    uint8_t *rom=NULL;
    uc_engine *uc=NULL;
    unsigned cases=0;
    static const uint16_t edges[]={0,1,2,40,79,80,81,127,255,32767,32768,65535};
    if(argc!=2){fprintf(stderr,"Usage: %s /private/original/ZeroTolerance.rom\n",argv[0]);return 2;}
    f=fopen(argv[1],"rb");if(!f){perror(argv[1]);return 2;}
    rom=malloc(ROM_SIZE);
    if(!rom||fread(rom,1,ROM_SIZE,f)!=ROM_SIZE||fgetc(f)!=EOF||
       !zt_test_is_exact_retail_rom(rom,ROM_SIZE)) {
        fputs("Exact 2 MiB retail ROM SHA-256 mismatch\n",stderr);
        free(rom);fclose(f);return 2;
    }fclose(f);
    if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open M68000")||
       !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"set actual M68000")||
       !ok(uc_mem_map(uc,0,0x20000u,UC_PROT_ALL),"map ROM")||
       !ok(uc_mem_map(uc,RAM_BASE,RAM_SIZE,UC_PROT_ALL),"map RAM")||
       !ok(uc_mem_write(uc,0,rom,0x20000u),"install original ROM")) {
        free(rom);if(uc)uc_close(uc);return 3;
    }
    free(rom);
    for(unsigned h=0;h<=80u;h++){
        if(h>0u && !run_upper(uc,h,cases)){uc_close(uc);return 4;}
        if(!run_copy(uc,h,0,cases)||!run_copy(uc,h,1,cases)){uc_close(uc);return 5;}
        cases++;
    }
    for(unsigned i=0;i<4096u;i++){
        ZTR59LowerDispatchInput l={rnd(),rnd(),rnd(),TEST_DEST,TEST_SOURCE,rnd(),STACK};
        if(i<sizeof(edges)/sizeof(edges[0])){
            l.d0=edges[i];l.d3=edges[i];
        }
        if(!run_lower(uc,&l,i)){uc_close(uc);return 6;}
    }
    uc_close(uc);
    printf("PASS R132 original M68000 differential: 80 upper setups, 4096 lower setups, 162 vertical copies\n");
    return 0;
}
