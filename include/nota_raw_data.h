#ifndef NOTA_RAW_DATA
#define NOTA_RAW_DATA

#include <stdbool.h>
#include <stddef.h>

#include "nota_types.h"

/**
 * @brief Count how much centences wold it be in a text.
 *
 * @note Internaly just count how much '*' are in the text.
 */
size_t nota_count_centences(const char *file);

/**
 * @brief Parce the first centence found.
 *
 * @param centence The text that holds the centence.
 * @param buffer Pointer to a NotaRawData allocated for the user.
 * @param seek The index of the last charcter read.
 */
bool nota_parce_centence(const char *centence, NotaRawData *buffer, size_t *seek);

/**
 * @brief Allocates the memory neded to hold, the content of the file.
 *
 * @param file A file whit the extension `.nota`.
 * @param centences Count of the NotaRawData allocated.
 */
NotaRawData *nota_raw_data_alloc(const char *file, size_t *centences);

/**
 * @brief Frees the memory allocated for the function `nota_raw_data_alloc`.
 *
 * @note Also sets the pointer `*buffer` as null.
 */
void nota_raw_data_free(NotaRawData **buffer);

#endif /* NOTA_RAW_DATA */
