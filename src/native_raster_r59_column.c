#include "native_raster_r59_column.h"
#include "native_raster_r59_copy.h"
#include <stdint.h>

/* Verify every source/destination access before performing EITHER callback.
 * Original code would rely on valid machine address maps; native code must
 * reject invalid user-provided buffers without a partial frame mutation. */
static int window_at(const ZTR59RasterMemoryWindow *w, uint32_t address,
                     unsigned rows, unsigned stride, uint8_t **p,
                     size_t *available) {
    size_t offset;
    if (!rows) {
        *p = NULL;
        *available = 0;
        return 0;
    }
    if (!w || !w->bytes || address < w->base_address) return -2;
    offset = (size_t)(address - w->base_address);
    if (offset >= w->length ||
        (size_t)(rows - 1u) > (w->length - offset - 1u) / (size_t)stride)
        return -2;
    *p = w->bytes + offset;
    *available = w->length - offset;
    return 0;
}

typedef struct {
    uint8_t *dest, *source;
    size_t dest_length, source_length;
} RasterSpan;

static int plan_span(RasterSpan *span, unsigned rows, uint32_t a0,
                     uint32_t a5, const ZTR59RasterMemoryWindow *destination,
                     const ZTR59RasterMemoryWindow *source) {
    if (window_at(destination, a0, rows, 4u, &span->dest,
                  &span->dest_length) ||
        window_at(source, a5, rows, 1u, &span->source,
                  &span->source_length)) return -2;
    return 0;
}

int zt_r59_draw_column_native(const ZTR59RasterColumnInput *in,
                              const ZTR59RasterMemoryWindow *destination,
                              const ZTR59RasterMemoryWindow *source,
                              ZTR59RasterColumnOutput *out) {
    ZTR59RasterColumnOutput r = {0};
    ZTR59UpperDispatchInput upper_in;
    ZTR59LowerDispatchInput lower_in;
    RasterSpan upper_span = {0}, lower_span = {0};
    int rc;
    if (!in || !out) return -1;
    rc = zt_r59_plan_top_span_native(&in->top, &r.projection);
    if (rc) return -1;
    r.d0 = r.projection.d0;
    r.d3 = r.projection.d3;
    r.d4 = r.projection.d4;
    r.a4 = r.projection.a4;
    r.a0 = in->a0;
    r.a5 = in->a5;
    r.a3 = in->a3;
    r.sp = in->sp;
    r.next_pc = UINT32_C(0xD71C);

    /* $D6A4 depth cull skips both copy callbacks. */
    if (r.projection.next_pc != UINT32_C(0xD71C)) {
        if (r.projection.next_pc == UINT32_C(0xD6C8)) {
            upper_in.d4 = r.d4;
            upper_in.a0 = r.a0;
            upper_in.a5 = r.a5;
            upper_in.a3 = r.a3;
            upper_in.sp = r.sp;
            rc = zt_r59_prepare_upper_dispatch_native(&upper_in, &r.upper);
            if (rc) return -1;
            r.upper_rows = r.upper.copied_rows;
            r.d4 = r.upper.d4;
            r.a3 = r.upper.a3;
            /* The original unrolled callback changes A0 and A5, then
             * $D6E0 MOVEM.L (SP)+ restores both; D0/D3 are unchanged. */
        }
        lower_in.d0 = r.d0;
        lower_in.d3 = r.d3;
        lower_in.d4 = r.d4;
        lower_in.a0 = r.a0;
        lower_in.a5 = r.a5;
        lower_in.a3 = r.a3;
        lower_in.sp = r.sp;
        rc = zt_r59_prepare_lower_dispatch_native(&lower_in, &r.lower);
        if (rc) return -1;
        r.d4 = r.lower.d4;
        r.a3 = r.lower.a3;
        r.lower_rows = r.lower.copied_rows;
    }
    /* $D6C8/$D6F2 MOVEM save/restores are internally balanced. */
    if (plan_span(&upper_span, r.upper_rows, in->a0, in->a5,
                  destination, source) ||
        plan_span(&lower_span, r.lower_rows, r.lower.a0, r.lower.a5,
                  destination, source)) return -2;
    if (r.upper_rows) {
        rc = zt_r59_vertical_copy_native(upper_span.dest, upper_span.dest_length,
                                          upper_span.source, upper_span.source_length,
                                          r.upper_rows);
        if (rc) return -2;
    }
    if (r.lower_rows) {
        rc = zt_r59_vertical_copy_native(lower_span.dest, lower_span.dest_length,
                                          lower_span.source, lower_span.source_length,
                                          r.lower_rows);
        if (rc) return -2;
    }
    *out = r;
    return 0;
}
