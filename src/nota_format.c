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

	case NOTA_INTEGER:
		return "Integer";

	case NOTA_FLOAT:
		return "Float";

	default:
		return NULL;
	}
}

const char *_nota_format_type(const NotaValue value, const NotaType type)
{
	switch (type) {

	case NOTA_STRING:
		return "* %s (%s)\n\"%s\"\n\n";

	case NOTA_BOOL:

		if (value.Boolean) {
			return "* %s (%s)\ntrue\n\n";
		} else {
			return "* %s (%s)\nfalse\n\n";
		}

	case NOTA_INTEGER:
		return "* %s (%s)\n%d\n\n";

	case NOTA_FLOAT:
		return "* %s (%s)\n%f\n\n";

	default:
		return NULL;
	}
}

void nota_format_data_write(union NotaFileBuffer *buffer, const NotaData *data, size_t offset, size_t *length)
{
	NOTA_WARNING_NULL(data);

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

	char *format_pointer = buffer->named.body + offset;

	if (data->type == NOTA_STRING || data->type == NOTA_NULL) {

		*length = snprintf(
			format_pointer, NOTA_MAX_CENTENCE_LENGTH, format, data->name, TYPE_LITERAL, data->value.String);

	} else if (data->type == NOTA_BOOL) {

		*length = snprintf(format_pointer, NOTA_MAX_CENTENCE_LENGTH, format, data->name, TYPE_LITERAL);

	} else if (data->type == NOTA_INTEGER) {

		*length = snprintf(format_pointer, NOTA_MAX_CENTENCE_LENGTH, format, data->name, TYPE_LITERAL,
			data->value.Integer);
	} else if (data->type == NOTA_FLOAT) {

		*length = snprintf(
			format_pointer, NOTA_MAX_CENTENCE_LENGTH, format, data->name, TYPE_LITERAL, data->value.Float);
	}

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
