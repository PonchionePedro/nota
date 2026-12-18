#ifndef NOTA_DATA
#define NOTA_DATA

#include <stddef.h>

#include "nota_types.h"

/**
 * @brief Transform a NotaRawType into his NotaType value.
 */
NotaType nota_data_type(const NotaRawType rawtype);

/**
 * @brief Overwrites the memory neded to hold a NotaData struct.
 *
 * @param data NotaData buffer.
 * @param rawdata NotaRawData buffer.
 */
void nota_data_write(NotaData *data, const NotaRawData *rawdata);

#endif /* NOTA_DATA */
