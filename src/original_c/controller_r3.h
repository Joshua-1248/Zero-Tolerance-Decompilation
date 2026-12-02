#ifndef ZT_CONTROLLER_R3_H
#define ZT_CONTROLLER_R3_H
#include "reset_reference.h"
#include <stdint.h>

typedef struct {
    uint8_t low_phase_sample;   /* 0xA10003 after TH=0x40 */
    uint8_t high_phase_sample;  /* 0xA10003 after TH=0x00 */
    uint8_t decoded_nibble;     /* low 4 bits left in D0 at ROM 0x958 */
    uint8_t detected_flag;      /* FF0018 after ROM 0x964/0x96C */
} ZTControllerResult;

/* ROM 0x8F8..0x975. Simulates writes/reads in source order. NOPs are not
   hardware-cycle timed. No 3-/6-button mapping is inferred here. */
int zt_controller_probe_8f8(const ZTBus *bus, ZTControllerResult *out);

/* Pure arithmetic decoding of two independently sampled bytes; useful
   for validating the bus version across all 2^16 possible sample pairs. */
uint8_t zt_controller_decode_8f8(uint8_t sample_a, uint8_t sample_b);
#endif
