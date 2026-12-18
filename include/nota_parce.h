#ifndef NOTA_RAW_DATA
#define NOTA_RAW_DATA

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
 * @param nota Nota_t instance allocated for the user.
 * @param file The `.nota` file to parce.
 */
void nota_parce_file(Nota_t *nota, const char *file);

#endif /* NOTA_RAW_DATA */
