/* R158 ROM-free unit tests for the 68000 semantics used by the generated
 * reconstructions (src/native_m68k_rt_r158.h).  Vectors are hand-derived
 * from the Motorola M68000 Programmer's Reference Manual. */
#include "native_m68k_rt_r158.h"
#include <stdio.h>
#include <string.h>

static int fails, checks;
#define EXPECT(cond, msg) do { checks++; if(!(cond)) { fails++; printf("FAIL %s (line %d)\n", msg, __LINE__); } } while(0)
static void flags(ZTCpu *c, unsigned x, unsigned n, unsigned z, unsigned v, unsigned cf, const char *what) {
    checks++;
    if(c->x != x || c->n != n || c->z != z || c->v != v || c->cf != cf) {
        fails++;
        printf("FAIL %s: XNZVC=%u%u%u%u%u expected %u%u%u%u%u\n", what, c->x, c->n, c->z, c->v, c->cf, x, n, z, v, cf);
    }
}

int main(void) {
    static uint8_t ram[65536], rom[0x200];
    ZTCpu c;
    uint32_t r, d;
    memset(&c, 0, sizeof c);
    c.ram = ram; c.rom = rom; c.rom_len = sizeof rom; c.irq_at = INT64_MAX;

    r = ADD_FLAGS(&c, 0x7FFFu, 1u, 2); EXPECT(r == 0x8000u, "add.w overflow"); flags(&c, 0, 1, 0, 1, 0, "add.w 7FFF+1");
    r = ADD_FLAGS(&c, 0xFFu, 1u, 1); EXPECT(r == 0, "add.b carry"); flags(&c, 1, 0, 1, 0, 1, "add.b FF+1");
    r = ADD_FLAGS(&c, 0xFFFFFFFFu, 1u, 4); EXPECT(r == 0, "add.l carry"); flags(&c, 1, 0, 1, 0, 1, "add.l");
    r = SUB_FLAGS(&c, 0u, 1u, 2, 1); EXPECT(r == 0xFFFFu, "sub.w borrow"); flags(&c, 1, 1, 0, 0, 1, "sub.w 0-1");
    r = SUB_FLAGS(&c, 0x8000u, 1u, 2, 1); EXPECT(r == 0x7FFFu, "sub.w ovf"); flags(&c, 0, 0, 0, 1, 0, "sub.w 8000-1");
    c.x = 1; (void)SUB_FLAGS(&c, 5u, 5u, 1, 0); flags(&c, 1, 0, 1, 0, 0, "cmp.b keeps X");
    c.x = 0; (void)SUB_FLAGS(&c, 3u, 5u, 4, 0); EXPECT(CC_LT(&c) && CC_CS(&c) && !CC_HI(&c), "cmp.l 3,5 conditions");
    r = SUB_FLAGS(&c, 0u, 0x80u, 1, 1); EXPECT(r == 0x80u, "neg.b 80"); flags(&c, 1, 1, 0, 1, 1, "neg.b $80");

    r = SHIFT_ASR(&c, 0x8001u, 1, 2); EXPECT(r == 0xC000u, "asr.w"); flags(&c, 1, 1, 0, 0, 1, "asr.w 8001");
    r = SHIFT_LSR(&c, 0x8001u, 1, 2); EXPECT(r == 0x4000u, "lsr.w"); flags(&c, 1, 0, 0, 0, 1, "lsr.w 8001");
    r = SHIFT_ASL(&c, 0x4000u, 1, 2); EXPECT(r == 0x8000u, "asl.w"); flags(&c, 0, 1, 0, 1, 0, "asl.w 4000 sets V");
    r = SHIFT_LSL(&c, 0x80000000u, 1, 4); EXPECT(r == 0, "lsl.l"); flags(&c, 1, 0, 1, 0, 1, "lsl.l msb out");
    c.x = 1; r = SHIFT_LSL(&c, 0x1234u, 0, 2); EXPECT(r == 0x1234u, "lsl #0"); flags(&c, 1, 0, 0, 0, 0, "count 0 keeps X, clears C");
    r = SHIFT_LSR(&c, 0xFFFFu, 16, 2); EXPECT(r == 0, "lsr.w by 16"); EXPECT(c.cf == 1, "lsr.w 16 C=msb");
    r = SHIFT_LSR(&c, 0xFFFFu, 17, 2); EXPECT(r == 0 && c.cf == 0, "lsr.w by 17");
    r = SHIFT_ASR(&c, 0x8000u, 40, 2); EXPECT(r == 0xFFFFu && c.cf == 1, "asr.w by 40");
    r = SHIFT_ROL(&c, 0x8001u, 1, 2); EXPECT(r == 0x0003u && c.cf == 1, "rol.w");
    r = SHIFT_ROR(&c, 0x0001u, 1, 2); EXPECT(r == 0x8000u && c.cf == 1 && c.n == 1, "ror.w");
    c.x = 1; r = SHIFT_ROXL(&c, 0x00u, 1, 1); EXPECT(r == 1 && c.x == 0 && c.cf == 0, "roxl.b through X");

    d = 0x00000003u; MULS(&c, &d, 0xFFFEu, 0); EXPECT(d == 0xFFFFFFFAu && c.n == 1, "muls 3*-2");
    d = 0x0000FFFFu; MULU(&c, &d, 0xFFFFu, 0); EXPECT(d == 0xFFFE0001u, "mulu FFFF*FFFF");
    d = 0x00010000u; DIVS(&c, &d, 0x0002u, 0); EXPECT(d == 0x00008000u || c.v == 1, "divs 65536/2 overflows");
    EXPECT(c.v == 1 && d == 0x00010000u, "divs overflow leaves Dn");
    d = (uint32_t)-7; DIVS(&c, &d, 2u, 0); EXPECT(d == ((0xFFFFu << 16) | 0xFFFDu) && c.v == 0 && c.n == 1, "divs -7/2 = -3 r -1");
    d = 100u; DIVU(&c, &d, 7u, 0); EXPECT(d == ((2u << 16) | 14u), "divu 100/7");
    d = 1u; DIVS(&c, &d, 0u, 0x1234u); EXPECT(c.fault == 1 && c.fault_pc == 0x1234u, "divide by zero is a fault, not a value");
    c.fault = 0;

    /* big-endian work RAM and address-error detection */
    zt_mem_wr32(&c, 0xFF0010u, 0x12345678u);
    EXPECT(ram[0x10] == 0x12 && ram[0x13] == 0x78 && zt_mem_rd16(&c, 0xFF0012u) == 0x5678u, "big-endian RAM");
    EXPECT(zt_mem_rd8(&c, 0xE00011u) == 0x34, "RAM mirror at $E00000");
    (void)zt_mem_rd16(&c, 0xFF0001u); EXPECT(c.fault == 1, "odd word access faults"); c.fault = 0;
    zt_mem_wr8(&c, 0xC00000u, 1u); EXPECT(c.fault == 1, "unhandled I/O faults when no callback"); c.fault = 0;

    /* SR interrupt mask and condition codes round trip */
    SR_SET(&c, 0x2715u);
    EXPECT(c.imask == 7 && c.x == 1 && c.z == 1 && c.cf == 1 && c.n == 0, "SR set");
    EXPECT((SR_GET(&c) & 0x071Fu) == 0x0715u, "SR get");

    printf("%s R158 68000 runtime semantics: %d checks, %d failures\n", fails ? "FAIL" : "PASS", checks, fails);
    return fails ? 1 : 0;
}
