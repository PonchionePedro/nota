#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "constants.h"
#include "nota_log.h"
#include "nota_types.h"

#define NOTA_MAX_FORMAT_NAME_LENGTH 40

#define NOTA_FORMAT_CENTENCE_MAX_LENGTH 16

const char *_nota_type_literal(const NotaType type)
{
	switch (type) {

	case NOTA_STRING:
		return "String";

	case NOTA_BOOL:
		return "Boolean";

	default:
		return NULL;
	}
}

size_t _nota_format_value_length(const NotaValue value, const NotaType type)
{
	size_t length = 0;

	switch (type) {

	case NOTA_STRING:
		length = strnlen(value.string, NOTA_MAX_SYMBOL_LENGTH);
		break;

	case NOTA_BOOL:

		if (value.boolean) {
			return 4;
		} else {
			return 5;
		}

	default:
		break;
	}

	return length;
}

const char *_nota_format_type(const NotaValue value, const NotaType type)
{
	switch (type) {

	case NOTA_STRING:
		return "* %s (%s)\n\"%s\"\n\n";

	case NOTA_BOOL:

		if (value.boolean) {
			return "* %s (%s)\ntrue\n\n";
		} else {
			return "* %s (%s)\nfalse\n\n";
		}

	default:
		return NULL;
	}
}

void nota_format_data_write(union NotaFileBuffer *buffer, const NotaData *data, size_t offset, size_t *length)
{

	NOTA_WARNING_NULL(data);
	NOTA_WARNING_IF(NOTA_NULL != data->type);

	if (data == NULL || data->type == NOTA_NULL) {
		return;
	}

	const char *format = _nota_format_type(data->value, data->type);
	NOTA_WARNING_NULL(format);

	if (format == NULL) {
		return;
	}

	const char *TYPE_LITERAL = _nota_type_literal(data->type);
	NOTA_WARNING_NULL(TYPE_LITERAL);

	if (TYPE_LITERAL == NULL) {
		return;
	}

	size_t format_centence_length = strlen(format);
	size_t length_name = strnlen(data->name, NOTA_MAX_SYMBOL_LENGTH);
	size_t length_type = strnlen(TYPE_LITERAL, NOTA_MAX_TYPE_LENGTH);
	size_t length_value = _nota_format_value_length(data->value, data->type);

	size_t format_length = format_centence_length + length_name + length_type + length_value;

	*length = snprintf(
		(buffer->named.body + offset), format_length, format, data->name, TYPE_LITERAL, data->value.string);

	NOTA_INFO("Data format overwritten succssesfully");
}

void nota_format_body_write(union NotaFileBuffer *buffer, const NotaData *data, size_t centences, size_t *length)
{
	NOTA_WARNING_NULL(data);
	NOTA_WARNING_IF(centences > 0);

	if (data == NULL || centences == 0) {
		return;
	}

	size_t offset = 0;

	for (size_t i = 0; i < centences; i++) {
		nota_format_data_write(buffer, &data[i], offset, length);
		offset += *length;
	}

	*length = offset;

	NOTA_INFO("Body format overwritten succssesfully");
}

void nota_format_heder_write(union NotaFileBuffer *buffer, const Nota_t *nota)
{
	NOTA_WARNING_NULL(buffer);
	NOTA_WARNING_NULL(nota);

	if (buffer == NULL || nota == NULL) {
		return;
	}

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

	int heder_length = NOTA_FORMAT_LIBNAME_LENGTH + NOTA_FORMAT_VERTION_LENGTH + name_length + 2;

	size_t length = 0;
	const float space = NOTA_FORMAT_SPACE - 1;
	int padding = (int)((space / 2.0f) - (heder_length / 2.0f));

	memset(buffer->named.heder, ' ', NOTA_FORMAT_SPACE);

	length = snprintf(buffer->named.heder, space, "%*s %s %s", padding, NOTA_FORMAT_LIBNAME, name, NOTA_VERTION);

	buffer->named.heder[length] = ' ';
	buffer->named.heder[NOTA_FORMAT_SPACE - 1] = '\n';

	NOTA_INFO("Heder format overwritten succssesfully");
}

size_t nota_format_write(Nota_t *nota)
{
	size_t length = 0;

	memcpy(nota->file.named.top_separator, NOTA_FORMAT_SEPARATOR, NOTA_FORMAT_SPACE);
	nota_format_heder_write(&nota->file, nota);
	memcpy(nota->file.named.middle_separator, NOTA_FORMAT_SEPARATOR, NOTA_FORMAT_SPACE);
	nota->file.named.jump = '\n';

	nota_format_body_write(&nota->file, nota->_data, nota->_data_count, &length);

	memcpy((nota->file.named.body) + length, NOTA_FORMAT_SEPARATOR, NOTA_FORMAT_SPACE);

	NOTA_INFO("Format overwritten succssesfully");

	return (NOTA_FORMAT_SPACE * 4 + length + 1);
}
