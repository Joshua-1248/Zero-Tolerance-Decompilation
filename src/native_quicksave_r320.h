#ifndef ZT_NATIVE_QUICKSAVE_R320_H
#define ZT_NATIVE_QUICKSAVE_R320_H
#include "native_game_r158.h"
/* In-process checkpoint prototype, not a disk format. Call only from the
 * game-thread tick observer at $1442, after head bookkeeping. No UI yet. */
void zt_r320_at_head(ZTR158Game *g);
typedef struct ZTR320Snapshot ZTR320Snapshot;
ZTR320Snapshot *zt_r320_capture(ZTR158Game *g);
int zt_r320_restore(ZTR158Game *g,const ZTR320Snapshot *s);
void zt_r320_free(ZTR320Snapshot *s);
/* R324: disk operations only at the verified game-thread boundary.
 * Host sends one-shot requests while parked; result +/- op is read parked. */
int zt_r324_save(ZTR158Game *,const char *path);
int zt_r324_load(ZTR158Game *,const char *path);
int zt_r324_request(ZTR158Game *,unsigned op);
int zt_r325_prepare(ZTR158Game *old,ZTR158Game *next,const char *path);
int zt_r325_enter(ZTR158Game *g);
void zt_r325_dispose_unstarted(ZTR158Game *g);
#endif
