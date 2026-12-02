#include "level_loader_r4.h"
#include <stdint.h>
#define RAM 0xFF0000u

int zt_level_init_102c(const ZTBus *b, uint8_t sel, ZTLevelLoadR4 *o) {
    uint16_t env=(uint16_t)((sel>>4)&3u);
    uint16_t level=(uint16_t)(sel&15u);
    static const uint8_t secure[9]={'*','S','E','C','U','R','E','D','*'};
    uint32_t src;
    uint16_t i,j;
    if(!b || !b->write8 || !b->write16 || !o) return -1;
    b->write16(b->context,RAM+0x2724u,0);
    b->write16(b->context,RAM+0x272Au,0);
    b->write16(b->context,RAM+0x272Cu,0);
    b->write16(b->context,RAM+0x272Eu,0);
    b->write16(b->context,RAM+0x2730u,0xFFFFu);
    b->write8(b->context,RAM+0x26F0u,0);
    b->write8(b->context,RAM+0x26F1u,0);
    b->write8(b->context,RAM+0x2726u,0x65);
    b->write16(b->context,RAM+0x2728u,0);
    b->write8(b->context,RAM+0x1074u,0);
    b->write8(b->context,RAM+0x1077u,3);
    b->write16(b->context,RAM+0x271Au,0);
    b->write16(b->context,RAM+0x271Cu,env);
    if(env!=1u) b->write16(b->context,RAM+0x271Au,1u);
    b->write16(b->context,RAM+0x1028u,level);
    b->write16(b->context,RAM+0x272Au,level);
    for(i=0;i<level;i++) for(j=0;j<9u;j++)
        b->write8(b->context,RAM+0x273Cu+(uint32_t)i*9u+j,secure[j]);
    src=env==0u ? 0x15A10Au : env==1u ? 0x160424u : 0x16602Cu;
    *o=(ZTLevelLoadR4){sel,env,level,src,0};
    return 0;
}

int zt_level_copy_10dc(const uint8_t *rom,size_t len,const ZTBus *b,ZTLevelLoadR4 *s) {
    /* Recovered 5 sequential (A0)+ -> (A1)+ DBF loops.
       Their destinations are A6-relative, A6=$FF8000. */
    static const uint16_t dest[5]={0x63C6u,0x73C6u,0x7BC6u,0x7CD6u,0x7CC6u};
    static const size_t counts[5]={4096u,2048u,256u,16384u,16u};
    size_t i,j,pos;
    if(!rom || !b || !b->write8 || !s) return -1;
    if(s->rom_data_offset>len || len-s->rom_data_offset<22800u) return -2;
    pos=s->rom_data_offset;
    for(i=0;i<5;i++) for(j=0;j<counts[i];j++)
        b->write8(b->context,RAM+dest[i]+(uint32_t)j,rom[pos++]);
    s->bytes_copied=pos-s->rom_data_offset;
    return 0;
}
