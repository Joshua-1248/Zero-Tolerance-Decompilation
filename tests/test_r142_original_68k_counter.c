/* Developer-only original Motorola 68000 vs native C $1E00E test. */
#include "native_original_counter_1e00e.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#define LEN 0x200000u
#define RAM 0xFF0000u
#define SP 0xFF7000u
#define RETURN 0x1FFFFEu
#define VDP 0xC00000u
#define CTRL 0xC00004u
#define START 0x1E00Eu
typedef struct {uint32_t addr,val;unsigned size;} Event;
typedef struct {Event e[8];unsigned n;} Fixture;
static void push(Fixture*f,uint32_t a,uint32_t n,unsigned s){if(f->n<8u)f->e[f->n++]=(Event){a,n,s};}
static uint16_t rd16(void*v,uint32_t a){(void)v;(void)a;return 0u;}
static void wr16(void*v,uint32_t a,uint16_t n){push(v,a,n,2u);}
static void wr32(void*v,uint32_t a,uint32_t n){push(v,a,n,4u);}
static void hook(uc_engine*uc,uc_mem_type t,uint64_t a,int s,int64_t n,void*user){(void)uc;(void)t;if(a==VDP||a==CTRL)push(user,(uint32_t)a,(uint32_t)n,(unsigned)s);}
static int ck(uc_err e,const char*msg){if(e==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",msg,uc_strerror(e));return 0;}
int main(int argc,char**argv){
    static const uint16_t values[]={0,1,2,9,10,11,19,20,21,40,60,80,99,100,128,255,256,32767,65535};
    uint8_t *rom=malloc(LEN),ram[65536]={0};
    Fixture a={0},b={0};uc_engine*uc=NULL;uc_hook h;FILE*f;unsigned cases=0;
    if(argc!=2||!rom){fputs("ROM argument required\n",stderr);return 2;}
    f=fopen(argv[1],"rb");if(!f)return 2;
    if(fread(rom,1,LEN,f)!=LEN||fgetc(f)!=EOF||!zt_test_is_exact_retail_rom(rom,LEN))return 2;
    fclose(f);
    if(!ck(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open")||
       !ck(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"cpu")||
       !ck(uc_mem_map(uc,0,LEN,UC_PROT_ALL),"ROM map")||
       !ck(uc_mem_map(uc,RAM,sizeof(ram),UC_PROT_ALL),"RAM map")||
       !ck(uc_mem_map(uc,VDP,0x1000,UC_PROT_ALL),"VDP map")||
       !ck(uc_mem_write(uc,0,rom,LEN),"ROM write")||
       !ck(uc_hook_add(uc,&h,UC_HOOK_MEM_WRITE,(void*)hook,&a,VDP,VDP+8u),"hook"))return 3;
    for(unsigned i=0;i<sizeof(values)/sizeof(values[0]);i++){
        uint32_t d6=values[i],sp=SP-4u,pc=0,a6=0xFF8000u;
        uint16_t sr=0x2300u;
        const ZTBus bus={&b,NULL,rd16,NULL,NULL,wr16,wr32,NULL};
        a.n=b.n=0u;memset(ram,0,sizeof(ram));
        ram[sp&0xffffu]=(uint8_t)(RETURN>>24u);
        ram[(sp+1u)&0xffffu]=(uint8_t)(RETURN>>16u);
        ram[(sp+2u)&0xffffu]=(uint8_t)(RETURN>>8u);
        ram[(sp+3u)&0xffffu]=(uint8_t)RETURN;
        if(!ck(uc_mem_write(uc,RAM,ram,sizeof(ram)),"RAM write")||
           !ck(uc_reg_write(uc,UC_M68K_REG_SR,&sr),"SR")||
           !ck(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
           !ck(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"SP")||
           !ck(uc_reg_write(uc,UC_M68K_REG_D6,&d6),"D6")||
           !ck(uc_emu_start(uc,START,RETURN,0,150000),"original routine")||
           !ck(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC"))return 3;
        if(pc!=RETURN||zt_native_original_counter_1e00e(&bus,values[i])!=0)return 4;
        if(a.n!=b.n){fprintf(stderr,"event counts orig=%u/native=%u for %u\n",a.n,b.n,values[i]);return 4;}
        for(unsigned j=0;j<a.n;j++){
            if(a.e[j].addr!=b.e[j].addr||a.e[j].val!=b.e[j].val||a.e[j].size!=b.e[j].size){
                fprintf(stderr,"mismatch %u: ref=%X/%08X/%u native=%X/%08X/%u\n",values[i],a.e[j].addr,a.e[j].val,a.e[j].size,b.e[j].addr,b.e[j].val,b.e[j].size);return 4;
            }
        }
        ++cases;
    }
    uc_close(uc);free(rom);
    printf("PASS R142 $1E00E original Motorola 68000 decimal tile routine %u cases\n",cases);
    return 0;
}
