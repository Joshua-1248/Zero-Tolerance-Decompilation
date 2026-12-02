#ifndef ZT_MP_SHARED_ITEMS_H
#define ZT_MP_SHARED_ITEMS_H
#include "zt_mp_pickups.h"
#include "../../inventory_re12/zt_native_transaction.h"
/* Single-owner observed lifecycle. A slot that vanishes and reappears gets a
 * new identity. Same-tick reuse needs an explicit retirement from the native
 * allocator; snapshots alone cannot prove it. No native pointers are moved. */
typedef struct {
    ZtMpActorSnapshot snapshot;
    uint64_t generation[ZT_MP_NATIVE_SLOTS];
    unsigned initialized;
    /* Host identity for a native $16096 local-proxy owner assignment. */
    uint64_t owner_generation[ZT_MP_NATIVE_SLOTS];
    uint8_t owner_peer[ZT_MP_NATIVE_SLOTS]; /* participant index + 1 */
} ZtMpActorLife;
int zt_mp_life_update(ZtMpActorLife *,const ZtMpActorSnapshot *);
int zt_mp_life_retire(ZtMpActorLife *,unsigned slot,uint64_t generation);
int zt_mp_life_matches(const ZtMpActorLife *,unsigned level,unsigned slot,uint64_t generation);
/* Original $D7C0 word arithmetic and $18714/$1871E proximity gates.
 * Use only for a verified $186B8-family pickup after its movement stage;
 * this is not a general actor-kind decoder or complete contact simulation. */
uint16_t zt_mp_native_distance(uint16_t dx,uint16_t dy);
int zt_mp_contact_186b8(const ZtMpActorLife *,unsigned level,unsigned slot,uint64_t generation,uint16_t x,uint16_t y);
/* Expanded inventory receipt: caller supplies a private scratch RAM image
 * and a scoped original receipt callback (no live world or device effects).
 * Callback returns 1 accepted, 0 refused, -1 fault. The adapter commits only
 * inventory-owned projection and documented screen fields, never world RAM.
 * Call after native contact/eligibility is established. */
typedef int (*ZtMpReceipt)(void *user,uint8_t *scratch,const uint8_t *rom,size_t len,unsigned kind);
int zt_mp_expanded_collect(ZtMpPickupWorld *,struct zt_native_bank *,uint8_t *actor_ram,unsigned participant,unsigned slot,uint64_t generation,const uint8_t *rom,size_t len,ZtMpReceipt receipt,void *user);
/* These wrappers enforce identity and contact for the audited kind-8 family.
 * Publishing still requires a caller-verified native pickup; the wrappers do
 * not infer type from an opaque record or physically despawn the actor. */
int zt_mp_collect_186b8(ZtMpPickupWorld *,const ZtMpActorLife *,ZtMpInventoryActor *,unsigned participant,unsigned slot,uint64_t generation,uint16_t x,uint16_t y,const uint8_t *rom,size_t len);
int zt_mp_expanded_collect_186b8(ZtMpPickupWorld *,const ZtMpActorLife *,struct zt_native_bank *,uint8_t *actor_ram,unsigned participant,unsigned slot,uint64_t generation,uint16_t x,uint16_t y,const uint8_t *rom,size_t len,ZtMpReceipt,void *user);
#endif
