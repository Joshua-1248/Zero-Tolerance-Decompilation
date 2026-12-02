#ifndef ZT_MULTIPLAYER_H
#define ZT_MULTIPLAYER_H
#include <stdint.h>
#include <stddef.h>
#define ZT_MP_HUMANS 4u
#define ZT_MP_BOTS 32u
#define ZT_MP_ACTORS 36u
#define ZT_MP_LEVELS 48u
#define ZT_MP_RANDOM_CHARACTER 5u
#define ZT_MP_SPY_ACTIONS 2u
enum { ZT_MP_SPY_NEXT, ZT_MP_SPY_PREVIOUS };
#define ZT_MP_CFG "zt_multiplayer.cfg"
typedef struct { unsigned enabled, deathmatch, level, humans, bots, score_limit, time_limit, spycam; unsigned deathmatch_character_select, deathmatch_bot_random_respawn; unsigned character[ZT_MP_ACTORS]; unsigned spy_key[ZT_MP_HUMANS][ZT_MP_SPY_ACTIONS]; unsigned spy_pad_code[ZT_MP_HUMANS][ZT_MP_SPY_ACTIONS]; } ZtMpSetup;
void zt_mp_defaults(ZtMpSetup *s);
void zt_mp_validate(ZtMpSetup *s);
int zt_mp_load(ZtMpSetup *s,const char *path);
int zt_mp_save(const ZtMpSetup *s,const char *path);
const char *zt_mp_character(unsigned c);
/* Host-only character RNG, separate from original gameplay random state. */
uint32_t zt_mp_character_seed(void);
unsigned zt_mp_random_character(uint32_t *state,unsigned exclude);
unsigned zt_mp_rows(const ZtMpSetup *s,unsigned page);
void zt_mp_label(const ZtMpSetup *s,unsigned page,unsigned row,char *buf,size_t n);
void zt_mp_adjust(ZtMpSetup *s,unsigned page,unsigned row,int dir);
typedef struct { unsigned x,y,w,h; } ZtMpRect;
int zt_mp_rect(unsigned humans,unsigned index,unsigned w,unsigned h,ZtMpRect *out);
typedef struct { const uint32_t *pixels; unsigned width,height,pitch; } ZtMpFrame;
int zt_mp_compose(unsigned humans,const ZtMpFrame *frames,uint32_t *out,unsigned w,unsigned h,unsigned pitch);
enum { ZT_MP_CMD_RESPONSIVE=1, ZT_MP_CMD_DIRECT_YAW=2, ZT_MP_CMD_QUICK_TURN=4, ZT_MP_CMD_NO_KNOCKBACK=8, ZT_MP_CMD_PREVIOUS=16, ZT_MP_CMD_KICK=32, ZT_MP_CMD_KICK_CONTACT=64 };
enum { ZT_MP_CHEAT_HEALTH=128, ZT_MP_CHEAT_AMMO=256, ZT_MP_CHEAT_INVINCIBLE=512, ZT_MP_CHEAT_NOCLIP=1024, ZT_MP_CHEAT_ITEMS=2048, ZT_MP_CHEAT_MASK=3968 };
enum { ZT_MP_CMD_FLASHLIGHT=4096, ZT_MP_CMD_NIGHT_VISION=8192, ZT_MP_CMD_RADAR=16384, ZT_MP_CMD_TOGGLE_SELECTED=32768, ZT_MP_CMD_EQUIPMENT=61440 };
typedef struct { uint8_t pad; int16_t forward,lateral,turn; uint16_t flags; } ZtMpCommand;
/* Adapter callbacks are synchronous. New objects belong to the coordinator;
 * attach failure is atomic. Renderer owns distinct viewer buffers. */
