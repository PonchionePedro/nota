#ifndef NOTA_HASH
#define NOTA_HASH

#include <stdint.h>

/**
 * @brief 32-bit FNV-1 and FNV-1a non-zero initial basis.
 *
 * The FNV-1 initial basis is the FNV-0 hash of the following 32 octets:
 * `chongo <Landon Curt Noll> /\../\` (where `\` are literal ASCII 0x5c characters).
 *
 * @note The FNV-1a initial basis is the same value as FNV-1 by definition.
 * @see http://isthe.com
 */
#define FNV1_32_INIT ((uint32_t)0x811c9dc5u)

/**
 * @brief Performs a 32-bit Fowler/Noll/Vo (FNV-1a) hash on a null-terminated string.
 *
 * Based on the reference implementation by Glenn Fowler, Landon Curt Noll,
 * and Kiem-Phong Vo (Public Domain / CC0).
 *
 * @param string Null-terminated string to hash (must not be NULL).
 * @param hash_value Initial hash seed (use `FNV1_32_INIT`) or a previous hash state for chaining.
 * @return The resulting 32-bit FNV-1a hash value.
 *
 * @see http://isthe.com
 */
uint32_t fnv_32a_str(const char *string, uint32_t hash_value);

/**
 * @brief Base hash function wrapper of the `fnv_32a_str` function.
 *
 * @param key A string value.
 */
uint32_t nota_hash(const char *key);

#endif /* NOTA_HASH */
