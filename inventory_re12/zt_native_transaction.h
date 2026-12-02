#ifndef ZT_NATIVE_TRANSACTION_H
#define ZT_NATIVE_TRANSACTION_H
#include "zt_inventory_adapter.h"
/* Temporary five-slot bridge. Never pass hidden indices to native debit code.
 * Caller must execute on the game thread at original routine boundaries.
 * This module does not itself dispatch original CPU routines or VDP writes. */
struct zt_native_bank {
    struct zt_bank bank;
    struct zt_snapshot view;
    uint8_t active_mask;
};
struct zt_native_tx {
    struct zt_native_bank before;
    uint8_t slot, logical, kind, pickup, open;
    uint8_t raw[0x1068-0x1036];
};
int zt_native_import(struct zt_native_bank *, const uint8_t *,size_t,const uint8_t *,size_t);
int zt_native_publish(struct zt_native_bank *,uint8_t *,size_t,const uint8_t *,size_t);
/* All callers treat nonzero as failure; distinct values support fault reports. */
enum { ZT_SYNC_BAD_ARGUMENT=-1, ZT_SYNC_BAD_BANK=-2, ZT_SYNC_BAD_MAPPING=-3,
       ZT_SYNC_BAD_SELECTION=-4, ZT_SYNC_KIND_CHANGED=-5, ZT_SYNC_BAD_COUNT=-6,
       ZT_SYNC_BAD_RESULT=-7, ZT_SYNC_BAD_PERMUTATION=-8 };
int zt_native_sync(struct zt_native_bank *,const uint8_t *,size_t);
int zt_native_cycle(struct zt_native_bank *,int,uint8_t *,size_t,const uint8_t *,size_t);
/* Result 0 = execute original pickup/debit; 1 = original no-change/absent;
 * -1 invalid. While open, only the original routine may operate on RAM. */
int zt_native_begin(struct zt_native_bank *,struct zt_native_tx *,uint8_t *,size_t,unsigned,int);
int zt_native_finish(struct zt_native_bank *,struct zt_native_tx *,uint8_t *,size_t,const uint8_t *,size_t,int);
#endif
