#include "native_raster_r65.h"

int zt_r65_scatter_44(uint8_t *destination,size_t destination_bytes,
                      const uint8_t *source,size_t source_bytes) {
    if (!destination || !source || destination_bytes<ZT_R65_SCATTER_DEST_SPAN ||
        source_bytes<ZT_R65_SCATTER_BYTES) return -1;
    /* Do not substitute memcpy: original sequence must preserve forward
     * per-instruction memory behavior when source overlaps destination. */
    for (unsigned i=0;i<ZT_R65_SCATTER_BYTES;i++) {
        destination[i*ZT_R65_SCATTER_STRIDE]=source[i];
    }
    return ZT_R65_SCATTER_BYTES;
}
