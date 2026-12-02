#ifndef ZT_ROM_DISCOVERY_H
#define ZT_ROM_DISCOVERY_H

#include <stddef.h>

/* Return 1 if a regular file matching BOTH the exact byte size and SHA-256
 * was found, 0 if no match exists, -1 on invalid arguments / I/O errors.
 * Filenames and extensions do not affect matching. When more than one file
 * matches, choose the lexicographically first filename deterministically.
 * The generic variant exists to permit ROM-FREE verification with fixtures.
 * No expected digest can be overridden from the game executable's CLI. */
int zt_rom_find_in_directory(const char *directory, const char *sha256_hex,
                             size_t expected_size, char *out_path,
                             size_t out_capacity);

/* Linux: inspect /proc/self/exe, not the working directory or argv[0].
 * This resolves symlinks to the actual binary's containing directory.
 * Always uses the fixed original 1994 retail ROM fingerprint. */
int zt_rom_executable_directory(char *out_directory, size_t out_capacity);
int zt_rom_find_next_to_executable(char *out_path, size_t out_capacity);

#endif
