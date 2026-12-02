/* Detached synthetic actor type fixture: actual generated $016B74 dispatch.
 * Stop at the first target instruction before its body executes. Never add
 * these forced inputs to the naturally reached gameplay census. */
#include "native_game_r158.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void f_016B74(ZTCpu *);
static uint8_t rom[2097152],ram[65536];
static unsigned expected,visits;
static void trace(ZTCpu*c){
    if(++visits==7){assert(c->last_pc==expected);FAULT(c,c->last_pc,0x36600001u);}
}
int main(int argc,char **argv){
    assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    for(unsigned i=0;i<138;i++){
        memset(ram,0,sizeof ram);ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=sizeof rom;c.a[0]=0xff4000;c.a[7]=0xfff000;c.step_limit=16;c.raster_hook=trace;
        ram[0x403f]=(uint8_t)i;expected=RD32(&c,0x168dau+4u*i);visits=0;f_016B74(&c);
        assert(c.fault&&c.fault_info==0x36600001u&&c.fault_pc==expected&&visits==7&&c.steps==6&&c.a[7]==0xfff000&&c.a[1]==expected);
        printf("type=%03u target=%06X steps=%llu\n",i,expected,(unsigned long long)c.steps);
    }
    puts("PASS 138 synthetic dispatch lookups; stopped before executing target bodies");return 0;
}
