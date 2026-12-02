#ifndef ZT_MP_DAMAGE_H
#define ZT_MP_DAMAGE_H
#include "zt_multiplayer.h"
/* Scoped original D800..D89E injury stage. The native D7DC caller, protective
 * equipment debit, knockback, HUD/audio, death/succession and hit detection
 * are not part of this stage. Health is the raw retail word, not clamped. */
typedef struct {
    unsigned level;
    uint16_t health,previous_health,phase,character,modifier,vest_reference,reaction,flash;
} ZtMpDamageActor;
int zt_mp_damage_capture(const uint8_t *ram,ZtMpDamageActor *out);
/* magnitude is native D0.W, not a newly invented hit damage value.
 * Returns 1 when the original reaction stage is reached, 0 when suppressed,
 * -1 for invalid arguments. Same-level guard precedes all state changes. */
int zt_mp_damage_stage(ZtMpDamageActor *,unsigned level,uint16_t magnitude,const uint8_t *rom,size_t len);
/* Scoped full original injury/debit routine on a private scratch image.
 * A null bank selects original inventory. A nonnull bank projects hidden
 * protective equipment before native debit and reconciles afterwards.
 * The callback must execute D800 (ordinary) or D7DC (fire) and return 1
 * only on a normal return. No live hardware, actor pool or world effects.
 * Caller supplies genuine hit magnitude and direction; no hit detection. */
#include "../../inventory_re12/zt_native_transaction.h"
typedef int (*ZtMpNativeHit)(void *,uint8_t *,const uint8_t *,size_t,unsigned,uint16_t,uint16_t,uint16_t);
int zt_mp_native_hit(uint8_t *actor_ram,struct zt_native_bank *bank,unsigned level,unsigned fire,uint16_t magnitude,uint16_t dx,uint16_t dy,const uint8_t *rom,size_t len,ZtMpNativeHit,void *user);
#endif
