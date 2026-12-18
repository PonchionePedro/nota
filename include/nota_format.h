#ifndef NOTA_FORMAT
#define NOTA_FORMAT

#include <stddef.h>

#include "nota_types.h"

/**
 * @brief Overwrites the memory neded to hold, a cenetence.
 *
 * @param buffer The buffer of a Nota_t.
 * @param data Pointer to the NotaData struct.
 * @param offset Total length of the previous centences.
 * @param length Length of the formated text.
 *
 * @note It doesnt reset length at 0.
 */
void nota_format_data_write(union NotaFileBuffer *buffer, const NotaData *data, size_t offset, size_t *length);

/**
 * @brief Overwrites the memory neded to hold, the body of the file.
 *
 * @param buffer The buffer of a Nota_t.
 * @param data Pointer to a data array.
 * @param centences Count of NotaData structs in the array.
 * @param length Length of the formated text.
 *
 * @note It doesnt reset length at 0.
 */
void nota_format_body_write(union NotaFileBuffer *buffer, const NotaData *data, size_t centences, size_t *length);

/**
 * @brief Overwrites the memory neded to hold, the heder of the file.
 *
 * @param buffer The buffer of a Nota_t.
 * @param nota Nota_t instance allocated for the user.
 */
void nota_format_heder_write(union NotaFileBuffer *buffer, const Nota_t *nota);

/**
 * @brief Overwrites the memory neded to hold, a nota file.
 *
 * @param nota Nota_t instance allocated for the user.
 *
 * @return The length of the overwritten data.
 */
size_t nota_format_write(Nota_t *nota);

#endif /* NOTA_FORMAT */
