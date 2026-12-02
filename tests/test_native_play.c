#include "native_play_input.h"
#include "native_raster_present.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    uint8_t *ram = (uint8_t *)calloc(65536u, 1u);
    uint8_t *out = (uint8_t *)malloc(ZT_R59_DEBUG_PIXELS + 2u);
    unsigned char visited[ZT_R59_FRAME_BYTES] = {0};
    unsigned count = 0;
    const unsigned base = ZT_R59_FRAME_BASE & 0xffffu;
    assert(ram && out);
    assert(zt_native_play_buttons(ZT_KEY_FORWARD) == 0x01u);
    assert(zt_native_play_buttons(ZT_KEY_BACKWARD) == 0x02u);
    assert(zt_native_play_buttons(ZT_KEY_LEFT) == 0x04u);
    assert(zt_native_play_buttons(ZT_KEY_RIGHT) == 0x08u);
    assert(zt_native_play_buttons(ZT_KEY_MODIFIER | ZT_KEY_LEFT) == 0x44u);
    assert(zt_native_play_buttons(ZT_KEY_JUMP) == 0x41u);
    assert(zt_native_play_buttons(ZT_KEY_JUMP | ZT_KEY_FORWARD | ZT_KEY_RIGHT) == 0x49u);
    assert(zt_native_play_buttons(0u) == 0u);
    /* Exercise every possible key combination, ensure no fire/select bits. */
    for (unsigned k = 0; k < 64u; ++k) {
        uint8_t bits = zt_native_play_buttons(k);
        assert(!(bits & 0x30u));
        assert(!!(bits & 0x01u) == !!(k & (ZT_KEY_FORWARD|ZT_KEY_JUMP)));
        assert(!!(bits & 0x02u) == !!(k & ZT_KEY_BACKWARD));
        assert(!!(bits & 0x40u) == !!(k & (ZT_KEY_MODIFIER|ZT_KEY_JUMP)));
    }
    /* Every interleaved byte must occur in exactly one pixel position. */
    for (unsigned y = 0; y < 80u; ++y) for (unsigned x = 0; x < 128u; ++x) {
        unsigned at = 80u*(x & ~3u)+(x & 3u)+4u*y;
        assert(at < ZT_R59_FRAME_BYTES && !visited[at]);
        visited[at] = 1u;
        ram[base + at] = (uint8_t)((x * 3u + y * 7u) & 255u);
    }
    for (unsigned j=0; j < ZT_R59_FRAME_BYTES; ++j) {assert(visited[j]);count++;}
    memset(out, 0xcc, ZT_R59_DEBUG_PIXELS+2u);
    assert(zt_r59_unpack_debug(ram,65536u,out+1u,ZT_R59_DEBUG_PIXELS)==0);
    assert(out[0]==0xcc && out[ZT_R59_DEBUG_PIXELS+1u]==0xcc);
    for (unsigned y=0; y<80u; ++y) for (unsigned x=0; x<128u; ++x)
        assert(out[1u+y*128u+x]==(uint8_t)((x*3u+y*7u)&255u));
    memset(out,0xab,ZT_R59_DEBUG_PIXELS+2u);
    assert(zt_r59_unpack_debug(ram,base+ZT_R59_FRAME_BYTES-1u,out+1u,ZT_R59_DEBUG_PIXELS)==-1);
    assert(zt_r59_unpack_debug(ram,65536u,out+1u,ZT_R59_DEBUG_PIXELS-1u)==-1);
    assert(zt_r59_unpack_debug(NULL,65536u,out+1u,ZT_R59_DEBUG_PIXELS)==-1);
    assert(zt_r59_unpack_debug(ram,65536u,NULL,ZT_R59_DEBUG_PIXELS)==-1);
    for (unsigned i=0;i<ZT_R59_DEBUG_PIXELS+2u;++i) assert(out[i]==0xab);
    free(out);free(ram);
    printf("PASS native R10 input mapping, %u/10240 original raster address mapping, range rollback\n",count);
    return 0;
}
