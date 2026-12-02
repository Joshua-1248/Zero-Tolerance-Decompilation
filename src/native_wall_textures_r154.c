#include "native_wall_textures_r154.h"

static uint16_t word_be(const uint8_t *p) {
    return (uint16_t)(((uint16_t)p[0] << 8u) | p[1]);
}

int zt_r154_tile_faces(const uint8_t *ram, size_t ram_len,
                       uint8_t tile, uint16_t faces[4]) {
    size_t start = ZT_R154_FACE_RAM + (size_t)tile*8u;
    uint16_t tmp[4];
    if (!ram || !faces || start > ram_len || ram_len-start < 8u) return -1;
    for (unsigned i=0u;i<4u;i++) tmp[i] = word_be(ram+start+i*2u);
    for (unsigned i=0u;i<4u;i++) faces[i]=tmp[i];
    return 0;
}

int zt_r154_wall_texel(const uint8_t *ram, size_t ram_len,
                       const uint8_t *rom, size_t rom_len,
                       uint8_t tile, unsigned face, unsigned u, unsigned v,
                       ZTR154Texel *out) {
    size_t face_at, meta_at, art_at;
    uint16_t meta, tex;
    uint8_t pair;
    ZTR154Texel staged;
    if(!ram || !rom || !out || face>=4u || u>=128u || v>=64u)
        return -1;
    face_at=ZT_R154_FACE_RAM+(size_t)tile*8u+(size_t)face*2u;
    if(face_at>=ram_len || ram_len-face_at<2u)return -2;
    meta=word_be(ram+face_at);
    if(meta>=256u)return -2;
    meta_at=ZT_R154_META_RAM+(size_t)meta*16u+
            ((size_t)(u/32u)*2u+(size_t)(v/32u))*2u;
    if(meta_at>=ram_len || ram_len-meta_at<2u)return -2;
    tex=word_be(ram+meta_at);
    if(tex>=ZT_R154_TEXTURE_COUNT)return -2;
    art_at=ZT_R154_ART_ROM+(size_t)tex*ZT_R154_TEXTURE_BYTES+
           (size_t)((u%32u)/2u)*32u+(size_t)(v%32u);
    if(art_at>=rom_len)return -2;
    pair=rom[art_at];
    staged.metatexture=meta;
    staged.texture=tex;
    staged.palette_index=(uint8_t)((u&1u)?(pair&15u):(pair>>4u));
    *out=staged;
    return 0;
}
