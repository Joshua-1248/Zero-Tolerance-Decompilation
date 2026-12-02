#ifndef ZT_MP_PICKUPS_H
#define ZT_MP_PICKUPS_H
#include "zt_multiplayer.h"
#include "../../original_c/item_inventory_r24.h"
/* Detached original five-slot inventory stage. No live actor callbacks,
 * extended bank, health pickups, link transport or rendering are executed. */
#define ZT_MP_NATIVE_SLOTS 64u
#define ZT_MP_NATIVE_RECORD 76u
typedef struct {
    unsigned level;
    uint16_t health,phase,character;
    ZTItemInventoryR24 inventory;
} ZtMpInventoryActor;
typedef struct {
    unsigned level,count;
    uint64_t occupied;
    uint8_t order[ZT_MP_NATIVE_SLOTS];
    uint8_t record[ZT_MP_NATIVE_SLOTS][ZT_MP_NATIVE_RECORD];
} ZtMpActorSnapshot;
/* Only capture a completed native loop head. Raw records contain bus addresses;
 * do not transplant them into a different native runtime. */
int zt_mp_inventory_capture(const uint8_t *ram,ZtMpInventoryActor *out);
int zt_mp_actor_snapshot(const uint8_t *ram,ZtMpActorSnapshot *out);
/* A native contact adapter must first validate the actual pickup kind, amount,
 * contact, eligibility and identity. A generation cannot be reused for a slot in a level.
 * The ledger is owned by one serial world worker. It is NOT an actor spawner. */
typedef struct { uint64_t generation; uint16_t kind,amount; unsigned collected_by; } ZtMpPickup;
typedef struct { unsigned level; ZtMpPickup entry[ZT_MP_NATIVE_SLOTS]; } ZtMpPickupWorld;
enum { ZT_MP_PICK_INVALID=-1,ZT_MP_PICK_REFUSED=0,ZT_MP_PICK_COLLECTED=1,ZT_MP_PICK_BUSY=2 };
int zt_mp_pick_publish(ZtMpPickupWorld *,unsigned slot,uint64_t generation,uint16_t kind,uint16_t amount);
/* Commit inventory and ownership together only after original receipt succeeds.
 * Original HUD/palette actions are recorded as unresolved_external bits for
 * later native integration. Refusal leaves ledger and participant unchanged. */
int zt_mp_pick_collect(ZtMpPickupWorld *,ZtMpInventoryActor *,unsigned participant,unsigned slot,uint64_t generation,const uint8_t *rom,size_t len);
#endif
