#ifndef ZT_NATIVE_ORIGINAL_JOYPAD_R146_H
#define ZT_NATIVE_ORIGINAL_JOYPAD_R146_H
#include "reset_reference.h"
#include <stdint.h>

/* Original $000804..$0008F7 M68000 controller read, translated to C.
 * The caller supplies an actual 3/6-button Genesis-port host adapter on
 * $A10003/$A10009 and a Z80-bus-request acknowledgment at $A11100.
 * Outputs are the original $FF002E current word and $FF0032 previous word.
 * This is NOT a virtual game engine or an invented menu input state.
 */
int zt_native_original_joypad_804(const ZTBus *bus);
#endif
