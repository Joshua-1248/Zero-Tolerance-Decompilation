#include "port.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Native-host ownership checks, not tests of unimplemented Genesis gameplay. */
static void same_state(const ZTNativePort *a, const ZTNativePort *b) {
    assert(memcmp(a, b, sizeof(*a)) == 0);
}

/* Inject an unsupported hardware I/O access while leaving the actual
 * reconstructed R4/R6 memory reads/writes intact. The host must reject a
 * seemingly successful level load, not publish placeholder hardware data. */
static uint16_t (*saved_read16)(void *, uint32_t);
static uint8_t (*saved_read8)(void *, uint32_t);
static void (*saved_write8)(void *, uint32_t, uint8_t);
static uint16_t unsupported_read16(void *context, uint32_t address) {
    if (address == 0xff0e04u) (void)saved_read8(context, 0xa10000u);
    return saved_read16(context, address);
}
static void unsupported_write8(void *context, uint32_t address, uint8_t value) {
    saved_write8(context, address, value);
    if (address == 0xff63c6u) saved_write8(context, 0xc00004u, 0x55u);
}
int main(int argc, char **argv) {
    ZTNativePort *port;
    ZTNativePort *snapshot;
    if (argc != 3) {
        fprintf(stderr, "Usage: %s ORIGINAL_ROM WRONG_ROM\n", argv[0]);
        return 2;
    }
    port = (ZTNativePort *)calloc(1, sizeof(*port));
    snapshot = (ZTNativePort *)malloc(sizeof(*snapshot));
    assert(port && snapshot);
    assert(zt_port_load_rom(port, argv[1]) == 0);
    assert(zt_port_load_level(port, 1, 0) == 0);
    assert(port->level.bytes_copied == 22800u);
    assert(port->spawn.tile_index == 680u);

    memcpy(snapshot, port, sizeof(*snapshot));
    assert(zt_port_load_rom(port, argv[2]) == -8);
    same_state(port, snapshot);
    assert(zt_port_load_rom(port, "/this/path/never/exists.bin") == -2);
    same_state(port, snapshot);
    assert(zt_port_load_level(port, 9, 0) == -1);
    same_state(port, snapshot);
    assert(zt_port_load_level(port, 0, 21) == -1);
    same_state(port, snapshot);
    assert(zt_port_load_rom(port, NULL) == -1);
    same_state(port, snapshot);

    /* A later-stage error must leave the old RAM, map and metadata intact. */
    port->native.rom_len = 1024u;
    memcpy(snapshot, port, sizeof(*snapshot));
    assert(zt_port_load_level(port, 0, 0) == -3);
    same_state(port, snapshot);
    port->native.rom_len = ZT_RETAIL_SIZE;

    saved_read16 = port->bus.read16;
    saved_read8 = port->bus.read8;
    port->bus.read16 = unsupported_read16;
    memcpy(snapshot, port, sizeof(*snapshot));
    assert(zt_port_load_level(port, 1, 0) == -8);
    same_state(port, snapshot);
    port->bus.read16 = saved_read16;

    saved_write8 = port->bus.write8;
    port->bus.write8 = unsupported_write8;
    memcpy(snapshot, port, sizeof(*snapshot));
    assert(zt_port_load_level(port, 1, 0) == -8);
    same_state(port, snapshot);
    port->bus.write8 = saved_write8;

    /* Every successive transition must produce a valid coherent level. */
    for (unsigned w = 0; w < 3u; w++) {
        for (unsigned l = 0; l < 16u; l++) {
            assert(zt_port_load_level(port, w, l) == 0);
            assert(port->level.bytes_copied == 22800u);
            assert(port->grid.grid_address >= 0xff0000u);
            assert(port->native.unsupported_reads == 0u);
            assert(port->native.unsupported_writes == 0u);
        }
    }
    /* Reloading the verified ROM must reset derived state and preserve bus
     * ownership/entry points. This can be repeated safely. */
    assert(zt_port_load_rom(port, argv[1]) == 0);
    assert(port->native.rom_len == ZT_RETAIL_SIZE);
    assert(port->level.bytes_copied == 0u);
    assert(port->grid.grid_address == 0u);
    assert(port->bus.context == &port->native);
    assert(port->bus.read8 && port->bus.read32 && port->bus.write32);
    for (size_t i = 0; i < sizeof(port->map); i++) assert(port->map[i] == 0);
    assert(zt_port_load_level(port, 1, 0) == 0);
    assert(port->spawn.tile_index == 680u);
    zt_port_free(port);
    assert(port->native.rom == NULL);
    assert(port->native.rom_len == 0);
    assert(port->bus.context == NULL);
    assert(zt_port_load_level(port, 1, 0) == -1);
    zt_port_free(port);
    free(snapshot);
    free(port);
    puts("PASS native port ownership, atomic ROM reload, atomic level switch, 48 transitions");
    return 0;
}
