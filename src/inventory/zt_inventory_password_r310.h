#ifndef ZT_INVENTORY_PASSWORD_R310_H
#define ZT_INVENTORY_PASSWORD_R310_H
#include "zt_inventory_persist_r309.h"
#include "native_game_r158.h"
/* Diagnostic game-thread handoff. Explicit selection never writes native RAM.
 * Decoder wrapper leaves original registers, flags, RAM and timing untouched.
 * The ready bank is a candidate for later original-effect restoration, not
 * permission to directly project it into a live game. */
enum zt_r310_phase { ZT_R310_IDLE, ZT_R310_SELECTED, ZT_R310_MENU_ACCEPTED,
 ZT_R310_CAMPAIGN_ENTERED, ZT_R310_READY };
struct zt_r310_gate {
 ZTCpu *cpu;
 struct zt_native_bank bank;
 uint8_t key[9], decoded[17];
 enum zt_r310_phase phase;
};
int zt_r310_select(struct zt_r310_gate *, ZTCpu *, const char *,const uint8_t key[9]);
void zt_r310_cancel(struct zt_r310_gate *);
void zt_r310_decode_call(struct zt_r310_gate *,ZTCpu *,void (*original)(ZTCpu *));
void zt_r310_campaign_entry(struct zt_r310_gate *,ZTCpu *);
int zt_r310_take(struct zt_r310_gate *,ZTCpu *,struct zt_native_bank *);
#endif
