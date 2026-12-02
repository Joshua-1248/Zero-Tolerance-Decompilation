/* Differential check of original 0x1125E weapon selection against original R24 C.
 * We deliberately STUB ONLY the original 0xD760 audio call: this tests the
 * original M68K inventory/sound-dispatch arguments, not the audio routine.
 * The original 2 MiB Genesis ROM is supplied privately at test time.
 */
#include "item_inventory_r24.h"
#include "retail_rom_check.h"
#include <unicorn/unicorn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROM_SIZE (2u*1024u*1024u)
#define RAM_BASE 0x00FF0000u
#define RAM_SIZE 65536u
#define START 0x1125Eu
#define AUDIO_CALL 0xD760u
#define AFTER_AUDIO 0x11268u
#define EXIT_SENTINEL 0x1FFFEu
#define SP 0xFF7000u
static uint32_t seed=0xBAD09051u;
static uint32_t next_random(void){seed=seed*1664525u+1013904223u;return seed;}
static void be16(uint8_t *ram,unsigned off,uint16_t x){ram[off]=(uint8_t)(x>>8);ram[off+1]=(uint8_t)x;}
static void be32(uint8_t *ram,unsigned off,uint32_t x){be16(ram,off,(uint16_t)(x>>16));be16(ram,off+2u,(uint16_t)x);}
static uint32_t read_be32(const uint8_t *r){return (uint32_t)r[0]<<24 | (uint32_t)r[1]<<16 | (uint32_t)r[2]<<8 | r[3];}
static int ok(uc_err e,const char *what){if(e==UC_ERR_OK)return 1;fprintf(stderr,"%s: %s\n",what,uc_strerror(e));return 0;}
typedef struct {unsigned count;unsigned last;} SoundCall;
static void on_sound(void *v,uint16_t id){SoundCall *s=(SoundCall *)v;s->count++;s->last=id;}
static int case_one(uc_engine *uc,const uint8_t *rom,unsigned run,unsigned permutation){
  uint8_t ram[RAM_SIZE],expected[RAM_SIZE],actual[RAM_SIZE];
  uint8_t perm[5]={0,1,2,3,4};
  uint32_t a6=0xFF8000u,sp=SP,pc=0,final_sp=0,d0=0;
  ZTItemInventoryR24 inventory={0};SoundCall sound={0};
  ZTItemHooksR24 hooks={0};
  for(unsigned i=0;i<RAM_SIZE;i++)ram[i]=(uint8_t)(next_random()>>24);
  /* Repeat every valid slot permutation; additional cases shuffle randomly. */
  if(permutation<120u){
    unsigned n=permutation;
    for(unsigned i=0;i<5;i++){
      unsigned x=n%(5u-i);n/=(5u-i);
      uint8_t chosen=perm[i+x];
      for(unsigned j=i+x;j>i;j--)perm[j]=perm[j-1];
      perm[i]=chosen;
    }
  }else{
    for(unsigned i=4;i>0;i--){unsigned j=next_random()%(i+1u);uint8_t t=perm[i];perm[i]=perm[j];perm[j]=t;}
  }
  for(unsigned i=0;i<5;i++){
    unsigned kind=next_random()%15u;
    be16(ram,0x1036u+4u*i,(uint16_t)kind);
    inventory.slots[i].kind=(uint16_t)kind;
    inventory.selected_slots[i]=perm[i];
    ram[0x104Au+i]=perm[i];
  }
  inventory.active_attribute=ram[0x1051u];
  be32(ram,SP-RAM_BASE,EXIT_SENTINEL);
  memcpy(expected,ram,sizeof(expected));
  hooks.sound=on_sound;hooks.context=&sound;
  if(zt_item_cycle_r24(&inventory,rom,ROM_SIZE,&hooks)!=ZT_ITEM_R24_CHANGED ||
     sound.count!=1u || sound.last!=0x6Bu || inventory.unresolved_external!=0u){
    fprintf(stderr,"R24 native C rejected valid inventory case %u\n",run);return 0;
  }
  for(unsigned i=0;i<5;i++)expected[0x104Au+i]=inventory.selected_slots[i];
  expected[0x1051u]=inventory.active_attribute;
  /* The real JSR and BSR each push a return address at SP-4. */
  be32(expected,SP-RAM_BASE-4u,0x11284u);
  if(!ok(uc_mem_write(uc,RAM_BASE,ram,RAM_SIZE),"reset Genesis work RAM")||
     !ok(uc_reg_write(uc,UC_M68K_REG_A6,&a6),"A6")||
     !ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"SP"))return 0;
  if(!ok(uc_emu_start(uc,START,AUDIO_CALL,0,5),"execute original selection sound-call prelude"))return 0;
  if(!ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"sound-call PC")||
     !ok(uc_reg_read(uc,UC_M68K_REG_A7,&sp),"sound-call stack")||
     !ok(uc_reg_read(uc,UC_M68K_REG_D0,&d0),"original sound ID"))return 0;
  uint8_t stack_return[4];
  if(!ok(uc_mem_read(uc,sp,stack_return,4),"read call return"))return 0;
  if(pc!=AUDIO_CALL || (d0&0xffffu)!=0x6Bu || sp!=SP-4u ||
     read_be32(stack_return)!=AFTER_AUDIO){
    fprintf(stderr,"R24 sound JSR mismatch case=%u PC=%X D0=%X SP=%X ret=%X\n",
            run,pc,d0,sp,read_be32(stack_return));return 0;
  }
  /* Stub the hardware/audio callee by returning directly to the ORIGINAL
   * instruction after its JSR; all inventory/attribute instructions remain
   * unmodified and execute from the retail ROM in Unicorn. */
  sp=SP;
  if(!ok(uc_reg_write(uc,UC_M68K_REG_A7,&sp),"sound callback RTS stack")||
     !ok(uc_reg_write(uc,UC_M68K_REG_PC,&(uint32_t){AFTER_AUDIO}),"sound callback RTS PC")||
     !ok(uc_emu_start(uc,AFTER_AUDIO,EXIT_SENTINEL,0,60),"execute original R24 rotation/attribute"))return 0;
  if(!ok(uc_reg_read(uc,UC_M68K_REG_PC,&pc),"return PC")||
     !ok(uc_reg_read(uc,UC_M68K_REG_A7,&final_sp),"return SP")||
     !ok(uc_mem_read(uc,RAM_BASE,actual,RAM_SIZE),"read original game RAM"))return 0;
  if(pc!=EXIT_SENTINEL||final_sp!=SP+4u||memcmp(actual,expected,RAM_SIZE)!=0){
    unsigned off=0;while(off<RAM_SIZE&&actual[off]==expected[off])off++;
    fprintf(stderr,"R24 mismatch case=%u perm=%u pc=%X sp=%X diff=%04X actual=%02X C=%02X\n",
            run,permutation,pc,final_sp,off,off<RAM_SIZE?actual[off]:0,off<RAM_SIZE?expected[off]:0);
    return 0;
  }
  return 1;
}
int main(int argc,char **argv){
  uc_engine *uc=NULL;uint8_t *rom=NULL;
  if(argc!=2){fprintf(stderr,"Usage: %s /private/path/to/original_ROM\n",argv[0]);return 2;}
  FILE *f=fopen(argv[1],"rb");if(!f){perror(argv[1]);return 2;}
  rom=malloc(ROM_SIZE);
  if(!rom || fread(rom,1,ROM_SIZE,f)!=ROM_SIZE || fgetc(f)!=EOF){
    fprintf(stderr,"ROM size mismatch\n");fclose(f);free(rom);return 2;
  }fclose(f);
  if(!zt_test_is_exact_retail_rom(rom,ROM_SIZE)){
    fputs("Unrecognized retail ROM SHA-256: refusing differential test\n",stderr);
    free(rom);return 2;
  }
  if(!ok(uc_open(UC_ARCH_M68K,UC_MODE_BIG_ENDIAN,&uc),"open M68K")||
     !ok(uc_ctl_set_cpu_model(uc,UC_CPU_M68K_M68000),"select Genesis M68000")||
     !ok(uc_mem_map(uc,0,0x20000u,UC_PROT_ALL),"map original ROM")||
     !ok(uc_mem_map(uc,RAM_BASE,RAM_SIZE,UC_PROT_ALL),"map work RAM")||
     !ok(uc_mem_write(uc,0,rom,0x20000u),"write unchanged original instructions")){
    if(uc)uc_close(uc);
    free(rom);
    return 3;
  }
  for(unsigned i=0;i<2120u;i++){
    if(!case_one(uc,rom,i,i<120u?i:121u)){
      uc_close(uc);free(rom);return 4;
    }
  }
  uc_close(uc);free(rom);
  puts("PASS original ROM R24 0x1125E/0x11C02 vs native C: 2120 cases, 120 slot permutations, full 64 KiB RAM per case; audio callee explicitly stubbed");
  return 0;
}
