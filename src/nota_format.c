#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "constants.h"
#include "nota_log.h"
#include "nota_types.h"

#define NOTA_MAX_FORMAT_NAME_LENGTH 40

#define NOTA_FORMAT_SEPARATOR "================================================================\n"
#define NOTA_FORMAT_HEDER "%s %s %s\n"

#define NOTA_FORMAT_CENTENCE_MAX_LENGTH 16

const char *nota_type_literal(NotaType type)
{
	switch (type) {

	case NOTA_STRING:
		return "String";

	default:
		return NULL;
	}
}

size_t nota_format_value_length(NotaValue value, NotaType type)
{
	NOTA_WARNING_NULL(value);

	if (value == NULL) {
		return 0;
	}

	size_t length = 0;

	switch (type) {

	case NOTA_STRING:
		length = strnlen(value, NOTA_MAX_SYMBOL_LENGTH);
		break;

	default:
		break;
	}

	return length;
}

const char *nota_format_type(NotaType type)
{
	switch (type) {

	case NOTA_STRING:
		return "* %s (%s)\n\"%s\"\n";

	default:
		return NULL;
	}
}

char *nota_format_data_alloc(NotaData *data, size_t *length)
{
	NOTA_WARNING_NULL(data);
	NOTA_WARNING_IF(NOTA_NULL != data->type);

	if (data == NULL || data->type == NOTA_NULL) {
		return NULL;
	}

	const char *format = nota_format_type(data->type);
	NOTA_WARNING_NULL(format);

	if (format == NULL) {
		return NULL;
	}

	const char *TYPE_LITERAL = nota_type_literal(data->type);
	NOTA_WARNING_NULL(TYPE_LITERAL);

	if (TYPE_LITERAL == NULL) {
		return NULL;
	}

	size_t format_centence_length = strnlen(format, NOTA_FORMAT_CENTENCE_MAX_LENGTH);
	size_t length_name = strnlen(data->name, NOTA_MAX_SYMBOL_LENGTH);
	size_t length_type = strnlen(TYPE_LITERAL, NOTA_MAX_TYPE_LENGTH);
	size_t length_value = nota_format_value_length(data->value, data->type);

	size_t format_length = format_centence_length + length_name + length_type + length_value;

	char *buffer = malloc(format_length * sizeof(char));
	NOTA_WARNING_NULL(buffer);

	if (buffer == NULL) {
		return NULL;
	}
	NOTA_INFO("Data Format allocated succssesfully");

	*length = snprintf(buffer, format_length, format, data->name, TYPE_LITERAL, data->value);

	return buffer;
}

void nota_format_data_free(char **buffer)
{
	NOTA_WARNING_NULL(buffer);
	NOTA_WARNING_NULL(*buffer);

	if (buffer == NULL || *buffer == NULL) {
		return;
	}

	NOTA_INFO("Data format freed succssesfully");

	free(*buffer);
	*buffer = NULL;
}

char *nota_format_file_alloc(NotaData *data, size_t centences, size_t *length)
{
	NOTA_WARNING_NULL(data);
	NOTA_WARNING_IF(centences > 0);

	if (data == NULL || centences == 0) {
		return NULL;
	}

	size_t buffer_length = centences * 2;
	size_t format_length[centences];
	char *fdata[centences];

	for (size_t i = 0; i < centences; i++) {
		fdata[i] = nota_format_data_alloc(&data[i], &format_length[i]);
		buffer_length += format_length[i];
	}

	char *buffer = malloc(buffer_length * sizeof(char));
	NOTA_WARNING_NULL(buffer);

	if (buffer == NULL) {
		return NULL;
	}
	NOTA_INFO("File format allocated succssesfully");

	buffer[0] = '\0';

	for (size_t i = 0; i < centences; i++) {

		strncat(buffer, fdata[i], format_length[i]);
		strncat(buffer, "\n", 1);

		nota_format_data_free(&fdata[i]);
	}

	*length = buffer_length;

	return buffer;
}

void nota_format_file_free(char **buffer)
{
	NOTA_WARNING_NULL(buffer);
	NOTA_WARNING_NULL(*buffer);

	if (buffer == NULL || *buffer == NULL) {
		return;
	}

	NOTA_INFO("File format freed succssesfully");

	free(*buffer);
	*buffer = NULL;
}

