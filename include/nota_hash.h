#ifndef NOTA_HASH
#define NOTA_HASH

#include <stdbool.h>
#include <stdint.h>

#include "nota_types.h"

/**
 * @brief 32-bit FNV-1 and FNV-1a non-zero initial basis.
 *
 * The FNV-1 initial basis is the FNV-0 hash of the following 32 octets:
 * `chongo <Landon Curt Noll> /\../\` (where `\` are literal ASCII 0x5c characters).
 *
 * @note The FNV-1a initial basis is the same value as FNV-1 by definition.
 * @see https://github.com/lcn2/fnv/blob/master/fnv.h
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
 * @see https://github.com/lcn2/fnv/blob/master/hash_32a.c
 */
uint32_t fnv_32a_str(const char *string, uint32_t hash_value);

/**
 * @brief Base hash function wrapper of the `fnv_32a_str` function.
 *
 * @param key A string value.
 */
uint32_t nota_hash(const char *key);

/**
 * @brief Compare two non-empty NotaNames, stop if find a '\0'.
 *
 * @param a NotaName value.
 * @param b NotaName value.
 * @param n Limit of the serch.
 *
 * @return True if a and b are equal.
 */
bool nota_name_compare(const NotaName a, const NotaName b, size_t n);

/**
 * @brief Checks if `name` is into the `_data` field.
 *
 * @param name String value.
 *
 * @return True if name is alrready used.
 */
bool nota_name_duplicate(Nota_t *nota, const char *name);

/**
 * @brief Set a hash value in the hash table of nota.
 *
 * @param nota Nota_t instance allocated for the user.
 * @param key String (name of the value).
 * @param value_index Index of the value on the `_data` field.
 */
void nota_hash_set(Nota_t *nota, const char *key, size_t value_index);

/**
 * @brief Set a hash value in the hash table of nota.
 *
 * @param nota Nota_t instance allocated for the user.
 * @param key String (name of the value).
 * @param index The index of the value on the `_data` field.
 *
 * @return True if got a value.
 *
 * @note Hash colition system fails on index (NOTA_MAX_SYMBOL_LENGTH - 1).
 */
bool nota_hash_get(const Nota_t *nota, const char *key, size_t *index);

#endif /* NOTA_HASH */
