/* R140 ROM-independent fixtures for the exact R91 $001F72-$002020 block. */
#include "native_original_bulk.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint8_t *rom;
    uint32_t ctrl[128];
    uint16_t data[512];
    size_t ctrl_count, data_count;
} Fixture;
static uint8_t rd8(void *ctx,uint32_t a) {
    Fixture *f=ctx;
    if (a<0x200000u)return f->rom[a];
    return 0;
}
static uint16_t rd16(void *ctx,uint32_t a) {
    return (uint16_t)(((uint16_t)rd8(ctx,a)<<8u)|rd8(ctx,a+1u));
}
static uint32_t rd32(void *ctx,uint32_t a) {
    return ((uint32_t)rd16(ctx,a)<<16u)|rd16(ctx,a+2u);
}
static void wr8(void *ctx,uint32_t a,uint8_t v) {(void)ctx;(void)a;(void)v;}
static void wr16(void *ctx,uint32_t a,uint16_t v) {
    Fixture *f=ctx;
    if(a==0xC00000u){assert(f->data_count<512u);f->data[f->data_count++]=v;}
}
static void wr32(void *ctx,uint32_t a,uint32_t v) {
    Fixture *f=ctx;
    if(a==0xC00004u){assert(f->ctrl_count<128u);f->ctrl[f->ctrl_count++]=v;}
    if(a==0xC00000u){wr16(ctx,a,(uint16_t)(v>>16u));wr16(ctx,a,(uint16_t)v);}
}
static void put16(uint8_t *rom,uint32_t a,uint16_t v){rom[a]=(uint8_t)(v>>8u);rom[a+1u]=(uint8_t)v;}
static uint32_t command(uint16_t v){return ((uint32_t)(0x4000u|(v&0x3FFFu))<<16u)|(v>>14u);}
static void setup(Fixture*f,ZT44MenuRegs*r,uint16_t rows,uint16_t cols,
                  uint16_t groups,int16_t relative){
    const uint32_t base=0x12D43Eu;
    memset(r,0,sizeof(*r));
    memset(f->rom,0,0x200000u);
    f->ctrl_count=f->data_count=0u;
    r->a0=base;r->d0=0x00002820u;r->d1=0x0000E000u;
    r->d2=0x18u;r->d3=0x6000u;
    r->d6=0x12340000u;r->d7=0x56780000u;
    put16(f->rom,base,groups);
    put16(f->rom,base+2u,(uint16_t)relative);
    put16(f->rom,base+4u,cols);
    put16(f->rom,base+6u,rows);
    for(unsigned i=0;i<(unsigned)rows*cols && i<256u;i++)
        put16(f->rom,base+8u+2u*i,(uint16_t)(0x1100u+i));
    if(relative>0 && (uint32_t)relative>=8u+(unsigned)cols*rows*2u)
        for(unsigned i=0;i<(unsigned)groups*32u && i<256u;i++)
            f->rom[base+(uint32_t)relative+i]=(uint8_t)(i+1u);
}
int main(void) {
    Fixture *f=calloc(1,sizeof(*f));
    ZTBus b;
    ZT44MenuRegs r, before;
    size_t runs=0;
    assert(f);
    f->rom=calloc(1,0x200000u);assert(f->rom);
    b=(ZTBus){f,rd8,rd16,rd32,wr8,wr16,wr32,NULL};
    for(unsigned rows=1;rows<=9;rows++)for(unsigned cols=1;cols<=12;cols++)
    for(unsigned groups=0;groups<=3;groups++) {
        uint32_t addr=0x12D43Eu+0x0200u;
        setup(f,&r,(uint16_t)rows,(uint16_t)cols,(uint16_t)groups,0x200);
        before=r;
        assert(zt_native_original_bulk_1f72(&b,&r)==0);
        assert(f->ctrl_count==rows+1u);
        assert(f->data_count==(size_t)rows*cols+groups*16u);
        for(unsigned row=0;row<rows;row++)assert(f->ctrl[row]==command((uint16_t)(0xE000u+0x80u*row)));
        assert(f->ctrl[rows]==command(0x2820u));
        for(unsigned i=0;i<rows*cols;i++)
            assert(f->data[i]==(uint16_t)((uint16_t)(0x1100u+i)+0x6141u));
        for(unsigned i=0;i<groups*16u;i++)
            assert(f->data[rows*cols+i]==(uint16_t)(((i*2u+1u)<<8u) | (i*2u+2u)));
        assert(r.a1==before.a0+8u+rows*cols*2u);
        assert(r.a0==addr+groups*32u);
        assert((uint16_t)r.d0==(uint16_t)(0x2820u+groups*32u));
        assert(r.d1==command(0x2820u));
        assert(r.d2==before.d2&&r.d3==before.d3);
        assert(r.d6==0x1234FFFFu&&r.d7==0x5678FFFFu);
        runs++;
    }
    setup(f,&r,3,3,2,0x200);
    before=r;
    put16(f->rom,r.a0+4u,0);
    assert(zt_native_original_bulk_1f72(&b,&r)!=0);
    assert(f->data_count==0&&f->ctrl_count==0);
    assert(memcmp(&r,&before,sizeof(r))==0);
    setup(f,&r,3,3,2,0x200);
    put16(f->rom,r.a0+2u,0x0001u);before=r;
    assert(zt_native_original_bulk_1f72(&b,&r)!=0);
    assert(f->data_count==0&&f->ctrl_count==0);
    assert(memcmp(&r,&before,sizeof(r))==0);
    setup(f,&r,3,3,2,0x200);
    put16(f->rom,r.a0+6u,0);before=r;
    assert(zt_native_original_bulk_1f72(&b,&r)!=0);
    assert(f->data_count==0&&f->ctrl_count==0);
    assert(memcmp(&r,&before,sizeof(r))==0);
    free(f->rom);free(f);
    printf("PASS R140 original VDP bulk transfer %zu synthetic descriptors + preflight rollback\n",runs);
    return 0;
}
