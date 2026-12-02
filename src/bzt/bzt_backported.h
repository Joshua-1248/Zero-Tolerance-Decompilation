#ifndef BZT_BACKPORTED_H
#define BZT_BACKPORTED_H
#include "bzt_native.h"
#include "native_m68k_rt_r158.h"
/* Only three register-only leaf routines have been admitted here. The entry
 * address is the actual BZT address, NOT the retail address. */
int bzt_run_backported_leaf(BZTRevision revision,uint32_t entry,ZTCpu *cpu);
#endif
