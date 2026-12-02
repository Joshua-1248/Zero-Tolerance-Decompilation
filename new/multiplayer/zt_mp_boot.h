#ifndef ZT_MP_BOOT_H
#define ZT_MP_BOOT_H
#include "../../src/native_game_r158.h"
/* Run the original title, character-selection and map initialization path.
 * New host match selection changes the native campaign map byte while the
 * roster is parked, before the original level-entry routine reads it.
 * Caller supplies a zeroed game and owns its parked worker on success. */
int zt_mp_boot_match(ZTR158Game *,const uint8_t *,size_t,unsigned map,unsigned character);
/* R495: complete original transition on a disposable parked worker.
 * Failure may mutate that worker; caller must discard it. Never pass a
 * live multiplayer render/audio template. No host session commit. */
struct zt_native_bank;
int zt_mp_boot_advance(ZTR158Game *,const uint8_t *member,const struct zt_native_bank *,struct zt_native_bank *,unsigned *fields);
typedef struct ZtMpRegionSequence ZtMpRegionSequence;
ZtMpRegionSequence *zt_mp_boot_region_begin(ZTR158Game *,const uint8_t *,const struct zt_native_bank *);
void zt_mp_boot_region_free(ZtMpRegionSequence *);
unsigned zt_mp_boot_region_fields(const ZtMpRegionSequence *);
/* 0 failure, 1 running, 2 next region ready. */
int zt_mp_boot_region_field(ZtMpRegionSequence *,unsigned native_pad,struct zt_native_bank *);
int zt_mp_boot_finish_start(ZTR158Game *,const uint8_t *,const struct zt_native_bank *);
int zt_mp_boot_defeat_start(ZTR158Game *);
/* Native death/selection/inheritance worker; availability excludes the
 * deceased character and must include the explicitly requested successor. */
typedef struct ZtMpSuccession ZtMpSuccession;
ZtMpSuccession *zt_mp_boot_successor_begin(ZTR158Game *,const uint8_t *,const struct zt_native_bank *,unsigned available);
void zt_mp_boot_successor_free(ZtMpSuccession *);
int zt_mp_boot_successor_roster(const ZtMpSuccession *);
unsigned zt_mp_boot_successor_fields(const ZtMpSuccession *);
/* 0 failure, 1 running, 2 successor ready, 3 exhausted roster returned to title. */
int zt_mp_boot_successor_field(ZtMpSuccession *,unsigned native_pad,struct zt_native_bank *);
int zt_mp_boot_successor(ZTR158Game *,const uint8_t *,const struct zt_native_bank *,struct zt_native_bank *,unsigned available,unsigned successor,unsigned *fields);
#endif
