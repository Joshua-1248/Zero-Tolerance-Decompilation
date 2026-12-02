/* Reference-only original 68000 execution vs native C, $D98E..$DAB7.
 * Retail ROM + Unicorn developer-only, never part of native executable. */
#include "native_original_hud_d98e.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ROM_LEN 0x200000u
#define RAM_START 0xFF0000u
#define RAM_LEN 0x10000u
#define VDP_START 0xC00000u
#define VDP_LEN 0x1000u
#define VDP_DATA 0xC00000u
#define VDP_CTRL 0xC00004u
#define START 0xD98Eu
#define RETURN 0x1FFFFEu
#define SP 0xFF7000u
#define STATUS 0xFF0DE4u
#define DELAY 0x2CDCu

typedef struct {uint32_t addr,value;uint8_t size;} Event;
typedef struct {
    uint8_t *rom,ram[RAM_LEN];
    Event e[64]; unsigned n,skipped;
    uint16_t vdp_read;
} Fixture;
static int ok(uc_err err,const char*s){if(err==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",s,uc_strerror(err));return 0;}
static void push(Fixture*f,uint32_t a,uint32_t val,int size){
    if(f->n<64u)f->e[f->n++]=(Event){a,val,(uint8_t)size};
}
static uint8_t rd8(void*v,uint32_t a){Fixture*f=v;return a<ROM_LEN?f->rom[a]:f->ram[a&65535u];}
static uint16_t rd16(void*v,uint32_t a){Fixture*f=v;if(a==VDP_DATA)return f->vdp_read;return (uint16_t)((uint16_t)rd8(v,a)<<8u|rd8(v,a+1u));}
static uint32_t rd32(void*v,uint32_t a){return (uint32_t)rd16(v,a)<<16u|rd16(v,a+2u);}
static void wr8(void*v,uint32_t a,uint8_t n){Fixture*f=v;f->ram[a&65535u]=n;}
static void wr16(void*v,uint32_t a,uint16_t n){Fixture*f=v;if(a==VDP_DATA||a==VDP_CTRL){push(f,a,n,2);return;}wr8(v,a,(uint8_t)(n>>8u));wr8(v,a+1u,(uint8_t)n);}
static void wr32(void*v,uint32_t a,uint32_t n){Fixture*f=v;if(a==VDP_DATA||a==VDP_CTRL){push(f,a,n,4);return;}wr16(v,a,(uint16_t)(n>>16u));wr16(v,a+2u,(uint16_t)n);}
static void set16(uint8_t *ram,uint32_t a,uint16_t n){ram[a&65535u]=(uint8_t)(n>>8u);ram[(a+1u)&65535u]=(uint8_t)n;}
static void ref_write(uc_engine *uc,uc_mem_type kind,uint64_t a,int size,int64_t val,void*user){
    Fixture *f=user;(void)uc;(void)kind;
    if(a>=VDP_START&&a<VDP_START+VDP_LEN)push(f,(uint32_t)a,(uint32_t)val,size);
}
static void ref_delay(uc_engine *uc,uint64_t a,uint32_t size,void*user){
    Fixture*f=user;uint32_t sp=0,pc=0;
    (void)a;(void)size;
    uc_reg_read(uc,UC_M68K_REG_A7,&sp);
    if(sp<RAM_START||sp>=RAM_START+RAM_LEN){fprintf(stderr,"bad stack: %X\n",sp);exit(4);}
    /* 68000 BSR/JSR pushes the return PC before entering the delay.
     * Original $2CDC only saves/restores D7, so skip its NOP loop. */
    sp+=4u;pc=0xD9AEu;
    uc_reg_write(uc,UC_M68K_REG_A7,&sp);
    uc_reg_write(uc,UC_M68K_REG_PC,&pc);
    ++f->skipped;
}
int main(int argc,char**argv){
    static const int values[]={-32768,-1,0,1,2,9,10,11,19,20,21,39,40,41,59,60,61,79,80,81,98,99,100,101,32767};
    static const uint16_t names[]={0x0000u,0x0434u,0x07ffu};
    uint8_t*rom=malloc(ROM_LEN);
    Fixture *ref=calloc(1,sizeof(*ref)),*nat=calloc(1,sizeof(*nat));
    uc_engine*uc=NULL;uc_hook wh,dh;FILE*fp;unsigned cases=0;
    if(argc!=2||!rom||!ref||!nat){fputs("need ROM and memory\n",stderr);return 2;}
    fp=fopen(argv[1],"rb");if(!fp)return 2;
    if(fread(rom,1,ROM_LEN,fp)!=ROM_LEN||fgetc(fp)!=EOF||!zt_test_is_exact_retail_rom(rom,ROM_LEN))return 2;
    fclose(fp);ref->rom=nat->rom=rom;
    if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open")||
       !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"M68000")||
       !ok(uc_mem_map(uc,0,ROM_LEN,UC_PROT_ALL),"map ROM")||
       !ok(uc_mem_map(uc,RAM_START,RAM_LEN,UC_PROT_ALL),"map RAM")||
       !ok(uc_mem_map(uc,VDP_START,VDP_LEN,UC_PROT_ALL),"map VDP")||
       !ok(uc_mem_write(uc,0,rom,ROM_LEN),"ROM copy")||
       !ok(uc_hook_add(uc,&wh,UC_HOOK_MEM_WRITE,(void*)ref_write,ref,VDP_START,VDP_START+8u),"write hook")||
       !ok(uc_hook_add(uc,&dh,UC_HOOK_CODE,(void*)ref_delay,ref,DELAY,DELAY),"delay hook"))return 3;
    for(unsigned a=0;a<sizeof(values)/sizeof(values[0]);++a)
    for(unsigned b=0;b<sizeof(names)/sizeof(names[0]);++b){
        uint32_t sp=SP-4u,a6=0xFF8000u,pc=0;
        uint8_t vdp_bytes[4]={(uint8_t)(names[b]>>8u),(uint8_t)names[b],0,0};
        uint16_t sr=0x2300u;
        ZTBus bus={nat,rd8,rd16,rd32,wr8,wr16,wr32,NULL};
        ref->n=nat->n=ref->skipped=0u;
        memset(ref->ram,0,RAM_LEN);
        set16(ref->ram,STATUS,(uint16_t)values[a]);
        set16(ref->ram,SP-4u,(uint16_t)(RETURN>>16u));set16(ref->ram,SP-2u,(uint16_t)RETURN);
        memcpy(nat->ram,ref->ram,RAM_LEN);
        nat->vdp_read=names[b];
        if(!ok(uc_mem_write(uc,RAM_START,ref->ram,RAM_LEN),"RAM copy")||
           !ok(uc_mem_write(uc,VDP_START,vdp_bytes,4u),"VDP read fixture")||
           !ok(uc_reg_write(uc,UC_M68K_REG_SR,&sr),"SR")||
           !ok(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
           !ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7"))return 3;
        if(!ok(uc_emu_start(uc,START,RETURN,0,25000),"original HUD")||
           !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC")||
           !ok(uc_mem_read(uc,RAM_START,ref->ram,RAM_LEN),"RAM read"))return 3;
        if(pc!=RETURN||ref->skipped!=1u){fprintf(stderr,"original ended PC=%X delay count=%u\n",pc,ref->skipped);return 4;}
        if(zt_native_original_hud_d98e(&bus)!=0){fputs("native rejected\n",stderr);return 4;}
        if(ref->n!=nat->n){fprintf(stderr,"VDP event count diff input=%d ref=%u native=%u\n",values[a],ref->n,nat->n);return 4;}
        for(unsigned i=0;i<ref->n;++i){
            Event x=ref->e[i],y=nat->e[i];
            if(x.addr!=y.addr||x.size!=y.size||x.value!=y.value){
                fprintf(stderr,"VDP mismatch input=%d name=%X at %u: %06X %u %08X vs %06X %u %08X\n",values[a],names[b],i,x.addr,x.size,x.value,y.addr,y.size,y.value);return 4;
            }
        }
        if(rd16(ref,STATUS)!=rd16(nat,STATUS)){
            fprintf(stderr,"STATUS mismatch input=%d: %04X / %04X\n",values[a],rd16(ref,STATUS),rd16(nat,STATUS));return 4;
        }
        ++cases;
    }
    uc_close(uc);free(rom);free(ref);free(nat);
    printf("PASS R142 original $D98E HUD %u M68000 vs native C VDP/status scenarios\n",cases);
    return 0;
}
