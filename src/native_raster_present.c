#include "native_raster_present.h"

int zt_r59_unpack_debug(const uint8_t *ram, size_t ram_length,
                        uint8_t *indices, size_t indices_length) {
    const size_t base = (size_t)(ZT_R59_FRAME_BASE & 0xFFFFu);
    if (!ram || !indices || ram_length < base + ZT_R59_FRAME_BYTES ||
        indices_length < ZT_R59_DEBUG_PIXELS) return -1;
    /* The renderer's original 4-way column interleave is a permutation of
     * the 10,240 original framebuffer bytes. Exact source address, not a
     * generated or guessed palette/conversion routine. */
    for (unsigned y = 0; y < ZT_R59_DEBUG_HEIGHT; ++y) {
        for (unsigned x = 0; x < ZT_R59_DEBUG_WIDTH; ++x) {
            size_t offset = 80u * (x & ~3u) + (x & 3u) + 4u * y;
            indices[y * ZT_R59_DEBUG_WIDTH + x] = ram[base + offset];
        }
    }
    return 0;
}
