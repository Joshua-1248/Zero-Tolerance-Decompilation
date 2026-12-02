/* R142 original Motorola 68000 $00079A queue differential; original external
 * Z80 routines are intercepted at their CALL BOUNDARY (not emulated). The
 * developer-only Unicorn CPU is never included in the native executables. */
#include "vdp_command_queue_r40.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <assert.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ROM_LEN 0x200000u
#define RAM_START 0xFF0000u
#define RAM_LEN 65536u
#define VDP_CTRL 0xC00004u
#define RETURN 0x1FFFFEu
#define STACK 0xFF7000u
#define MAX_EVENTS 32u

typedef struct {uint32_t addr,value;uint8_t size;} Event;
typedef struct {
    uint8_t ram[RAM_LEN];
    Event event[MAX_EVENTS];
    unsigned n, calls;
    uint32_t call_pc[2];
    uint16_t sr;
    unsigned polled;
} Ref;
typedef struct {Ref *ref;} UCHook;
static uint8_t r8(void*v,uint32_t a){Ref*r=v;return r->ram[a&65535u];}
static uint16_t r16(void*v,uint32_t a){
    Ref*r=v;
    if(a==VDP_CTRL){r->polled++;return 0;}
    return (uint16_t)(((uint16_t)r8(v,a)<<8u)|r8(v,a+1u));
}
static uint32_t r32(void*v,uint32_t a){return ((uint32_t)r16(v,a)<<16u)|r16(v,a+2u);}
static void evt(Ref*r,uint32_t a,unsigned size,uint32_t val){
    assert(r->n<MAX_EVENTS);
    r->event[r->n++]=(Event){a,val,(uint8_t)size};
}
static void w8(void*v,uint32_t a,uint8_t x){Ref*r=v;r->ram[a&65535u]=x;}
static void w16(void*v,uint32_t a,uint16_t x){
    if(a==VDP_CTRL){evt(v,a,2,x);return;}
    w8(v,a,(uint8_t)(x>>8u));w8(v,a+1u,(uint8_t)x);
}
static void w32(void*v,uint32_t a,uint32_t x){
    if(a==VDP_CTRL){evt(v,a,4,x);return;}
    w16(v,a,(uint16_t)(x>>16u));w16(v,a+2u,(uint16_t)x);
}
static void sr(void*v,uint16_t x){((Ref*)v)->sr=x;}
static int callback(void*v,const ZTBus*b,uint32_t pc){
    Ref*r=v;(void)b;
    assert(r->calls<2u);
    r->call_pc[r->calls++]=pc;
    return 0;
}
static void uc_write(uc_engine*u,uc_mem_type t,uint64_t a,int sz,int64_t val,void*v){
    Ref*r=v;(void)u;(void)t;
    if(a==VDP_CTRL)evt(r,(uint32_t)a,(unsigned)sz,(uint32_t)val);
}
static void uc_code(uc_engine*u,uint64_t addr,uint32_t size,void*v){
    Ref*r=v;(void)size;
    if(addr==0xC5BB6u){
        uint32_t pc=0x07A0u,sp=0;
        assert(r->calls<2u);
        r->call_pc[r->calls++]=(uint32_t)addr;
        assert(uc_reg_read(u,UC_M68K_REG_A7,&sp)==UC_ERR_OK);
        sp+=4u;/* JSR's original return address has been pushed. */
        assert(uc_reg_write(u,UC_M68K_REG_A7,&sp)==UC_ERR_OK);
        assert(uc_reg_write(u,UC_M68K_REG_PC,&pc)==UC_ERR_OK);
    }else if(addr==0xC5BF4u){
        uint32_t pc=RETURN;
        assert(r->calls<2u);
        r->call_pc[r->calls++]=(uint32_t)addr;
        assert(uc_reg_write(u,UC_M68K_REG_PC,&pc)==UC_ERR_OK);
    }else if(addr==0x7D4u){
        uint8_t idle[2]={0,0};
        assert(uc_mem_write(u,VDP_CTRL,idle,sizeof(idle))==UC_ERR_OK);
        r->polled++;
    }
}
static bool invalid_access(uc_engine*u,uc_mem_type type,uint64_t addr,int size,int64_t value,void*v) {
    uint32_t pc=0,a6=0,sp=0; (void)v; (void)value;
    uc_reg_read(u,UC_M68K_REG_PC,&pc);uc_reg_read(u,UC_M68K_REG_A6,&a6);uc_reg_read(u,UC_M68K_REG_A7,&sp);
    fprintf(stderr,"INVALID type=%d address=%08llX size=%d PC=%08X A6=%08X SP=%08X\n",type,(unsigned long long)addr,size,pc,a6,sp);
    return false;
}
static void put32(uint8_t *ram,uint32_t a,uint32_t v){
    ram[(a+0u)&65535u]=(uint8_t)(v>>24u);
    ram[(a+1u)&65535u]=(uint8_t)(v>>16u);
    ram[(a+2u)&65535u]=(uint8_t)(v>>8u);
    ram[(a+3u)&65535u]=(uint8_t)v;
}
static void die(const char*what,uc_err e){
    fprintf(stderr,"%s: %s\n",what,uc_strerror(e));exit(3);
}
static void uc_ok(uc_err e,const char *msg){if(e!=UC_ERR_OK)die(msg,e);}
int main(int argc,char**argv){
    uc_engine*uc=NULL;uc_hook wh,ch,ih;
    Ref *orig=calloc(1,sizeof(Ref)),*native=calloc(1,sizeof(Ref));
    uint8_t *rom=malloc(ROM_LEN);FILE*fp;
    unsigned cases=0;
    if(argc!=2||!rom||!orig||!native)return 2;
    fp=fopen(argv[1],"rb");if(!fp)return 2;
    if(fread(rom,1,ROM_LEN,fp)!=ROM_LEN||fgetc(fp)!=EOF||
       !zt_test_is_exact_retail_rom(rom,ROM_LEN))return 2;
    fclose(fp);
    uc_ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open");
    uc_ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"model");
    uc_ok(uc_mem_map(uc,0,ROM_LEN,UC_PROT_ALL),"ROM map");
    uc_ok(uc_mem_write(uc,0,rom,ROM_LEN),"ROM write");
    uc_ok(uc_mem_map(uc,RAM_START,RAM_LEN,UC_PROT_ALL),"RAM map");
    uc_ok(uc_mem_map(uc,0xC00000u,0x1000u,UC_PROT_ALL),"VDP map");
    uc_ok(uc_hook_add(uc,&wh,UC_HOOK_MEM_WRITE,uc_write,orig,VDP_CTRL,VDP_CTRL+1u),"write hook");
    uc_ok(uc_hook_add(uc,&ch,UC_HOOK_CODE,uc_code,orig,1u,0u),"code hook");
    uc_ok(uc_hook_add(uc,&ih,UC_HOOK_MEM_INVALID,invalid_access,orig,1u,0u),"invalid hook");
    for(unsigned entries=0;entries<3u;++entries){
        ZTBus b={native,r8,r16,r32,w8,w16,w32,sr};
        uint32_t a6=0xFF8000u,sp=STACK,sr_cpu=0x2300u,pc=0,flushed=999u;
        uint32_t fake_vdp=0;
        memset(orig,0,sizeof(*orig));memset(native,0,sizeof(*native));
        put32(orig->ram,0xFF0036u,0xFF0544u+entries*14u);
        for(unsigned j=0;j<entries;++j){
            uint32_t a=0xFF0544u+j*14u;
            put32(orig->ram,a+0u,0x93019402u+j);
            put32(orig->ram,a+4u,0x95129635u+j);
            put32(orig->ram,a+8u,0x9744C123u+j);
            orig->ram[(a+12u)&65535u]=0u;
            orig->ram[(a+13u)&65535u]=0x84u;
        }
        put32(orig->ram,0xFF0544u+entries*14u,0xFFFFFFFFu);
        memcpy(native->ram,orig->ram,RAM_LEN);
        uc_ok(uc_mem_write(uc,RAM_START,orig->ram,RAM_LEN),"RAM write");
        uc_ok(uc_mem_write(uc,VDP_CTRL,&fake_vdp,4u),"VDP idle");
        uc_ok(uc_reg_write(uc,UC_M68K_REG_SR,&sr_cpu),"SR");
        uc_ok(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6");
        uc_ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7");
        uc_ok(uc_emu_start(uc,0x79Au,RETURN,0,10000),"run original");
        uc_ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC");
        assert(pc==RETURN);
        uc_ok(uc_reg_read(uc,UC_M68K_REG_SR,&sr_cpu),"SR read");
        uc_ok(uc_mem_read(uc,RAM_START,orig->ram,RAM_LEN),"RAM read");
        if(zt_vdp_command_flush_r40(&b,callback,native,0x2308u,32u,8u,&flushed)!=0){
            fputs("Native flush failed\n",stderr);return 4;
        }
        if(flushed!=entries||orig->n!=native->n||orig->calls!=native->calls ||
           (memcmp(orig->ram,native->ram,0x6ffeu)!=0 ||
            memcmp(orig->ram+0x7000u,native->ram+0x7000u,RAM_LEN-0x7000u)!=0) ||
           sr_cpu!=native->sr){
            for(unsigned k=0;k<RAM_LEN;k++)if(orig->ram[k]!=native->ram[k]){fprintf(stderr,"RAM difference at FF%04X: orig=%02X native=%02X\n",k,orig->ram[k],native->ram[k]);break;}
            fprintf(stderr,"State mismatch entries=%u flush=%u events=%u/%u calls=%u/%u SR=%04X/%04X\n",
                    entries,flushed,orig->n,native->n,orig->calls,native->calls,sr_cpu,native->sr);return 4;
        }
        for(unsigned j=0;j<orig->n;++j){
            Event x=orig->event[j],y=native->event[j];
            if(x.addr!=y.addr||x.value!=y.value||x.size!=y.size){
                fprintf(stderr,"VDP %u mismatch event %u: %06X/%u/%08X versus %06X/%u/%08X\n",
                    entries,j,x.addr,x.size,x.value,y.addr,y.size,y.value);return 4;
            }
        }
        for(unsigned j=0;j<orig->calls;++j){
            if(orig->call_pc[j]!=native->call_pc[j]){
                fprintf(stderr,"callback mismatch %u %u\n",entries,j);return 4;
            }
        }
        ++cases;
    }
    printf("PASS R142 retail 68000 $079A queue: %u scenarios, exact VDP writes, RAM (excluding 2-byte original stack save), SR and callback order\n",cases);
    uc_close(uc);free(rom);free(orig);free(native);return 0;
}
