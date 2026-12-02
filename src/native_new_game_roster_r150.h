#ifndef ZT_NATIVE_NEW_GAME_ROSTER_R150_H
#define ZT_NATIVE_NEW_GAME_ROSTER_R150_H
#include "reset_reference.h"
/* Original retail $000FC0..$00101A: fresh game state and all five character
 * availability flags. The $00058A74 password decoder called at $101E is a
 * separate, still-unreconstructed operation when FF06DC == 0. Never use
 * this prefix to replace a nonempty saved password.  Return values:
 * 0: complete (mode FF06DC != 0),
 * 1: verified new-game prefix applied; empty-password decode still pending,
 * -1: invalid bus, -2: nonempty password requires the original decoder. */
int zt_native_new_game_roster_fc0(const ZTBus *bus);
#endif
