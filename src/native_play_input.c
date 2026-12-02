#include "native_play_input.h"
uint8_t zt_native_play_buttons(uint32_t pressed) {
    uint8_t result = 0u;
    if (pressed & ZT_KEY_FORWARD) result |= 0x01u;
    if (pressed & ZT_KEY_BACKWARD) result |= 0x02u;
    if (pressed & ZT_KEY_LEFT) result |= 0x04u;
    if (pressed & ZT_KEY_RIGHT) result |= 0x08u;
    if (pressed & ZT_KEY_MODIFIER) result |= 0x40u;
    if (pressed & ZT_KEY_JUMP) result |= 0x41u;
    return result;
}
