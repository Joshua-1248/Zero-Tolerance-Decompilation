#ifndef ZT_NATIVE_WALL_TEXTURES_R154_H
#define ZT_NATIVE_WALL_TEXTURES_R154_H
#include <stddef.h>
#include <stdint.h>

/* Retail R91 $0010DC ZMAP copies:
 *   $FF63C6: 256 metatexture definitions x 8 big-endian texture IDs
 *   $FF73C6: 256 cell types x 4 big-endian face/metatexture IDs
 *   $0012EF26: 255 ROM textures x 512 bytes, 32x32, 4bpp,
 *             column-major pairs: offset=(x/2)*32+y.
 * The 8 entries in a metatexture are 4 columns x 2 rows:
 * entry = 2*(u/32)+(v/32), u in 0..127, v in 0..63.
 * These are original artwork lookup rules, NOT the unfinished original
 * scene visibility/projection, floor/ceiling, or Genesis VDP composition. */
#define ZT_R154_META_RAM 0x63C6u
#define ZT_R154_FACE_RAM 0x73C6u
#define ZT_R154_ART_ROM 0x12EF26u
#define ZT_R154_TEXTURE_BYTES 512u
#define ZT_R154_TEXTURE_COUNT 255u

typedef struct {
    uint16_t metatexture;
    uint16_t texture;
    uint8_t palette_index;
} ZTR154Texel;

/* face is one of the source's four 16-bit per-block face fields, 0..3.
 * Pixel index 0 means transparent: leave the background untouched. On
 * failure *out is unchanged (including for invalid ROM/ram/IDs/coords). */
int zt_r154_wall_texel(const uint8_t *ram, size_t ram_len,
                       const uint8_t *rom, size_t rom_len,
                       uint8_t tile, unsigned face, unsigned u, unsigned v,
                       ZTR154Texel *out);

/* Original tile code's four big-endian face indexes, unmodified. */
int zt_r154_tile_faces(const uint8_t *ram, size_t ram_len,
                       uint8_t tile, uint16_t faces[4]);
#endif
