#ifndef NOTA_DATA
#define NOTA_DATA

#include <stddef.h>

#include "nota_types.h"

/**
 * @brief Converts a null-terminated string to an integer value.
 *
 * Adapted from the `TextToInteger` implementation in raylib
 * by Ramon Santamaria (@raysan5) (zlib/libpng License).
 * Modified to use internal null-check logging and bounded string length.
 *
 * @param string Null-terminated string to convert (must not be NULL).
 * @return The resulting integer value (returns 0 if `string` is NULL or invalid).
 *
 * @see https://github.com/raysan5/raylib/blob/master/src/rtext.c
 */
int nota_string_to_integer(const char *string);

/**
 * @brief Overwrites the memory neded to hold a NotaData struct.
 *
 * @param data NotaData buffer.
 * @param rawdata NotaRawData buffer.
 */
void nota_data_write(NotaData *data, const NotaRawData *rawdata);

#endif /* NOTA_DATA */
