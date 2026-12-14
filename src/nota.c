#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "constants.h"
#include "nota.h"
#include "nota_data.h"
#include "nota_format.h"
#include "nota_log.h"
#include "nota_raw_data.h"
#include "nota_raw_file.h"
#include "nota_types.h"

#include "nota_data.c"
#include "nota_format.c"
#include "nota_raw_data.c"
#include "nota_raw_file.c"

#define NOTA_PATH_BUFFER_LENGTH 1024
#define NOTA_MAX_PATH_LENGTH 762

void _nota_path(const char *path, const char *name, char *buffer)
{
	NOTA_WARNING_NULL(path);
	NOTA_WARNING_NULL(name);
	NOTA_WARNING_NULL(buffer);

	if (path == NULL || name == NULL || buffer == NULL) {
		return;
	}

	size_t path_length = strnlen(path, NOTA_MAX_PATH_LENGTH);
	size_t name_length = strnlen(name, NOTA_MAX_ARCHIVE_NAME_LENGTH);

	if (path_length == 0) {
		snprintf(buffer, name_length + 6, "%s.nota", name);
	} else {
		snprintf(buffer, path_length + name_length + 7, "%s/%s.nota", path, name);
	}
}

void nota_initialize(Nota_t *nota, const char *name)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(name);

	if (nota == NULL || name == NULL) {
		return;
	}

	size_t length = strnlen(name, NOTA_MAX_ARCHIVE_NAME_LENGTH);

	if (length > 0) {
		memcpy(nota->name, name, length + 1);
		nota->name[length + 1] = '\0';

		NOTA_INFO("Name seted successfully");
	} else {
		memcpy(nota->name, "undefined", 9 * sizeof(char));
		nota->name[10 * sizeof(char)] = '\0';

		NOTA_INFO("Invalid name using default name");
	}

	nota->_data = NULL;
	nota->_data_count = 0;

	NOTA_INFO("Nota initialized successfully");
}

void nota_relese(Nota_t *nota)
{
	NOTA_WARNING_NULL(nota);

	if (nota == NULL) {
		return;
	}

	memset(nota->name, 0, sizeof(nota->name));

	nota_data_free(&nota->_data);
	nota->_data_count = 0;

	NOTA_INFO("Nota relesed successfully");
}

void nota_load(Nota_t *nota, const char *path)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(path);

	if (nota == NULL || path == NULL) {
		return;
	}

	char path_buffer[NOTA_PATH_BUFFER_LENGTH] = { 0 };
	_nota_path(path, nota->name, path_buffer);

	size_t size = 0;
	char *buffer = nota_raw_file_read_alloc((char *)path_buffer, &size);

	const char *file = (const char *)buffer;

	nota->_data_count = 0;

	NotaRawData *rawdata = nota_raw_data_alloc(file, &nota->_data_count);
	nota->_data = nota_data_alloc(rawdata, &nota->_data_count);

	nota_raw_data_free(&rawdata);
	nota_raw_file_read_free(&buffer);

	NOTA_INFO("Nota file loaded successfully");
}

void nota_write(Nota_t *nota, const char *path)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(path);

	if (nota == NULL || path == NULL) {
		return;
	}

	char path_buffer[NOTA_PATH_BUFFER_LENGTH] = { 0 };
	_nota_path(path, nota->name, path_buffer);

	size_t size = 0;
	char *data = nota_format_alloc(nota, &size);

	nota_raw_file_write((char *)path_buffer, data, size);

	nota_format_free(&data);

	NOTA_INFO("Nota file wrote successfully");
}

void nota_add_string(Nota_t *nota, const char *name, const char *value)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(name);
	NOTA_WARNING_NULL(value);

	if (nota == NULL || name == NULL || value == NULL) {
		return;
	}

	size_t name_length = strnlen(name, NOTA_MAX_SYMBOL_LENGTH);
	NOTA_WARNING_IF(name_length > 0);

	if (name_length < 0) {
		return;
	}

	size_t value_length = strnlen(value, NOTA_MAX_SYMBOL_LENGTH);
	NOTA_WARNING_IF(value_length > 0);

	if (value_length < 0) {
		return;
	}

	NotaData string = { .type = NOTA_STRING };

	memcpy(string.name, name, name_length);
	string.name[name_length + 1] = '\0';

	memcpy(string.value, value, value_length);
	string.value[value_length + 1] = '\0';

	nota->_data_count++;

	NotaData *temp;

	if (nota->_data == NULL) {
		temp = malloc(nota->_data_count * sizeof(NotaData));
		NOTA_INFO("Data allocated");
	} else {
		temp = realloc(nota->_data, nota->_data_count * sizeof(NotaData));
		NOTA_INFO("New data allocated");
	}

	NOTA_WARNING_NULL(temp);

	if (temp == NULL) {
		return;
	}

	NOTA_INFO("The allocation of data succeed");

	nota->_data = temp;
	nota->_data[nota->_data_count - 1] = string;
}

NotaValue *nota_value(Nota_t *nota, const char *name)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(name);

	if (nota == NULL || name == NULL) {
		return NULL;
	}

	for (size_t i = 0; i < nota->_data_count; i++) {

		if (strncmp(nota->_data[i].name, name, NOTA_MAX_SYMBOL_LENGTH) == 0) {
			return &nota->_data[i].value;
		}
	}

	return NULL;
}
