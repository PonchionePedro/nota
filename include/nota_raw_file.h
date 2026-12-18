#ifndef NOTA_RAW_FILE
#define NOTA_RAW_FILE

#include <stddef.h>
#include <stdio.h>

/**
 * @brief Get the count of characters of a file.
 *
 * @param rawfile The file to measure.
 *
 * @note Thi function rewind the file.
 */
size_t nota_raw_file_length(FILE *rawfile);

/**
 * @brief Read the content of a file and returns it as a buffer.
 *
 * @param path The path to the file.
 * @param size final size of the buffer.
 *
 * @return A Buffer whit the content of the file.
 */
char *nota_raw_file_read_alloc(const char *path, size_t *size);

/**
 * @brief Frees the memory allocated for the function `nota_raw_file_read_alloc`.
 *
 * @note Also sets the pointer `*buffer` as null.
 */
void nota_raw_file_read_free(char **buffer);

/**
 * @brief Write the data into the file given.
 *
 * @param path The path to the file.
 * @param data Data to write on the character buffer.
 * @param size Size of the character buffer.
 */
void nota_raw_file_write(const char *path, const char *data, size_t size);

#endif /** NOTA_RAW_FILE */
