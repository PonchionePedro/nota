#ifndef NOTA_DATA
#define NOTA_DATA

#include <stddef.h>

#include "nota_types.h"

/**
 * @brief Transform a NotaRawType into his NotaType value.
 */
NotaType nota_data_type(NotaRawType rawtype);

/**
 * @brief Allocates the memory neded to hold, the content of the file.
 *
 * @param rawdata NotaRawData buffer.
 * @param centences Count of the NotaRawData allocated.
 */
NotaData *nota_data_alloc(NotaRawData *rawdata, size_t *centences);

/**
 * @brief Frees the memory allocated for the function `nota_data_alloc`.
 *
 * @note Also sets the pointer `*buffer` as null.
 */
void nota_data_free(NotaData **buffer);

/**
 * @brief Overwrites the memory neded to hold, the content of the file.
 *
 * @param buffer NotaData buffer.
 * @param max_size The size of buffer.
 * @param rawdata NotaRawData buffer.
 * @param centences Count of the NotaRawData allocated.
 */
void nota_data_write(NotaData *buffer, size_t max_size, NotaRawData *rawdata, size_t *centences);

#endif /* NOTA_DATA */
