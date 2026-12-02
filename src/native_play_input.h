#ifndef ZT_NATIVE_PLAY_INPUT_H
#define ZT_NATIVE_PLAY_INPUT_H
#include <stdint.h>

/* Host keyboard intent, separated from the original decoded gamepad bitfield.
 * No unimplemented FIRE/weapon/action command may be silently discarded. */
#define ZT_KEY_FORWARD  (1u << 0)
#define ZT_KEY_BACKWARD (1u << 1)
#define ZT_KEY_LEFT     (1u << 2)
#define ZT_KEY_RIGHT    (1u << 3)
#define ZT_KEY_MODIFIER (1u << 4)
#define ZT_KEY_JUMP     (1u << 5)

/* Original R10: 0x01 forward/up, 0x02 backward/down, 0x04 left,
 * 0x08 right, 0x40 turn-to-strafe modifier; jump is 0x40|0x01.
 * If jump held without Shift, it emits 0x41 to preserve the original
 * jump input semantics (not a fabricated host-only jump impulse).
 * Opposing direction keys can both be held: R10 resolves priority. */
uint8_t zt_native_play_buttons(uint32_t pressed);
#endif
