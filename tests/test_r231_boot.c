/* Execute actual generated host-adapted startup and New Game entries with
 * synthetic ROM data. Stop at known call boundaries before ROM artwork or
 * real menu data is required. This is not a retail boot-to-gameplay test. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

extern void f_000A22(ZTCpu *c);
extern void f_000DD2(ZTCpu *c);
extern void f_000E0A(ZTCpu *c);
extern void f_000E10(ZTCpu *c);
static ZTR158Game g;
static uint8_t rom[0x200000];
static uint32_t observed, call_return;
static unsigned splash_entries;
#define STOP_MARKER 0x231u
static void observe(ZTCpu *c){
    c->raster_at=INT64_MIN;
    switch(c->last_pc){
    case 0x5711e: case 0x1cdee:
        splash_entries++;
        /* Disabled case stops on entering the first original splash. */
        break;
    case 0x1cf36: case 0xcaa4e: case 0xc6362: case 0x102c:
        break;
    default: return;
    }
    observed=c->last_pc;
    call_return=RD32(c,c->a[7]);
    zt_cpu_fault(c,c->last_pc,STOP_MARKER);
}
static void reset(unsigned skip){
    memset(&g,0,sizeof g);
    g.boot_mode=1; g.r231_skip_boot=skip;
    g.cpu.ram=g.ram;g.cpu.rom=rom;g.cpu.rom_len=sizeof rom;
    g.cpu.user=&g;g.cpu.io_write=zt_r158_io_write;g.cpu.io_read=zt_r158_io_read;
    g.cpu.a[6]=0xff8000;g.cpu.a[7]=0xfff000;
    g.cpu.irq_at=INT64_MAX;g.cpu.step_limit=5000;
    g.cpu.raster_hook=observe;g.cpu.raster_at=INT64_MIN;
    observed=call_return=splash_entries=0;
}
static void startup(unsigned skip){
    reset(skip);
    f_000A22(&g.cpu);
    assert(g.cpu.fault && g.cpu.fault_info==STOP_MARKER);
    assert(g.ram[0x2708]==0 && g.ram[0x2709]==3); /* original mode 3 */
    assert(g.cpu.a[7]==(skip?0xffeff8u:0xffeffcu));
    if(skip){
        assert(observed==0x1cf36 && call_return==0x1c9e0 && splash_entries==0);
        assert(g.r231_skipped_calls==2 && g.vblanks==0);
    }else{
        assert(observed==0x5711e && call_return==0xa32 && splash_entries==1);
        assert(!g.r231_skipped_calls);
    }
    printf("PASS R231 adapted startup skip=%u reaches $%06X, skips=%u, VBlanks=%llu\n",skip,observed,g.r231_skipped_calls,(unsigned long long)g.vblanks);
}
static void new_game(unsigned skip){
    /* Original post-title New Game paths; option must not intercept any. */
    reset(skip);g.r231_skipped_calls=skip*2;g.cpu.z=1;
    f_000DD2(&g.cpu);
    assert(g.cpu.fault_info==STOP_MARKER && observed==0xcaa4e && call_return==0xdf8);
    assert(g.r231_skipped_calls==skip*2);
    reset(skip);g.r231_skipped_calls=skip*2;
    f_000E0A(&g.cpu);
    assert(g.cpu.fault_info==STOP_MARKER && observed==0xc6362 && call_return==0xe10);
    assert(g.r231_skipped_calls==skip*2);
    reset(skip);g.r231_skipped_calls=skip*2;
    f_000E10(&g.cpu);
    assert(g.cpu.fault_info==STOP_MARKER && observed==0x102c && call_return==0xe14);
    assert(g.r231_skipped_calls==skip*2);
    printf("PASS R231 New Game calls briefing, character selection, level entry with skip=%u\n",skip);
}
static unsigned callbacks;
static void stub(ZTCpu *c){callbacks++; assert(RD32(c,c->a[7])==0xa32u);c->a[7]+=4;}
static void no_scratch_skip(void){
    reset(1);ZTCpu scratch=g.cpu;
    callbacks=0;zt_r231_boot_intro_call(&scratch,stub,0xa32u);
    assert(callbacks==1 && !g.r231_skipped_calls && scratch.a[7]==g.cpu.a[7]);
    g.boot_mode=0;zt_r231_boot_intro_call(&g.cpu,stub,0xa32u);
    assert(callbacks==2 && !g.r231_skipped_calls);
    puts("PASS R231 copied CPU and non-boot game cannot skip intro calls");
}
int main(void){startup(0);startup(1);new_game(0);new_game(1);no_scratch_skip();return 0;}
