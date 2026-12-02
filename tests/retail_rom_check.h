#ifndef ZT_TEST_RETAIL_ROM_CHECK_H
#define ZT_TEST_RETAIL_ROM_CHECK_H
/* Developer-only identity gate. A hash is not a ROM and conveys no ROM bytes.
 * Never embed original executable/data content in test source or packages. */
#include <openssl/sha.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
static int zt_test_is_exact_retail_rom(const uint8_t *rom,size_t length) {
    static const uint8_t expected[SHA256_DIGEST_LENGTH]={
        0x02,0xe9,0x8d,0x4d,0xbf,0x68,0xc2,0x27,
        0x9b,0xf1,0x47,0x1b,0xfc,0x7d,0xf4,0xd6,
        0xb8,0xdc,0x86,0x44,0x35,0x58,0x2b,0xee,
        0xa9,0x2d,0x29,0x15,0xfe,0xbd,0x0e,0xeb
    };
    uint8_t digest[SHA256_DIGEST_LENGTH];
    return rom && length==2097152u && SHA256(rom,length,digest) &&
        memcmp(digest,expected,sizeof(expected))==0;
}
#endif
