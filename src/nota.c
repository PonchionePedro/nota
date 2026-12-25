#include <stddef.h>
#include <string.h>

#include "constants.h"
#include "nota.h"
#include "nota_data.h"
#include "nota_format.h"
#include "nota_hash.h"
#include "nota_log.h"
#include "nota_parce.h"
#include "nota_raw_file.h"
#include "nota_types.h"

#include "nota_data.c"
#include "nota_format.c"
#include "nota_hash.c"
#include "nota_log.c"
#include "nota_parce.c"
#include "nota_raw_file.c"

#if defined(_WIN32)
	#define NOTA_PATH_SEPARATOR '\\'
	#define NOTA_PATH_SEPARATOR_LENGTH 2
#else
	#define NOTA_PATH_SEPARATOR '/'
	#define NOTA_PATH_SEPARATOR_LENGTH 1
#endif

void _nota_path(const char *path, const char *name, char *buffer, size_t buffer_length)
{
	NOTA_WARNING_NULL(path);
	NOTA_WARNING_NULL(name);
	NOTA_WARNING_NULL(buffer);

	if (path == NULL || name == NULL || buffer == NULL) {
		return;
	}

	size_t path_length = strnlen(path, NOTA_MAX_PATH_LENGTH);

	if (path_length == 0) {
		snprintf(buffer, buffer_length, "%s.nota", name);
	} else if (path[path_length - 1] == '/' || path[path_length - 1] == '\\') {
		snprintf(buffer, buffer_length, "%s%s.nota", path, name);
	} else {
		snprintf(buffer, buffer_length, "%s%c%s.nota", path, NOTA_PATH_SEPARATOR, name);
	}
}

void nota_initialize(Nota_t *nota, const char *name)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(name);

	if (nota == NULL || name == NULL) {
		return;
	}

	memset(nota->name, '\0', sizeof(nota->name));
	memset(nota->file.buffer, '\0', sizeof(nota->file.buffer));
	for (size_t i = 0; i < NOTA_MAX_CENTENCES; i++) {
		memset(nota->_data[i].name, '\0', sizeof(NotaName));
		memset(&nota->_data[i].type, -1, sizeof(NotaType));
	}
	memset(nota->hash_table, 0, sizeof(nota->hash_table));

	nota->_data_count = 0;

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

	NOTA_INFO("Nota initialized successfully");
}

void nota_relese(Nota_t *nota)
{
	NOTA_WARNING_NULL(nota);

	if (nota == NULL) {
		return;
	}

	memset(nota, 0, sizeof(*nota));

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
	_nota_path(path, nota->name, path_buffer, NOTA_PATH_BUFFER_LENGTH);

	size_t size = 0;
	char *buffer = nota_raw_file_read_alloc((char *)path_buffer, &size);

	const char *file = (const char *)buffer;

	nota->_data_count = 0;

	nota_parce_file(nota, file);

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
	_nota_path(path, nota->name, path_buffer, NOTA_PATH_BUFFER_LENGTH);

	size_t size = 0;

	size = nota_format_write(nota);
	nota_raw_file_write((char *)path_buffer, nota->file.buffer, size);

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

	bool duplicate = nota_name_duplicate(nota, name);

	if (duplicate) {
		NOTA_INFO("Name duplicate, cant add the string");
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
	nota->_data[nota->_data_count].type = NOTA_STRING;

	memcpy(nota->_data[nota->_data_count].name, name, name_length);
	nota->_data[nota->_data_count].name[name_length + 1] = '\0';

	memcpy(nota->_data[nota->_data_count].value.String, value, value_length);
	nota->_data[nota->_data_count].value.String[value_length + 1] = '\0';

	nota_hash_set(nota, name, nota->_data_count);

	nota->_data_count++;
}

void nota_add_boolean(Nota_t *nota, const char *name, bool value)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(name);

	if (nota == NULL || name == NULL) {
		return;
	}

	bool duplicate = nota_name_duplicate(nota, name);

	if (duplicate) {
		NOTA_INFO("Name duplicate, cant add the boolean");
		return;
	}

	size_t name_length = strnlen(name, NOTA_MAX_SYMBOL_LENGTH);
	NOTA_WARNING_IF(name_length > 0);

	if (name_length < 0) {
		return;
	}

	nota->_data[nota->_data_count].type = NOTA_BOOL;

	memcpy(nota->_data[nota->_data_count].name, name, name_length);
	nota->_data[nota->_data_count].name[name_length + 1] = '\0';

	nota->_data[nota->_data_count].value.Boolean = value;

	nota_hash_set(nota, name, nota->_data_count);

	nota->_data_count++;
}

