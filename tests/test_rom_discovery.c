#define _POSIX_C_SOURCE 200809L
#include "rom_discovery.h"
#include <assert.h>
#include <openssl/evp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static unsigned checks;
#define REQUIRE(x) do { checks++; if (!(x)) { \
    fprintf(stderr, "FAILED %s:%d: %s\n", __FILE__, __LINE__, #x); \
    exit(1); } } while (0)

static void make_path(char *out, size_t cap, const char *dir, const char *name) {
    int n = snprintf(out, cap, "%s/%s", dir, name);
    REQUIRE(n >= 0 && (size_t)n < cap);
}
static void write_bytes(const char *path, const uint8_t *data, size_t length) {
    FILE *f = fopen(path, "wb");
    REQUIRE(f != NULL);
    REQUIRE(fwrite(data, 1, length, f) == length);
    REQUIRE(fclose(f) == 0);
}
static void make_digest(const uint8_t *data, size_t length, char output[65]) {
    uint8_t digest[EVP_MAX_MD_SIZE];
    unsigned int digest_size = 0;
    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    REQUIRE(ctx != NULL);
    REQUIRE(EVP_DigestInit_ex(ctx, EVP_sha256(), NULL) == 1);
    REQUIRE(EVP_DigestUpdate(ctx, data, length) == 1);
    REQUIRE(EVP_DigestFinal_ex(ctx, digest, &digest_size) == 1);
    REQUIRE(digest_size == 32u);
    EVP_MD_CTX_free(ctx);
    for (size_t i = 0; i < 32u; i++) {
        int printed = snprintf(output + i * 2u, 65u - i * 2u, "%02x", digest[i]);
        REQUIRE(printed == 2);
    }
}

int main(void) {
    char temp[] = "/tmp/zt_re6_rom_detection_XXXXXX";
    char outside[] = "/tmp/zt_re6_other_directory_XXXXXX";
    char valid[4096], wrong[4096], preferred[4096], too_short[16];
    char output[4096], executable_directory[4096], short_path[1];
    char expected_sha[65], altered_sha[65];
    unsigned char bytes[153], other[153];
    char *tmp = mkdtemp(temp);
    char *other_dir = mkdtemp(outside);
    REQUIRE(tmp != NULL && other_dir != NULL);
    for (size_t i = 0; i < sizeof(bytes); i++) bytes[i] = (uint8_t)(i * 29u + 8u);
    memcpy(other, bytes, sizeof(bytes));
    other[31] ^= 1u;
    make_digest(bytes, sizeof(bytes), expected_sha);
    memcpy(altered_sha, expected_sha, sizeof(altered_sha));
    altered_sha[0] = altered_sha[0] == '0' ? '1' : '0';

    make_path(valid, sizeof(valid), tmp, "z_original_game.rom");
    make_path(wrong, sizeof(wrong), tmp, "a_incorrect_rom.bin");
    make_path(preferred, sizeof(preferred), tmp, "b_no_extension_or_fixed_filename");

    REQUIRE(zt_rom_find_in_directory(tmp, expected_sha, sizeof(bytes), output, sizeof(output)) == 0);
    REQUIRE(output[0] == '\0');
    write_bytes(wrong, other, sizeof(other));
    REQUIRE(zt_rom_find_in_directory(tmp, expected_sha, sizeof(bytes), output, sizeof(output)) == 0);
    write_bytes(valid, bytes, sizeof(bytes));
    REQUIRE(zt_rom_find_in_directory(tmp, expected_sha, sizeof(bytes), output, sizeof(output)) == 1);
    REQUIRE(strcmp(output, valid) == 0);
    write_bytes(preferred, bytes, sizeof(bytes));
    REQUIRE(zt_rom_find_in_directory(tmp, expected_sha, sizeof(bytes), output, sizeof(output)) == 1);
    REQUIRE(strcmp(output, preferred) == 0); /* deterministic winner */
    REQUIRE(zt_rom_find_in_directory(tmp, altered_sha, sizeof(bytes), output, sizeof(output)) == 0);
    REQUIRE(zt_rom_find_in_directory(tmp, expected_sha, sizeof(bytes) + 1u, output, sizeof(output)) == 0);
    REQUIRE(zt_rom_find_in_directory(tmp, expected_sha, sizeof(bytes) - 1u, output, sizeof(output)) == 0);
    REQUIRE(zt_rom_find_in_directory(tmp, "xyz", sizeof(bytes), output, sizeof(output)) == -1);
    REQUIRE(zt_rom_find_in_directory(tmp, expected_sha, 0u, output, sizeof(output)) == -1);
    REQUIRE(zt_rom_find_in_directory(NULL, expected_sha, sizeof(bytes), output, sizeof(output)) == -1);
    REQUIRE(zt_rom_find_in_directory(tmp, expected_sha, sizeof(bytes), NULL, sizeof(output)) == -1);
    REQUIRE(zt_rom_find_in_directory(tmp, expected_sha, sizeof(bytes), output, 0u) == -1);
    REQUIRE(zt_rom_find_in_directory(tmp, expected_sha, sizeof(bytes), short_path, sizeof(short_path)) == -1);
    REQUIRE(zt_rom_find_in_directory("/definitely/nonexistent/zt-rom-directory", expected_sha,
                                      sizeof(bytes), output, sizeof(output)) == -1);
    REQUIRE(zt_rom_find_in_directory(other_dir, expected_sha,
                                      sizeof(bytes), output, sizeof(output)) == 0);
    REQUIRE(zt_rom_executable_directory(executable_directory, sizeof(executable_directory)) == 0);
    REQUIRE(executable_directory[0] == '/');
    REQUIRE(zt_rom_executable_directory(too_short, sizeof(too_short)) == -1);
    REQUIRE(zt_rom_find_next_to_executable(NULL, sizeof(output)) == -1);

    /* Changing cwd must not change /proc/self/exe's containing directory. */
    REQUIRE(chdir(other_dir) == 0);
    REQUIRE(zt_rom_executable_directory(output, sizeof(output)) == 0);
    REQUIRE(strcmp(output, executable_directory) == 0);
    REQUIRE(zt_rom_find_in_directory(tmp, expected_sha, sizeof(bytes), output, sizeof(output)) == 1);
    REQUIRE(strcmp(output, preferred) == 0);

    /* Exact size+SHA-256 must also work through a symlink in the same folder. */
    REQUIRE(unlink(preferred) == 0);
    REQUIRE(unlink(wrong) == 0);
    make_path(preferred, sizeof(preferred), tmp, "a_alias");
    REQUIRE(symlink(valid, preferred) == 0);
    REQUIRE(zt_rom_find_in_directory(tmp, expected_sha, sizeof(bytes), output, sizeof(output)) == 1);
    REQUIRE(strcmp(output, preferred) == 0);

    REQUIRE(unlink(preferred) == 0);
    REQUIRE(unlink(valid) == 0);
    REQUIRE(rmdir(tmp) == 0);
    REQUIRE(rmdir(other_dir) == 0);
    printf("ROM discovery fixture tests: %u assertions passed (ROM-free)\n", checks);
    return 0;
}
