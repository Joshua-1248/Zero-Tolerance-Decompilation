/* Synthetic CPU snapshots, using the actual old/new linked generated CPU.
 * End the fixture at the first instruction outside the selected group's PC
 * set, or the 256-instruction budget. Not a full routine or ROM equivalence test. */
#include "native_m68k_rt_r158.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {uint32_t pc;void (*fn)(ZTCpu *);const uint32_t *pcs;size_t n;} Entry;
#include "r359_fixture_entries.h"
static uint8_t ram[65536],rom[2097152],footprint[65536];
static const Entry *active;
static uint64_t hash;
static unsigned traces,events,inside;
static uint32_t rng;
static uint32_t next(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void add(const void *p,size_t n){const uint8_t *s=p;while(n--){hash^=*s++;hash*=UINT64_C(1099511628211);}}
static void word(uint32_t v){add(&v,sizeof v);}
static uint32_t rd(ZTCpu *c,uint32_t a,unsigned s){(void)c;events++;word(0x5244u);word(a);word(s);uint32_t v=(a*2654435761u)^rng;word(v);return v;}
static void wr(ZTCpu *c,uint32_t a,uint32_t v,unsigned s){(void)c;events++;word(0x5752u);word(a);word(s);word(v);}
static void trace(ZTCpu *c){
    traces++;word(c->last_pc);add(&c->cycles,sizeof c->cycles);size_t l=0,r=active->n;
    while(l<r){size_t m=l+(r-l)/2;if(active->pcs[m]<c->last_pc)l=m+1;else r=m;}
    if(l==active->n||active->pcs[l]!=c->last_pc){FAULT(c,c->last_pc,0x35900003u);return;}
    inside++;
}
int main(int argc,char **argv){
    assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);
    for(size_t e=0;e<sizeof entries/sizeof entries[0];e++){
      active=&entries[e];
      for(unsigned k=0;k<32;k++){
        rng=0x35900001u^(active->pc<<8)^k;assert(rng);ZTCpu c={0};
        memset(footprint,0,sizeof footprint);
        for(size_t i=0;i<sizeof ram;i++)ram[i]=k<4?(uint8_t)(k==0?0:k==1?0xff:k==2?i:i>>8):(uint8_t)next();
        for(unsigned i=0;i<8;i++){c.d[i]=k<4?k:next();c.a[i]=0xff0000u+(next()&0xfffeu);}
        c.a[6]=0xff8000u;c.a[7]=0xfff000u;c.x=k&1;c.n=(k>>1)&1;c.z=(k>>2)&1;c.v=(k>>3)&1;c.cf=(k>>4)&1;
        c.ram=ram;c.rom=rom;c.rom_len=sizeof rom;c.footprint=footprint;c.io_read=rd;c.io_write=wr;c.raster_hook=trace;c.step_limit=256;
        hash=UINT64_C(1469598103934665603);traces=events=inside=0;
        active->fn(&c);assert(inside>=1&&traces<=257&&c.steps<=257);
        add(ram,sizeof ram);add(footprint,sizeof footprint);add(c.d,sizeof c.d);add(c.a,sizeof c.a);word(c.usp);word(c.x);word(c.n);word(c.z);word(c.v);word(c.cf);word(c.imask);word(c.fault);word(c.fault_pc);word(c.fault_info);word(c.last_pc);add(&c.steps,sizeof c.steps);add(&c.cycles,sizeof c.cycles);
        printf("%06x %02u trace=%u inside=%u io=%u steps=%" PRIu64 " cycles=%" PRId64 " fault=%x digest=%016" PRIx64 "\n",active->pc,k,traces,inside,events,c.steps,c.cycles,c.fault_info,hash);
      }
    }
}
