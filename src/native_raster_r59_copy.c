#include "native_raster_r59_copy.h"

int zt_r59_vertical_copy_native(uint8_t *dest, size_t dest_len,
                                 const uint8_t *source, size_t source_len,
                                 unsigned rows) {
    unsigned i;
    if (rows > 80u) return -2;
    if (rows == 0u) return 0;
    if (!dest || !source || source_len < (size_t)rows ||
        dest_len <= (size_t)(rows - 1u) * 4u) return -1;
    /* Exact forward ordering of $4766..$48A5; do not use memcpy/memmove. */
    for (i = 0; i < rows; ++i) dest[(size_t)i * 4u] = source[i];
    return 0;
}