typedef struct {
 int (*new_level)(void *,unsigned,void **);
 void (*free_level)(void *,void *);
 int (*new_actor)(void *,unsigned,unsigned,void **);
 void (*free_actor)(void *,void *);
 int (*attach)(void *,void *,unsigned,void *);
 void (*detach)(void *,void *,unsigned,void *);
 int (*tick)(void *,void *,uint64_t,void *const *,const ZtMpCommand *,uint64_t);
 int (*render)(void *,void *,unsigned,void *,unsigned,ZtMpFrame *);
} ZtMpBackend;
typedef struct { void *context; uint64_t members,ticks; } ZtMpWorld;
typedef struct { ZtMpSetup setup; ZtMpBackend ops; void *user; void *actors[ZT_MP_ACTORS]; ZtMpWorld worlds[ZT_MP_LEVELS]; unsigned level[ZT_MP_ACTORS],spy[ZT_MP_HUMANS],score[ZT_MP_ACTORS]; uint64_t ticks; unsigned tick_hz; int running,faulted,finished; } ZtMpSession;
int zt_mp_start(ZtMpSession *,const ZtMpSetup *,const ZtMpBackend *,void *);
void zt_mp_stop(ZtMpSession *);
int zt_mp_move(ZtMpSession *,unsigned actor,unsigned level);
int zt_mp_tick(ZtMpSession *,const ZtMpCommand *commands);
int zt_mp_spy(ZtMpSession *,unsigned viewer,unsigned subject);
/* Keys are X11 keysyms, 0 unbound; pad tokens use the native host encoding.
 * Device routing belongs to the host; pad tokens are local to each profile. */
const char *zt_mp_spy_action_name(unsigned action);
int zt_mp_spy_bind_key(ZtMpSetup *,unsigned viewer,unsigned action,unsigned key);
int zt_mp_spy_bind_pad(ZtMpSetup *,unsigned viewer,unsigned action,int token);
int zt_mp_spy_pad(const ZtMpSetup *,unsigned viewer,unsigned action);
int zt_mp_spy_cycle(ZtMpSession *,unsigned viewer,int direction);
/* One sampled edge per viewer; call each poll even when disabled or paused.
 * Keyboard/pad bits are separate, so a held key does not suppress a new pad press.
 * A tap mask is optional (e.g. a joystick tap completed between polls). */
typedef struct { unsigned keys,pads; } ZtMpSpyLatch;
int zt_mp_spy_input(ZtMpSession *,unsigned viewer,ZtMpSpyLatch *,unsigned keys,unsigned pads,unsigned taps,int allow);
/* Host input source: keyboard is shared; pad reads MUST use viewer-owned
 * device. Pad result bit 0 = held, bit 1 = tap since last poll. */
typedef int (*ZtMpKeyRead)(void *,unsigned key);
typedef unsigned (*ZtMpPadRead)(void *,unsigned viewer,int token);
int zt_mp_spy_poll(ZtMpSession *,unsigned viewer,ZtMpSpyLatch *,ZtMpKeyRead,ZtMpPadRead,void *,int allow);

int zt_mp_render(ZtMpSession *,uint32_t *,unsigned,unsigned,unsigned);
int zt_mp_score(ZtMpSession *,unsigned actor);
typedef struct { unsigned level,target_level; int hostile,visible,aimed,armed; } ZtMpObservation;
/* Read-only 32x32 collision grid supplied by a future native adapter. */
int zt_mp_bot_routes(const uint8_t *passable,unsigned from,unsigned avoid,unsigned first[1024]);
int zt_mp_bot_route(const uint8_t *passable,unsigned from,unsigned goal,unsigned avoid,unsigned *next);
/* Shared initial/respawn selector: empty interior cells reachable from seed. */
int zt_mp_spawn_cell(const uint8_t pass[1024],const uint8_t occupied[1024],unsigned seed,int spread,unsigned *out);
int zt_mp_spawn_native(const uint8_t *ram,const uint8_t *rom,size_t len,unsigned floor,const uint8_t occupied[1024],unsigned seed,int spread,int authored_seed,unsigned *out);
int zt_mp_bot_fire(const ZtMpObservation *o);
#endif