void nota_add_integer(Nota_t *nota, const char *name, int value)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(name);

	if (nota == NULL || name == NULL) {
		return;
	}

	bool duplicate = nota_name_duplicate(nota, name);

	if (duplicate) {
		NOTA_INFO("Name duplicate, cant add the integer");
		return;
	}

	size_t name_length = strnlen(name, NOTA_MAX_SYMBOL_LENGTH);
	NOTA_WARNING_IF(name_length > 0);

	if (name_length < 0) {
		return;
	}

	nota->_data[nota->_data_count].type = NOTA_INTEGER;

	memcpy(nota->_data[nota->_data_count].name, name, name_length);
	nota->_data[nota->_data_count].name[name_length + 1] = '\0';

	nota->_data[nota->_data_count].value.Integer = value;

	nota_hash_set(nota, name, nota->_data_count);

	nota->_data_count++;
}

void nota_add_float(Nota_t *nota, const char *name, float value)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(name);

	if (nota == NULL || name == NULL) {
		return;
	}

	bool duplicate = nota_name_duplicate(nota, name);

	if (duplicate) {
		NOTA_INFO("Name duplicate, cant add the float");
		return;
	}

	size_t name_length = strnlen(name, NOTA_MAX_SYMBOL_LENGTH);
	NOTA_WARNING_IF(name_length > 0);

	if (name_length < 0) {
		return;
	}

	nota->_data[nota->_data_count].type = NOTA_FLOAT;

	memcpy(nota->_data[nota->_data_count].name, name, name_length);
	nota->_data[nota->_data_count].name[name_length + 1] = '\0';

	nota->_data[nota->_data_count].value.Float = value;

	nota_hash_set(nota, name, nota->_data_count);

	nota->_data_count++;
}

NotaValue *nota_value(Nota_t *nota, const char *name)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(name);

	if (nota == NULL || name == NULL) {
		return NULL;
	}

	size_t index = 0;

	if (!nota_hash_get(nota, name, &index)) {
		return NULL;
	}

	return &nota->_data[index].value;
}

NotaType nota_type(Nota_t *nota, const char *name)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(name);

	if (nota == NULL || name == NULL) {
		return NOTA_NULL;
	}

	size_t index = 0;

	if (!nota_hash_get(nota, name, &index)) {
		return NOTA_NULL;
	}

	return nota->_data[index].type;
}

void nota_data_reprecentation(NotaData *data)
{
	NOTA_WARNING_NULL(data);

	if (data == NULL) {
		printf("(NotaData){}\n");
		return;
	}

	switch (data->type) {

	case NOTA_STRING:
		printf("(NotaData){ name: %s, type: String, value: \"%s\" }\n", data->name, data->value.String);
		return;

	case NOTA_BOOL:
		printf("(NotaData){ name: %s, type: Boolean, value: %s }\n", data->name,
			data->value.Boolean ? "true" : "false");
		return;

	case NOTA_INTEGER:
		printf("(NotaData){ name: %s, type: Integer, value: %d }\n", data->name, data->value.Integer);
		return;

	case NOTA_FLOAT:
		printf("(NotaData){ name: %s, type: Float, value: %f }\n", data->name, data->value.Float);
		return;

	default:
		printf("(NotaData){ name: %s, type: NULL, value: %s }\n", data->name, data->value.String);
		return;
	}
}

void nota_reprecentation(Nota_t *nota)
{
	NOTA_WARNING_NULL(nota);

	if (nota == NULL) {
		printf("(Nota_t){}\n");
		return;
	}

	printf("(Nota_t) {\n	name       : \"%s\"\n	data_count : %zu\n	data       : {\n", nota->name,
		nota->_data_count);

	for (size_t i = 0; i < nota->_data_count; i++) {
		printf("		");
		nota_data_reprecentation(&nota->_data[i]);
	}

	printf("%s", "	}\n	hash       : { ");

	for (size_t i = 0; i < NOTA_MAX_CENTENCES; i++) {

		if (nota->hash_table[i].used) {
			printf("%zu ", nota->hash_table[i].index);
		}
	}

	printf("%s", "}\n}\n");
}
