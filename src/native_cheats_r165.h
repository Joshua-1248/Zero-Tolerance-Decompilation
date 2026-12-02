#ifndef ZT_NATIVE_CHEATS_R165_H
#define ZT_NATIVE_CHEATS_R165_H
#include <stdint.h>

typedef struct {
    int infinite_health;
    int infinite_ammo;
    int invincibility;
    int no_clip;
    int infinite_items; /* host preference; legacy save payload unchanged */
} ZTR165Cheats;

void zt_r165_cheats_defaults(ZTR165Cheats *c);
int zt_r165_cheats_load(ZTR165Cheats *c, const char *path);
int zt_r165_cheats_save(const ZTR165Cheats *c, const char *path);

/* Hooks at original $D804, $D868 and $D8D2; no change if disabled. */
struct ZTCpu;
struct ZTR158Game;
void zt_r165_ammo_prevent_last_round(struct ZTR158Game *g);
void zt_r165_skip_damage_when_invincible(struct ZTCpu *c);
void zt_r165_restore_health_after_hit(struct ZTCpu *c);
void zt_r165_clear_hit_knockback(struct ZTCpu *c);
/* Optional RAM write guard is reached only for the original item quantities. */
int zt_r165_ammo_write_filter(struct ZTCpu *c,uint32_t offset,uint16_t value);
#endif
