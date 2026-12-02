#ifndef BZT_RENDER_LEAVES_H
#define BZT_RENDER_LEAVES_H
#include "bzt_native.h"
#include "native_m68k_rt_r158.h"
typedef struct {uint32_t retail,beyond[2];unsigned bytes;} BZTRenderLeaf;
size_t bzt_render_leaf_count(void);
const BZTRenderLeaf *bzt_render_leaf_at(size_t index);
/* Caller must have authenticated the full prototype ROM before using this API.
 * Additionally verifies the exact candidate span before any state mutation.
 * -1 bad caller/entry; -2 CPU fault; -3 unmatched span. No instruction fetch. */
int bzt_render_leaf_run(BZTRevision revision,uint32_t pc,ZTCpu *cpu);
#endif
