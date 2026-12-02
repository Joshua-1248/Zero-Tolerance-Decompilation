#include "controller_r3.h"

#define GENESIS_PORT1_DATA 0x00A10003u
#define GENESIS_PORT1_CTRL 0x00A10009u
#define WORK_RAM_RESULT 0x00FF0018u

static uint16_t ror16(uint16_t v) {
    return (uint16_t)((v >> 1) | ((v & 1u) << 15));
}
static uint16_t rol16(uint16_t v) {
    return (uint16_t)((uint16_t)(v << 1) | (v >> 15));
}
static uint8_t ror8(uint8_t v) {
    return (uint8_t)((v >> 1) | ((v & 1u) << 7));
}
static uint8_t rol8(uint8_t v) {
    return (uint8_t)((uint8_t)(v << 1) | (v >> 7));
}

/* Literal register-stage equivalent of 0x924..0x957, without depending on
   the host compiler's signed shifts or implicit promotions. */
uint8_t zt_controller_decode_8f8(uint8_t a, uint8_t b) {
    uint16_t d0 = a, d1 = b, d2 = d0;
    d0 = ror16(d0);                               /* 926 ROR.W */
    d0 = (uint16_t)((d0 & 0xFF00u) | ((d0 & 0xFFu) >> 1)); /* 928 LSR.B */
    d0 = rol16(d0);                               /* 92A ROL.W */
    d2 = (uint16_t)((d2 & 0xFF00u) | ((d2 & 0xFFu) >> 1)); /* 92C LSR.B */
    d2 = ror16(d2);                               /* 92E ROR.W */
    d2 = (uint16_t)((d2 & 0xFF00u) | ((d2 & 0xFFu) >> 1)); /* 930 LSR.B */
    d2 = rol16(d2);                               /* 932 ROL.W */
    d0 = (uint16_t)((d0 & 0xFF00u) | (((d0 | d2) & 0xFFu) & 3u)); /* 934 936 */
    d0 = (uint16_t)((d0 & 0xFF00u) | (((d0 & 0xFFu) << 2) & 0xFFu)); /* 93A LSL.B #2 */
    d2 = d1;                                      /* 93C MOVE.W */
    d1 = ror16(d1);                               /* 93E ROR.W */
    d1 = (uint16_t)((d1 & 0xFF00u) | ((d1 & 0xFFu) >> 1)); /* 940 LSR.B */
    d1 = rol16(d1);                               /* 942 ROL.W */
    d2 = (uint16_t)((d2 & 0xFF00u) | ((d2 & 0xFFu) >> 1)); /* 944 LSR.B */
    d2 = (uint16_t)((d2 & 0xFF00u) | ror8((uint8_t)d2));    /* 946 ROR.B */
    d2 = (uint16_t)((d2 & 0xFF00u) | ((d2 & 0xFFu) >> 1)); /* 948 LSR.B */
    d2 = (uint16_t)((d2 & 0xFF00u) | rol8((uint8_t)d2));    /* 94A ROL.B */
    d1 = (uint16_t)((d1 & 0xFF00u) | (((d1 | d2) & 0xFFu) & 3u)); /* 94C 94E */
    return (uint8_t)((d0 | d1) & 0x0Fu);          /* 952 OR.B, 954 ANDI.B */
}

int zt_controller_probe_8f8(const ZTBus *bus, ZTControllerResult *out) {
    uint8_t a, b, v;
    if (!bus || !out || !bus->write8 || !bus->read8) return -1;
    bus->write8(bus->context, GENESIS_PORT1_CTRL, 0x40u);
    bus->write8(bus->context, GENESIS_PORT1_DATA, 0x40u);
    a = bus->read8(bus->context, GENESIS_PORT1_DATA);
    bus->write8(bus->context, GENESIS_PORT1_DATA, 0x00u);
    b = bus->read8(bus->context, GENESIS_PORT1_DATA);
    bus->write8(bus->context, GENESIS_PORT1_DATA, 0x40u);
    v = zt_controller_decode_8f8(a, b);
    bus->write8(bus->context, WORK_RAM_RESULT, (uint8_t)(v == 4u || v == 13u));
    *out = (ZTControllerResult){a, b, v, (uint8_t)(v==4u || v==13u)};
    return 0;
}
