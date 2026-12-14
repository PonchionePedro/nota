#ifndef NOTA_FORMAT
#define NOTA_FORMAT

#include <stddef.h>

#include "nota_types.h"

/**
 * @brief Allocates the memory neded to hold, a cenetence.
 *
 * @param data Pointer to the NotaData struct
 * @param length Length of the formated text.
 */
char *nota_format_data_alloc(NotaData *data, size_t *length);

/**
 * @brief Frees the memory allocated for the function `nota_format_data_alloc`.
 *
 * @note Also sets the pointer `*buffer` as null.
 */
void nota_format_data_free(char **buffer);

/**
 * @brief Allocates the memory neded to hold, the body of the file.
 *
 * @param data NotaData buffer that holds several centences.
 * @param centences Count of the centences on the buffer.
 * @param length Length of the formated text.
 */
char *nota_format_file_alloc(NotaData *data, size_t centences, size_t *length);

/**
 * @brief Frees the memory allocated for the function `nota_format_file_alloc`.
 *
 * @note Also sets the pointer `*buffer` as null.
 */
void nota_format_file_free(char **buffer);

/**
 * @brief Allocates the memory neded to hold, the heder of the nota file.
 *
 * @param nota Nota_t that reprecents the file.
 * @param length Length of the formated text.
 */
char *nota_format_heder_alloc(Nota_t *nota, size_t *length);

/**
 * @brief Frees the memory allocated for the function `nota_format_heder_alloc`.
 *
 * @note Also sets the pointer `*buffer` as null.
 */
void nota_format_heder_free(char **buffer);

/**
 * @brief Allocates the memory neded to hold, the hole file.
 *
 * @param nota Nota_t that reprecents the file.
 * @param length Length of the formated text.
 */
char *nota_format_alloc(Nota_t *nota, size_t *length);

/**
 * @brief Frees the memory allocated for the function `nota_format_alloc`.
 *
 * @note Also sets the pointer `*buffer` as null.
 */
void nota_format_free(char **buffer);

#endif /* NOTA_FORMAT */
