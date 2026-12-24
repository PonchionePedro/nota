#ifndef NOTA
#define NOTA

#include "nota_types.h"

/**
 * @brief Set the name, and reset variables.
 *
 * @param nota Nota_t instance allocated for the user.
 * @param name The name of the `.nota` file.
 *
 * @note Nota is going to alloc data in the heap during his lifetime.
 */
void nota_initialize(Nota_t *nota, const char *name);

/**
 * @brief Relese the memory allocated along the nota usage.
 *
 * @param nota Nota_t instance allocated for the user
 */
void nota_relese(Nota_t *nota);

/**
 * @brief Load a file into the nota given.
 *
 * @param nota Nota_t instance allocated for the user
 * @param path Path to the file to load.
 *
 * @note This function alloc data in the heap.
 */
void nota_load(Nota_t *nota, const char *path);

/**
 * @brief Write the `.nota` file into the path given.
 *
 * @param nota Nota_t instance allocated for the user
 * @param path Path to write the file.
 *
 * @note This function alloc data in the heap.
 */
void nota_write(Nota_t *nota, const char *path);

/**
 * @brief Add a string centence to the file.
 *
 * @param nota Nota_t instance allocated for the user
 * @param name Tag or name to find the data.
 * @param value String value of the data.
 *
 * @warning Using the charcters '*', '(', ')' may cause parsing errors.
 */
void nota_add_string(Nota_t *nota, const char *name, const char *value);

/**
 * @brief Add a Boolean centence to the file.
 *
 * @param nota Nota_t instance allocated for the user
 * @param name Tag or name to find the data.
 * @param value Boolean value of the data.
 */
void nota_add_boolean(Nota_t *nota, const char *name, bool value);

/**
 * @brief Add an Integer centence to the file.
 *
 * @param nota Nota_t instance allocated for the user
 * @param name Tag or name to find the data.
 * @param value Integer value of the data.
 */
void nota_add_integer(Nota_t *nota, const char *name, int value);

/**
 * @brief Add a Float centence to the file.
 *
 * @param nota Nota_t instance allocated for the user
 * @param name Tag or name to find the data.
 * @param value Float value of the data.
 */
void nota_add_float(Nota_t *nota, const char *name, float value);

/**
 * @brief Get The value corresponding to the name.
 *
 * @param nota Nota_t instance allocated for the user
 * @param name Tag or name to find the data.
 *
 * @return The value asigned to the name or NULL in case
 * that the name wasnt registered.
 */
NotaValue *nota_value(Nota_t *nota, const char *name);

/**
 * @brief Get The type corresponding to the name.
 *
 * @param nota Nota_t instance allocated for the user
 * @param name Tag or name to find the data.
 *
 * @return The type of the centence: In case of
 * failure return NOTA_NULL.
 */
NotaType nota_type(Nota_t *nota, const char *name);

/**
 * @brief Print in the stdout a NotaData reper.
 *
 * @param nota data NotaData pointer.
 */
void nota_data_reprecentation(NotaData *data);

/**
 * @brief Print in the stdout a Nota_t reper.
 *
 * @param nota Nota_t instance allocated for the user
 *
 * @note Exclude the flie field.
 */
void nota_reprecentation(Nota_t *nota);

#endif /* NOTA */
