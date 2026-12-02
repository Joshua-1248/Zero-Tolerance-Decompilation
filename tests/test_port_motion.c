#include "port.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint16_t word_at(const ZTNativePort *p, unsigned at) {
    return (uint16_t)(((uint16_t)p->native.ram[at] << 8u) |
                      p->native.ram[at+1u]);
}

int main(int argc, char **argv) {
    ZTNativePort *p;
    ZTNativePort *saved;
    unsigned ticks=0u;
    unsigned long long digest = 1469598103934665603ull;
    if (argc != 2) return 2;
    p = (ZTNativePort *)calloc(1u, sizeof(*p));
    saved = (ZTNativePort *)malloc(sizeof(*saved));
    assert(p && saved);
    assert(zt_port_step_player_slice(p, 0u, 0u) == -1);
    assert(zt_port_load_rom(p, argv[1]) == 0);
    assert(zt_port_step_player_slice(p, 0u, 0u) == -1);
    for (unsigned w=0u;w<3u;w++) for (unsigned l=0u;l<16u;l++) {
        assert(zt_port_load_level(p,w,l) == 0);
        assert(word_at(p,0x0DECu) == p->spawn.world_x);
        assert(word_at(p,0x0DEEu) == p->spawn.world_y);
        memcpy(saved,p,sizeof(*saved));
        assert(zt_port_step_player_slice(p,0x20u,0u) == -3);
        assert(memcmp(saved,p,sizeof(*saved)) == 0);
        /* Test 32 original input/smoothing/collision/corner slices per map. The
         * complete original game loop is NOT simulated here. */
        for (unsigned i=0u;i<32u;i++) {
            uint8_t buttons=(uint8_t)(i<16u?0x01u:0u);
            int result=zt_port_step_player_slice(p,buttons,buttons);
            assert(result == 0 || result == 1);
            assert(p->native.unsupported_reads == 0u);
            assert(p->native.unsupported_writes == 0u);
            for (unsigned k = 0x0DECu; k <= 0x0E89u; k++) {
                digest ^= p->native.ram[k];
                digest *= 1099511628211ull;
            }
            ticks++;
        }
        memcpy(saved,p,sizeof(*saved));
        p->native.ram[0x1024u] ^= 0x01u;
        assert(zt_port_step_player_slice(p,0u,0u) == -2);
        /* A bad current grid pointer must be rejected and never overwritten. */
        assert(p->native.ram[0x1024u] == (uint8_t)(saved->native.ram[0x1024u] ^ 0x01u));
        memcpy(p,saved,sizeof(*p));
        p->bus.context = &p->native;
    }
    /* An actual failed collision probe must roll back both position and
     * R10 movement smoothing: no half-committed partial game tick. */
    assert(zt_port_load_level(p, 1u, 0u) == 0);
    p->native.ram[0x0DECu] = 0xFFu;
    p->native.ram[0x0DEDu] = 0x00u;
    p->native.ram[0x0DEEu] = 0xFFu;
    p->native.ram[0x0DEFu] = 0x00u;
    p->native.ram[0x0E82u] = 0x01u;
    p->native.ram[0x0E83u] = 0x00u;
    p->native.ram[0x0E00u] = 0x01u;
    p->native.ram[0x0E01u] = 0x00u;
    p->native.ram[0x0E02u] = 0x01u;
    p->native.ram[0x0E03u] = 0x00u;
    memcpy(saved, p, sizeof(*saved));
    assert(zt_port_step_player_slice(p, 0x01u, 0u) == -5);
    assert(memcmp(saved, p, sizeof(*saved)) == 0);
    /* Exercise an actual native R12 correction rather than only linking it.
     * The ROM's shape table maps property #1 to a solid neighbor.  A tiny
     * residual step stays within tile (16,16), but its east wall must clamp
     * the fractional x byte to 0xDF.  No synthesized world renderer is used. */
    assert(zt_port_load_level(p, 1u, 0u) == 0);
    {
        const unsigned base = (unsigned)(p->grid.grid_address & 0xffffu);
        const unsigned east = 16u * 32u + 17u;
        assert(base <= 65536u - 1024u);
        assert(p->native.rom[0xE23Eu + 1u] == 1u);
        p->native.ram[base + east] = 0xFEu;
        p->native.ram[0x7BC6u + 0xFEu] = 1u;
        p->native.ram[0x0DECu] = 0x10u;
        p->native.ram[0x0DEDu] = 0xE1u;
        p->native.ram[0x0DEEu] = 0x10u;
        p->native.ram[0x0DEFu] = 0xB4u;
        p->native.ram[0x0DF0u] = 0u;
        p->native.ram[0x0DF1u] = 8u;
        p->native.ram[0x0DF2u] = 0u;
        p->native.ram[0x0DF3u] = 0u;
        for (unsigned i = 0x0E7Eu; i <= 0x0E89u; ++i)
            p->native.ram[i] = 0u;
        p->native.ram[0x0E00u] = 0u;
        p->native.ram[0x0E01u] = 0u;
        p->native.ram[0x0E02u] = 0u;
        p->native.ram[0x0E03u] = 0u;
        assert(zt_port_step_player_slice(p, 0u, 0u) == 1);
        assert(word_at(p, 0x0DECu) == 0x10DFu);
        assert(word_at(p, 0x0DEEu) == 0x10B4u);
    }
    zt_port_free(p);
    free(saved);
    free(p);
    printf("PASS R126 original R10/R11/R12 RAM-backed player slices: %u across 48 maps, digest=%016llx, atomic rollback and stale-map rejection\n", ticks, digest);
    return 0;
}
