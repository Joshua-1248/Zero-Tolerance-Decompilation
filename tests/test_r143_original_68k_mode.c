/* Developer-only original 68000 $1D46 mode entry to $11286 / $D494.
 * Stop at external JMP boundary; explicitly DOES NOT test renderer callback. */
#include "native_original_mode_r143.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ROMLEN 0x200000u
#define RAM 0xFF0000u
#define RETURN 0x1FFFFEu
#define SP 0xFF7000u
typedef struct {const uint8_t *rom;uint8_t ram[65536];uint32_t target;} State;
static uint8_t rd8(void*ctx,uint32_t a){State*s=ctx;return a<ROMLEN?s->rom[a]:s->ram[a&65535u];}
static uint16_t rd16(void*ctx,uint32_t a){return (uint16_t)((uint16_t)rd8(ctx,a)<<8u|rd8(ctx,a+1u));}
static uint32_t rd32(void*ctx,uint32_t a){return (uint32_t)rd16(ctx,a)<<16u|rd16(ctx,a+2u);}
static void wr8(void*ctx,uint32_t a,uint8_t n){State*s=ctx;s->ram[a&65535u]=n;}
static void wr16(void*ctx,uint32_t a,uint16_t n){wr8(ctx,a,(uint8_t)(n>>8u));wr8(ctx,a+1u,(uint8_t)n);}
static void wr32(void*ctx,uint32_t a,uint32_t n){wr16(ctx,a,(uint16_t)(n>>16u));wr16(ctx,a+2u,(uint16_t)n);}
static void hook(uc_engine*uc,uint64_t a,uint32_t size,void*user){State*s=user;(void)size;s->target=(uint32_t)a;uc_emu_stop(uc);}
static int cb(void*ctx,const ZTBus*bus,uint32_t pc,ZT44MenuRegs*r){State*s=ctx;(void)bus;(void)r;s->target=pc;return 0;}
static int ok(uc_err err,const char*s){if(err==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",s,uc_strerror(err));return 0;}
static void put16(uint8_t *r,uint32_t addr,uint16_t v){r[addr&65535u]=(uint8_t)(v>>8);r[(addr+1u)&65535u]=(uint8_t)v;}
static void put32(uint8_t *r,uint32_t addr,uint32_t v){put16(r,addr,(uint16_t)(v>>16));put16(r,addr+2u,(uint16_t)v);}
int main(int argc,char**argv){
 const uint16_t selectors[]={0u,1u,2u,3u,4u,5u,0xffffu};
 uint8_t*rom=malloc(ROMLEN);State *ref=calloc(1,sizeof(*ref)),*nat=calloc(1,sizeof(*nat));
 uc_engine*uc=NULL;uc_hook ah,bh;FILE*f;unsigned cases=0;
 if(argc!=2||!rom||!ref||!nat)return 2;
 f=fopen(argv[1],"rb");if(!f)return 2;
 if(fread(rom,1,ROMLEN,f)!=ROMLEN||fgetc(f)!=EOF||!zt_test_is_exact_retail_rom(rom,ROMLEN))return 2;
 fclose(f);ref->rom=nat->rom=rom;
 if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open")||
    !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"cpu")||
    !ok(uc_mem_map(uc,0,ROMLEN,UC_PROT_ALL),"map ROM")||
    !ok(uc_mem_map(uc,RAM,65536u,UC_PROT_ALL),"map RAM")||
    !ok(uc_mem_write(uc,0,rom,ROMLEN),"ROM")||
    !ok(uc_hook_add(uc,&ah,UC_HOOK_CODE,(void*)hook,ref,0x011286u,0x011286u),"hook 11286")||
    !ok(uc_hook_add(uc,&bh,UC_HOOK_CODE,(void*)hook,ref,0x00D494u,0x00D494u),"hook D494"))return 3;
 for(unsigned gate=0;gate<2;gate++)for(unsigned sel=0;sel<sizeof(selectors)/sizeof(selectors[0]);sel++)for(unsigned old=0;old<2;old++){
    uint32_t a6=0xFF8000u,sp=SP-4u,d0=0x9ABC0000u|selectors[sel];
    uint32_t got_d0=0,pc=0;uint16_t sr=0x2300u;
    ZT44MenuRegs r={0};const ZTBus b={nat,rd8,rd16,rd32,wr8,wr16,wr32,NULL};
    memset(ref->ram,0xA5,sizeof(ref->ram));ref->target=nat->target=0;
    /* Real gates and active slots: original 68000 writes only the selected mode's fields. */
    put16(ref->ram,0xFF0F9Eu,gate?0x8000u:0u);  /* A6-28578 */
    put16(ref->ram,0xFF0FA0u,0x8000u);            /* A6-28576 */
    put16(ref->ram,0xFF0EB2u,old?selectors[sel]:0xFFFFu); /* A6-29006 */
    put32(ref->ram,SP-4u,RETURN);
    memcpy(nat->ram,ref->ram,sizeof(ref->ram));
    if(!ok(uc_mem_write(uc,RAM,ref->ram,sizeof(ref->ram)),"RAM")||
       !ok(uc_reg_write(uc,UC_M68K_REG_SR,&sr),"SR")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
       !ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"A7")||
       !ok(uc_reg_write(uc,UC_M68K_REG_D0,&d0),"D0")||
       !ok(uc_emu_start(uc,0x001D46u,RETURN,0,1000),"M68000 $1D46")||
       !ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"PC")||
       !ok(uc_reg_read(uc,UC_M68K_REG_D0,&got_d0),"D0")||
       !ok(uc_mem_read(uc,RAM,ref->ram,sizeof(ref->ram)),"RAM out"))return 3;
    r.d0=d0;
    if(zt_native_original_mode_1d46(&b,&r,cb,nat)!=0)return 4;
    if(ref->target && pc!=ref->target){fprintf(stderr,"bad ref pc %x target %x\n",pc,ref->target);return 4;}
    if(ref->target != nat->target || got_d0 != r.d0){
       fprintf(stderr,"branch mismatch gate=%u selector=%u old=%u: %x/%x, d0=%x/%x\n",gate,selectors[sel],old,ref->target,nat->target,got_d0,r.d0);return 4;
    }
    if(memcmp(ref->ram+0x0E80u,nat->ram+0x0E80u,0x180u)!=0){
       for(unsigned i=0x0E80u;i<0x1000u;i++) {
           if(ref->ram[i]!=nat->ram[i]) {
               fprintf(stderr,"RAM diff gate=%u selector=%u old=%u at FF%04X: %02x/%02x\n",gate,selectors[sel],old,i,ref->ram[i],nat->ram[i]);
               break;
           }
       }
       return 4;
    }
    cases++;
 }
 printf("PASS R143 $001D46 original 68000 mode gate vs native C: %u branch/register/RAM scenarios\n",cases);
 uc_close(uc);free(rom);free(ref);free(nat);return 0;
}
