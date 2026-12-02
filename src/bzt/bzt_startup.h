#ifndef BZT_STARTUP_H
#define BZT_STARTUP_H
#include "bzt_native.h"
#include "bzt_sound_init.h"
/* Bus-visible native translations, not a CPU interpreter. The common hardware
 * reset before $690 and sound initialization after $A1C are separate. */
typedef struct {
 uint32_t next_pc, link_entry, sound_entry, rng_seed;
 unsigned cold_clear, setup_clear_longs, controller_kind;
} BZTStartupResult;
/* SP is the full 32-bit value after the caller has pushed its return PC.
 * Return slot is not cleared. Bounds reject noncanonical stack placements. */
int bzt_clear_ram(const ZTBus *b,uint32_t entry_sp,unsigned *longs);
int bzt_startup_stage2(const BZTProfile *p,const uint8_t *rom,size_t size,const ZTBus *b,unsigned poll_limit,BZTStartupResult *out);
/* Functional combined startup, stopping at the first frontend instruction. */
int bzt_startup_to_frontend(const BZTProfile *,const uint8_t *,size_t,const ZTBus *,unsigned,BZTSoundWait,BZTStartupResult *,BZTSoundInitResult *);
int bzt_vblank_prefix(const BZTProfile *p,const ZTBus *b,int *body_enabled);
#endif
