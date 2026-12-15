#ifndef NOTA_DATA
#define NOTA_DATA

#include <stddef.h>

#include "nota_types.h"

/**
 * @brief Transform a NotaRawType into his NotaType value.
 */
NotaType nota_data_type(NotaRawType rawtype);

/**
 * @brief Overwrites the memory neded to hold, the content of the file.
 *
 * @param data NotaData buffer.
 * @param rawdata NotaRawData buffer.
 */
void nota_data_write(NotaData *data, NotaRawData *rawdata);

/**
 * @brief Overwrites the memory neded to hold, the content of the file.
 *
 * @param buffer NotaData buffer.
 * @param max_size The size of buffer.
 * @param rawdata NotaRawData buffer.
 * @param centences Count of the NotaRawData allocated.
 */
void nota_data_writes(NotaData *buffer, size_t max_size, NotaRawData *rawdata, size_t *centences);

#endif /* NOTA_DATA */
