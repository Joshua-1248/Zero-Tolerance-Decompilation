/* R142: ROM-independent tests of unchanged R91 original 68000 C models.
 * No emulated Z80 readiness or fabricated VDP DMA completion in game code. */
#include "vdp_command_queue_r40.h"
#include "link_stream_r40.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum { QUEUE_BASE = 0xFF0544u, QUEUE_PTR = 0xFF0036u,
       VDP_CTRL = 0xC00004u };
typedef struct {
    uint8_t ram[65536];
    uint32_t ctl[128];
    unsigned ctl_n, status_reads, busy_reads;
    uint16_t sr;
    unsigned ext_calls;
    uint32_t ext[8];
    int reject_external;
    unsigned samples;
} Fixture;
static uint8_t read8(void *v,uint32_t a) {
    Fixture *f=v;
    return f->ram[a & 0xffffu];
}
static uint16_t read16(void *v,uint32_t a) {
    Fixture *f=v;
    if(a==VDP_CTRL){
        ++f->status_reads;
        if(f->busy_reads){--f->busy_reads;return 2u;}
        return 0u;
    }
    return (uint16_t)(((uint16_t)read8(v,a)<<8u)|read8(v,a+1u));
}
static uint32_t read32(void *v,uint32_t a) {
    return ((uint32_t)read16(v,a)<<16u)|read16(v,a+2u);
}
static void write8(void *v,uint32_t a,uint8_t n) {
    Fixture *f=v;
    f->ram[a&0xffffu]=n;
}
static void write16(void *v,uint32_t a,uint16_t n) {
    Fixture *f=v;
    if(a==VDP_CTRL){assert(f->ctl_n<128u);f->ctl[f->ctl_n++]=0x10000u|n;return;}
    write8(v,a,(uint8_t)(n>>8u));write8(v,a+1u,(uint8_t)n);
}
static void write32(void *v,uint32_t a,uint32_t n) {
    Fixture *f=v;
    if(a==VDP_CTRL){assert(f->ctl_n<128u);f->ctl[f->ctl_n++]=n;return;}
    write16(v,a,(uint16_t)(n>>16u));write16(v,a+2u,(uint16_t)n);
}
static void set_sr(void *v,uint16_t sr) {((Fixture*)v)->sr=sr;}
static ZTBus new_bus(Fixture *f) {
    ZTBus bus={f,read8,read16,read32,write8,write16,write32,set_sr};
    return bus;
}
static int external(void *v,const ZTBus *bus,uint32_t pc) {
    Fixture *f=v;
    (void)bus;
    assert(f->ext_calls<8u);
    f->ext[f->ext_calls++]=pc;
    return f->reject_external;
}
static int sample(void *v,const ZTBus *bus,uint32_t pc) {
    Fixture *f=v;
    (void)bus;
    assert(pc==0x804u);
    ++f->samples;
    return 0;
}
static void reset_queue(Fixture *f,ZTBus *b) {
    memset(f,0,sizeof(*f));
    *b=new_bus(f);
    write32(f,QUEUE_PTR,QUEUE_BASE);
    write32(f,QUEUE_BASE,0xffffffffu);
}
static void test_empty(void) {
    Fixture f;ZTBus bus;uint32_t count=999u;
    reset_queue(&f,&bus);
    assert(zt_vdp_command_flush_r40(&bus,external,&f,0x2300u,8u,4u,&count)==0);
    assert(count==0u&&f.ext_calls==2u);
    assert(f.ext[0]==0x0c5bb6u&&f.ext[1]==0x0c5bf4u);
    assert(f.ctl_n==2u&&f.ctl[0]==0x18174u&&f.ctl[1]==0x18164u);
    assert(f.sr==0x2300u&&read32(&f,QUEUE_PTR)==QUEUE_BASE);
    assert(f.status_reads==0u);
}
static void test_block_before_writing(void) {
    Fixture f;ZTBus bus;uint32_t count=999u;
    reset_queue(&f,&bus);
    f.reject_external=-1;
    assert(zt_vdp_command_flush_r40(&bus,external,&f,0x2300u,8u,4u,&count)==-2);
    assert(count==0u&&f.ext_calls==1u&&f.ext[0]==0x0c5bb6u);
    assert(f.ctl_n==0u&&read32(&f,QUEUE_PTR)==QUEUE_BASE);
}
static void test_entries(void) {
    Fixture f;ZTBus bus;uint32_t count=999u;
    reset_queue(&f,&bus);
    assert(zt_vdp_command_enqueue_r40(&bus,0x1234u,0x00456020u,0xabcdU)==0);
    assert(read16(&f,QUEUE_BASE+0u)==0x9334u);
    assert(read16(&f,QUEUE_BASE+2u)==0x9412u);
    assert(read16(&f,QUEUE_BASE+4u)==0x9510u);
    assert(read16(&f,QUEUE_BASE+6u)==0x96b0u);
    assert(read16(&f,QUEUE_BASE+8u)==0x9722u);
    assert(read16(&f,QUEUE_BASE+10u)==0x6bcdu);
    assert(read16(&f,QUEUE_BASE+12u)==0x0082u);
    assert(read32(&f,QUEUE_PTR)==QUEUE_BASE+14u);
    write32(&f,QUEUE_BASE+14u,0xffffffffu);
    f.busy_reads=2u;
    assert(zt_vdp_command_flush_r40(&bus,external,&f,0x2000u,5u,4u,&count)==0);
    assert(count==1u&&f.status_reads==3u&&f.ext_calls==2u);
    assert(f.ctl_n==7u);
    assert(f.ctl[0]==0x18174u);
    assert(f.ctl[1]==0x93349412u);
    assert(f.ctl[2]==0x951096b0u);
    assert(f.ctl[3]==0x97226bcdu);
    assert(f.ctl[4]==0x10082u);
    assert(f.ctl[5]==0x20u);
    assert(f.ctl[6]==0x18164u);
    assert(read32(&f,QUEUE_PTR)==QUEUE_BASE);
}
static void test_busy_rejection(void) {
    Fixture f;ZTBus bus;uint32_t count=999u;
    reset_queue(&f,&bus);
    assert(zt_vdp_command_enqueue_r40(&bus,2u,0x1234u,0x4567u)==0);
    write32(&f,QUEUE_BASE+14u,0xffffffffu);
    f.busy_reads=100u;
    assert(zt_vdp_command_flush_r40(&bus,external,&f,0x2000u,3u,4u,&count)==-4);
    assert(count==0u&&f.ext_calls==1u&&f.status_reads==3u);
    assert(read32(&f,QUEUE_PTR)==QUEUE_BASE+14u);
    assert(f.ctl[f.ctl_n-1u]==0x18164u);
}
static void test_link_handoff(void) {
    Fixture f;ZTBus b;
    reset_queue(&f,&b);
    write16(&f,0xff06dcu,0u);
    assert(zt_link_stream_step_r40(&b,sample,&f)==0);
    assert(f.samples==1u);
    write16(&f,0xff06dcu,1u);write16(&f,0xff06dau,1u);
    write32(&f,0xff06deu,0xff1000u);
    write8(&f,0xff1000u,0x2du);
    assert(zt_link_stream_step_r40(&b,sample,&f)==0);
    assert(f.samples==2u&&read8(&f,0xff002eu)==0x2du);
    assert(read16(&f,0xff2722u)==1u&&read32(&f,0xff06deu)==0xff1001u);
    write16(&f,0xff06dcu,2u);write16(&f,0xff06dau,5u);
    write8(&f,0xff002eu,0x69u);
    assert(zt_link_stream_step_r40(&b,sample,&f)==0);
    assert(read8(&f,0xff1001u)==0x69u&&read16(&f,0xff06dau)==4u);
    assert(f.samples==3u);
}
int main(void) {
    test_empty();test_block_before_writing();test_entries();
    test_busy_rejection();test_link_handoff();
    puts("PASS R142 original $744/$79A VDP queue and $D36 link handoff, no fake Z80 readiness");
    return 0;
}