char *nota_format_heder_alloc(Nota_t *nota, size_t *length)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(length);

	if (nota == NULL || length == NULL) {
		return NULL;
	}

	const int nota_length = 5;
	const int vertion_length = 6;
	int name_length = strnlen(nota->name, NOTA_MAX_ARCHIVE_NAME_LENGTH);

	char name[NOTA_MAX_FORMAT_NAME_LENGTH] = { 0 };

	memcpy(name, nota->name, NOTA_MAX_FORMAT_NAME_LENGTH - 2);
	name[NOTA_MAX_FORMAT_NAME_LENGTH - 1] = '\0';

	if (name_length > NOTA_MAX_FORMAT_NAME_LENGTH) {

		memcpy((name + NOTA_MAX_FORMAT_NAME_LENGTH - 9), "...", 3);
		memcpy((name + NOTA_MAX_FORMAT_NAME_LENGTH - 6), (nota->name + (name_length - 4)), 4);
		name[NOTA_MAX_FORMAT_NAME_LENGTH - 1] = '\0';

		name_length = NOTA_MAX_FORMAT_NAME_LENGTH;
	}

	int heder_length = nota_length + vertion_length + name_length + 2;
	char *format = malloc(heder_length * sizeof(char));
	NOTA_WARNING_NULL(format);

	if (format == NULL) {
		return NULL;
	}

	snprintf(format, heder_length, NOTA_FORMAT_HEDER, "nota", name, NOTA_VERTION);

	const float space = 64.0f;
	int padding = (int)((space / 2.0f) - (heder_length / 2.0f));
	int size = heder_length + padding;

	char *buffer = malloc(size * sizeof(char));
	NOTA_WARNING_NULL(buffer);

	if (buffer == NULL) {
		return NULL;
	}
	NOTA_INFO("Heder format allocated succssesfully");

	*length = size;

	snprintf(buffer, size, "%*s", size, format);
	free(format);

	return buffer;
}

void nota_format_heder_free(char **buffer)
{
	NOTA_WARNING_NULL(buffer);
	NOTA_WARNING_NULL(*buffer);

	if (buffer == NULL || *buffer == NULL) {
		return;
	}

	NOTA_INFO("Heder format freed succssesfully");

	free(*buffer);
	*buffer = NULL;
}

char *nota_format_alloc(Nota_t *nota, size_t *length)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(length);

	if (nota == NULL || length == NULL) {
		return NULL;
	}

	size_t heder_size = 0;
	size_t content_size = 0;
	size_t cursor = 0;

	char *heder = nota_format_heder_alloc(nota, &heder_size);
	heder[heder_size - 1] = '\n';

	char *content = nota_format_file_alloc(nota->_data, nota->_data_count, &content_size);
	content[content_size - 1] = '\0';

	size_t buffer_size = 196 + heder_size + content_size;

	char *buffer = malloc(buffer_size * sizeof(char));
	NOTA_WARNING_NULL(buffer);

	if (buffer == NULL) {
		return NULL;
	}
	NOTA_INFO("Nota format allocated succssesfully");

	memcpy(buffer, NOTA_FORMAT_SEPARATOR, 65);
	cursor += 65;

	memcpy((buffer + cursor), heder, heder_size);
	cursor += heder_size;

	memcpy((buffer + cursor), NOTA_FORMAT_SEPARATOR, 65);
	cursor += 65;

	buffer[cursor] = '\n';
	cursor += 1;

	memcpy((buffer + cursor), content, content_size);
	cursor += content_size;

	strncat(buffer, NOTA_FORMAT_SEPARATOR, 65);
	cursor += 65;

	nota_format_file_free(&content);
	nota_format_heder_free(&heder);

	*length = cursor - nota->_data_count;

	return buffer;
}

void nota_format_free(char **buffer)
{
	NOTA_WARNING_NULL(buffer);
	NOTA_WARNING_NULL(*buffer);

	if (buffer == NULL || *buffer == NULL) {
		return;
	}

	NOTA_INFO("Nota format freed succssesfully");

	free(*buffer);
	*buffer = NULL;
}
