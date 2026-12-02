#ifndef ZT_NATIVE_INVENTORY_FAULT_R322_H
#define ZT_NATIVE_INVENTORY_FAULT_R322_H
#include <stdint.h>
/* Plain copied values; readable when game thread has parked or faulted. */
typedef struct {
    unsigned stage;
    int direction, result, sync_result;
    uint32_t sp_before, sp_after, pc_before, pc_after;
    uint8_t cursor_first, cursor_selected, reserved, active_mask;
    uint16_t kind[15], amount[15];
    uint8_t status[15], mapping[5];
    uint8_t before[50], original_return[50], after[50]; /* FF1036..FF1067 */
} ZTInventoryFaultR322;
enum { ZT_INV_CYCLE_ENTRY=1, ZT_INV_CYCLE_PRE_SYNC=2,
       ZT_INV_CYCLE_ORIGINAL=3, ZT_INV_CYCLE_STACK=4,
       ZT_INV_CYCLE_POST_SYNC=5, ZT_INV_CYCLE_STEP=6,
       ZT_INV_CYCLE_PUBLISH=7, ZT_INV_CYCLE_HUD=8,
       ZT_INV_CYCLE_COMPLETE=9 };
#endif
