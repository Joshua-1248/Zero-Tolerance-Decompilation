#define _POSIX_C_SOURCE 200809L
#include "rom_discovery.h"
#include "port.h"
#include <dirent.h>
#include <errno.h>
#include <openssl/evp.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

/* Linux path limit; reject (rather than silently truncate) unusually long
 * paths. The host is already explicitly Linux-only. */
#define ZT_ROM_PATH_CAPACITY 4096u

static int hex_digit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static int decode_sha256(const char *hex, unsigned char digest[32]) {
    if (!hex || strlen(hex) != 64u) return -1;
    for (size_t i = 0; i < 32u; i++) {
        int high = hex_digit(hex[i * 2u]);
        int low = hex_digit(hex[i * 2u + 1u]);
        if (high < 0 || low < 0) return -1;
        digest[i] = (unsigned char)((high << 4) | low);
    }
    return 0;
}

/* Streaming verification avoids retaining any proprietary ROM bytes here.
 * The normal zt_port_load_rom() repeats the full check when loading; a
 * replacement/race during discovery cannot bypass the runtime validation. */
static int file_has_digest(const char *path, size_t expected_size,
                           const unsigned char digest[32]) {
    unsigned char buffer[65536];
    unsigned char actual[EVP_MAX_MD_SIZE];
    unsigned int digest_length = 0;
    size_t total = 0;
    int match = 0;
    FILE *fp = fopen(path, "rb");
    EVP_MD_CTX *ctx;
    if (!fp) return 0;  /* unreadable entries cannot match */
    ctx = EVP_MD_CTX_new();
    if (!ctx) { fclose(fp); return 0; }
    if (EVP_DigestInit_ex(ctx, EVP_sha256(), NULL) == 1) {
        size_t count;
        while ((count = fread(buffer, 1u, sizeof(buffer), fp)) != 0u) {
            if (count > expected_size - total ||
                EVP_DigestUpdate(ctx, buffer, count) != 1) break;
            total += count;
        }
        /* Require an exact file length, successful reads and hash. If the
         * initial stat was raced with a replacement, port.c checks again. */
        if (feof(fp) && !ferror(fp) && total == expected_size &&
            EVP_DigestFinal_ex(ctx, actual, &digest_length) == 1 &&
            digest_length == 32u && memcmp(actual, digest, 32u) == 0)
            match = 1;
    }
    EVP_MD_CTX_free(ctx);
    fclose(fp);
    return match;
}

int zt_rom_find_in_directory(const char *directory, const char *sha256_hex,
                             size_t expected_size, char *out_path,
                             size_t out_capacity) {
    unsigned char expected_digest[32];
    char candidate[ZT_ROM_PATH_CAPACITY];
    char best[ZT_ROM_PATH_CAPACITY];
    char best_name[ZT_ROM_PATH_CAPACITY];
    struct dirent *entry;
    DIR *dir;
    int found = 0;
    int failed = 0;
    if (!directory || !*directory || !out_path || out_capacity == 0u ||
        expected_size == 0u || decode_sha256(sha256_hex, expected_digest) != 0)
        return -1;
    out_path[0] = '\0';
    dir = opendir(directory);
    if (!dir) return -1;
    best_name[0] = '\0';
    for (;;) {
        struct stat info;
        int written;
        errno = 0;
        entry = readdir(dir);
        if (!entry) {
            if (errno != 0) failed = 1;
            break;
        }
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0) continue;
        written = snprintf(candidate, sizeof(candidate), "%s/%s",
                           directory, entry->d_name);
        if (written < 0 || (size_t)written >= sizeof(candidate)) continue;
        /* stat() accepts symlinks to regular files, not directories or
         * devices; the retail fingerprint is required regardless. */
        if (stat(candidate, &info) != 0 || !S_ISREG(info.st_mode) ||
            info.st_size < 0 || (uintmax_t)info.st_size != (uintmax_t)expected_size)
            continue;
        if ((!found || strcmp(entry->d_name, best_name) < 0) &&
            file_has_digest(candidate, expected_size, expected_digest)) {
            if (strlen(candidate) + 1u > out_capacity) {
                failed = 1;
                break;
            }
            (void)strcpy(best, candidate);
            (void)strcpy(best_name, entry->d_name);
            found = 1;
        }
    }
    if (closedir(dir) != 0) failed = 1;
    if (failed) return -1;
    if (found) (void)strcpy(out_path, best);
    return found;
}

int zt_rom_executable_directory(char *out_directory, size_t out_capacity) {
    char executable[ZT_ROM_PATH_CAPACITY];
    char *slash;
    ssize_t length;
    if (!out_directory || out_capacity == 0u) return -1;
    out_directory[0] = '\0';
    length = readlink("/proc/self/exe", executable, sizeof(executable) - 1u);
    if (length < 0 || (size_t)length >= sizeof(executable) - 1u) return -1;
    executable[length] = '\0';
    slash = strrchr(executable, '/');
    if (!slash) return -1;
    if (slash == executable) slash[1] = '\0';
    else *slash = '\0';
    if (strlen(executable) + 1u > out_capacity) return -1;
    (void)strcpy(out_directory, executable);
    return 0;
}

int zt_rom_find_next_to_executable(char *out_path, size_t out_capacity) {
    char directory[ZT_ROM_PATH_CAPACITY];
    if (!out_path || out_capacity == 0u) return -1;
    out_path[0] = '\0';
    if (zt_rom_executable_directory(directory, sizeof(directory)) != 0)
        return -1;
    return zt_rom_find_in_directory(directory, ZT_RETAIL_SHA256,
                                    ZT_RETAIL_SIZE, out_path, out_capacity);
}
