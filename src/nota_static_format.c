#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "constants.h"
#include "nota_log.h"
#include "nota_types.h"

#define NOTA_MAX_FORMAT_NAME_LENGTH 40

#define NOTA_FORMAT_HEDER "%s %s %s\n"

#define NOTA_FORMAT_CENTENCE_MAX_LENGTH 16

const char *_nota_type_literal(NotaType type)
{
	switch (type) {

	case NOTA_STRING:
		return "String";

	default:
		return NULL;
	}
}

size_t _nota_format_value_length(NotaValue value, NotaType type)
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

const char *_nota_format_type(NotaType type)
{
	switch (type) {

	case NOTA_STRING:
		return "* %s (%s)\n\"%s\"\n\n";

	default:
		return NULL;
	}
}

void nota_format_data_write(union NotaFileBuffer *buffer, NotaData *data, size_t offset, size_t *length)
{

	NOTA_WARNING_NULL(data);
	NOTA_WARNING_IF(NOTA_NULL != data->type);

	if (data == NULL || data->type == NOTA_NULL) {
		return;
	}

	const char *format = _nota_format_type(data->type);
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

	*length = snprintf((buffer->named.body + offset), format_length, format, data->name, TYPE_LITERAL, data->value);
}

void nota_format_body_write(union NotaFileBuffer *buffer, NotaData *data, size_t centences, size_t *length)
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
}
