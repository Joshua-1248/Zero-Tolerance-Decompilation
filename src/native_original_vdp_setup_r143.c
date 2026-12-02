#include "native_original_vdp_setup_r143.h"
#include <stdint.h>
int zt_native_original_vdp_setup_r143(const ZTBus *b, uint32_t pc) {
    static const uint16_t regs[] = {
        0x8004u, 0x8164u, 0x8230u, 0x8330u, 0x8407u,
        0x855Cu, 0x8700u, 0x8A00u, 0x8C81u, 0x8D2Fu,
        0x8F02u, 0x9011u, 0x9100u, 0x9200u
    };
    unsigned count;
    if (!zt41_writer(b)) return -1;
    if (pc == 0x01F610u || pc == 0x01F62Cu) {
        b->write32(b->context, 0xC00004u,
                   pc == 0x01F610u ? 0xC0000000u : 0x40000000u);
        count = pc == 0x01F610u ? 64u : 32768u;
        for(unsigned i=0u;i<count;i++) b->write16(b->context,0xC00000u,0u);
        return 0;
    }
    if (pc != 0x01F578u) return -2;
    /* $1F578-$1F5D4 MOV.W immediate,-(VDP control), with original
       $FF291C variant of register 0x8B, then $1F5D6 stores a VDP command
       at $FF06F2. The latter is a CPU RAM write, not a VDP write. */
    for(unsigned i=0u;i<8u;i++) b->write16(b->context,0xC00004u,regs[i]);
    b->write16(b->context,0xC00004u,
               b->read16(b->context,0xFF291Cu)==0x2100u ? 0x8B08u : 0x8B00u);
    for(unsigned i=8u;i<14u;i++) b->write16(b->context,0xC00004u,regs[i]);
    b->write32(b->context,0xFF06F2u,0x78000002u);
    return 0;
}
