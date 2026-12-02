/* Reference-only R141 original 68k comparison: 0x5755E menu-selection routine.
 * Requires privately supplied retail ROM and developer-only Unicorn library.
 * Neither is linked to the native Zero Tolerance executables. */
#include "native_original_menu_selection.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <assert.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ROM_END 0x200000u
#define RAM_START 0xFF0000u
#define RAM_LEN 65536u
#define VDP_START 0xC00000u
#define VDP_LEN 0x1000u
#define SP 0xFF7000u
#define START 0x5755Eu
#define RETURN 0x1FFFFEu
#define MAX_EVENTS 4096u

typedef struct {uint32_t addr,value;uint8_t size;} Event;
typedef struct {uint8_t *rom;uint8_t ram[RAM_LEN];Event events[MAX_EVENTS];unsigned n;} Ref;
static uint8_t rd8(void *ctx,uint32_t a){Ref*r=ctx;return a<ROM_END?r->rom[a]:r->ram[a&65535u];}
static uint16_t rd16(void*ctx,uint32_t a){return (uint16_t)(((uint16_t)rd8(ctx,a)<<8u)|rd8(ctx,a+1u));}
static uint32_t rd32(void*ctx,uint32_t a){return ((uint32_t)rd16(ctx,a)<<16u)|rd16(ctx,a+2u);}
static void push(Ref *r,uint32_t a,unsigned size,uint32_t value){
    if(r->n<MAX_EVENTS)r->events[r->n++]=(Event){a,value,(uint8_t)size};
}
static void wr8(void*ctx,uint32_t a,uint8_t v){Ref*r=ctx;r->ram[a&65535u]=v;}
static void wr16(void*ctx,uint32_t a,uint16_t v){Ref*r=ctx;if(a>=VDP_START && a<VDP_START+VDP_LEN){push(r,a,2u,v);return;}wr8(ctx,a,(uint8_t)(v>>8u));wr8(ctx,a+1u,(uint8_t)v);}
static void wr32(void*ctx,uint32_t a,uint32_t v){Ref*r=ctx;if(a>=VDP_START && a<VDP_START+VDP_LEN){push(r,a,4u,v);return;}wr16(ctx,a,(uint16_t)(v>>16u));wr16(ctx,a+2u,(uint16_t)v);}
static void uc_written(uc_engine *uc,uc_mem_type type,uint64_t a,int size,int64_t value,void*ctx){
    Ref *r=ctx;(void)uc;(void)type;
    if(a>=VDP_START && a<VDP_START+VDP_LEN)push(r,(uint32_t)a,(unsigned)size,(uint32_t)value);
}
static void setword(uint8_t *ram,uint32_t a,uint16_t v){ram[a&65535u]=(uint8_t)(v>>8u);ram[(a+1u)&65535u]=(uint8_t)v;}
static int check(uc_err err,const char *what){if(err==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",what,uc_strerror(err));return 0;}
int main(int argc,char **argv) {
    uint8_t *rom=malloc(ROM_END);FILE*fp;
    Ref *reference=calloc(1,sizeof(*reference)),*native=calloc(1,sizeof(*native));
    uc_engine *uc=NULL;uc_hook hook;
    unsigned cases=0;
    if(argc!=2||!rom||!reference||!native){fputs("ROM argument and memory required\n",stderr);return 2;}
    fp=fopen(argv[1],"rb");if(!fp)return 2;
    if(fread(rom,1,ROM_END,fp)!=ROM_END||fgetc(fp)!=EOF||!zt_test_is_exact_retail_rom(rom,ROM_END))return 2;
    fclose(fp);reference->rom=native->rom=rom;
    if(!check(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open")||
       !check(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"cpu")||
       !check(uc_mem_map(uc,0,ROM_END,UC_PROT_ALL),"ROM map")||
       !check(uc_mem_map(uc,RAM_START,RAM_LEN,UC_PROT_ALL),"RAM map")||
       !check(uc_mem_map(uc,VDP_START,VDP_LEN,UC_PROT_ALL),"VDP map")||
       !check(uc_mem_write(uc,0,rom,ROM_END),"ROM write")||
       !check(uc_hook_add(uc,&hook,UC_HOOK_MEM_WRITE,(void*)uc_written,reference,VDP_START,VDP_START+7u),"write hook"))return 3;
    for(unsigned world=0;world<3u;++world)
    for(unsigned max_index=0;max_index<4u;++max_index)
    for(unsigned selection=0;selection<=max_index;++selection)
    for(unsigned completed=0;completed<2u;++completed)
    for(unsigned special=0;special<2u;++special){
        uint32_t a6=0x01000000u,sp=SP-4u,pc=0,d1=selection;
        ZT44MenuRegs regs={0};ZTBus bus={native,rd8,rd16,rd32,wr8,wr16,wr32,NULL};
        reference->n=native->n=0;
        memset(reference->ram,0,RAM_LEN);
        setword(reference->ram,0xFFA72Au,(uint16_t)max_index);
        setword(reference->ram,0xFFA71Cu,(uint16_t)world);
        setword(reference->ram,0xFFA72Cu,(uint16_t)completed);
        memcpy(reference->ram+0xA73Cu,"FIRSTNAMESECONDNAMETHIRDNAME",27u);
        if(special && selection==0u)memcpy(reference->ram+0xA732u,"SPECIAL01",9u);
        memcpy(native->ram,reference->ram,RAM_LEN);
        setword(reference->ram,SP-4u,(uint16_t)(RETURN>>16u));setword(reference->ram,SP-2u,(uint16_t)RETURN);
        if(!check(uc_mem_write(uc,RAM_START,reference->ram,RAM_LEN),"RAM write")||
           !check(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
           !check(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7")||
           !check(uc_reg_write(uc,UC_M68K_REG_D1,&d1),"D1")||
           !check(uc_emu_start(uc,START,RETURN,0,20000),"run original")||
           !check(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC")||
           !check(uc_mem_read(uc,RAM_START,reference->ram,RAM_LEN),"RAM read"))return 3;
        if(pc!=RETURN){fprintf(stderr,"68000 did not return: PC=%08X\n",pc);return 4;}
        regs.d1=selection;
        if(zt_native_menu_selection_5755e(&bus,&regs)!=0){fprintf(stderr,"native rejected %u\n",selection);return 4;}
        {
            uint32_t rd0=0,rd1=0,rd2=0,rd7=0,ra0=0,ra1=0;
            uc_reg_read(uc,UC_M68K_REG_D0,&rd0);
            uc_reg_read(uc,UC_M68K_REG_D1,&rd1);
            uc_reg_read(uc,UC_M68K_REG_D2,&rd2);
            uc_reg_read(uc,UC_M68K_REG_D7,&rd7);
            uc_reg_read(uc,UC_M68K_REG_A0,&ra0);
            uc_reg_read(uc,UC_M68K_REG_A1,&ra1);
            if(rd0!=regs.d0 || rd1!=regs.d1 || rd2!=regs.d2 || rd7!=regs.d7 ||
               ra0!=regs.a0 || ra1!=regs.a1){
                fprintf(stderr,"REGISTER mismatch world=%u max=%u selection=%u completed=%u special=%u\n"
                 " D0 %08X/%08X D1 %08X/%08X D2 %08X/%08X D7 %08X/%08X A0 %08X/%08X A1 %08X/%08X\n",
                 world,max_index,selection,completed,special,
                 rd0,regs.d0,rd1,regs.d1,rd2,regs.d2,rd7,regs.d7,
                 ra0,regs.a0,ra1,regs.a1);
                return 4;
            }
        }
        if(reference->n!=native->n){
            fprintf(stderr,"event count mismatch world=%u max=%u selection=%u completed=%u orig=%u native=%u\n",
                    world,max_index,selection,completed,reference->n,native->n);return 4;
        }
        for(unsigned i=0;i<native->n;++i) {
            Event x=reference->events[i],y=native->events[i];
            if(x.addr!=y.addr||x.size!=y.size||x.value!=y.value){
                fprintf(stderr,"VDP difference world=%u max=%u sel=%u completed=%u event=%u orig=%06X/%u/%08X native=%06X/%u/%08X\n",
                    world,max_index,selection,completed,i,x.addr,x.size,x.value,y.addr,y.size,y.value);return 4;
            }
        }
        if(memcmp(reference->ram+0x8FFAu,native->ram+0x8FFAu,64u)!=0){
            fprintf(stderr,"text RAM mismatch sel=%u completed=%u\n",selection,completed);return 4;
        }
        cases++;
    }
    uc_close(uc);free(rom);free(reference);free(native);
    printf("PASS R141 original $5755E menu text %u scenarios: M68000 VDP writes, text RAM and six registers exact\n",cases);
    return 0;
}
