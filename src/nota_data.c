#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include "constants.h"
#include "nota_log.h"
#include "nota_types.h"

static inline bool _raw_type_compare(const NotaRawType rawtype, const char *type_lieral)
{
	return strncmp(rawtype, type_lieral, NOTA_MAX_TYPE_LENGTH) == 0;
}

static inline bool _raw_string_compare(const NotaRawSymbol rawvalue, const char *string, size_t n)
{
	return strncmp(rawvalue, string, n) == 0;
}

NotaType nota_data_type(const NotaRawType rawtype)
{
	if (_raw_type_compare(rawtype, "String")) {
		return NOTA_STRING;
	} else if (_raw_type_compare(rawtype, "Boolean")) {
		return NOTA_BOOL;
	} else if (_raw_type_compare(rawtype, "Integer")) {
		return NOTA_INTEGER;
	} else {
		return NOTA_NULL;
	}
}

int nota_string_to_integer(const char *string)
{
	NOTA_WARNING_NULL(string);

	if (string == NULL) {
		return 0;
	}

	size_t length = strnlen(string, NOTA_MAX_SYMBOL_LENGTH);
	int value = 0;
	int sign = 1;

	if (string[0] == '-' || string[0] == '+') {
		if (string[0] == '-') {
			sign = -1;
		}

		string++;
		length--;
	}

	for (size_t i = 0; (i < length) && (string[i] >= '0') && (string[i] <= '9'); i++) {
		value = value * 10 + (int)(string[i] - '0');
	}

	return value * sign;
}

void _fail_value(NotaValue *value)
{
	memcpy(value->String, "Corrupted type of null type given.", 34);
	value->String[35] = '\0';

	NOTA_INFO("Unknown type or corrupted value");
}

void nota_data_value(NotaValue *value, const NotaRawSymbol rawvalue, const NotaType type)
{
	NOTA_WARNING_NULL(value);
	NOTA_WARNING_NULL(rawvalue);

	if (value == NULL || rawvalue == NULL) {
		return;
	}

	switch (type) {

	case NOTA_STRING:
		memcpy(value->String, rawvalue, NOTA_MAX_SYMBOL_LENGTH - 2);
		value->String[NOTA_MAX_SYMBOL_LENGTH - 1] = '\0';

		NOTA_INFO("String loaded");
		break;

	case NOTA_BOOL:

		if (_raw_string_compare(rawvalue, "true", 4)) {

			value->Boolean = true;

			NOTA_INFO("Boolean [true] loaded");
			break;

		} else if (_raw_string_compare(rawvalue, "false", 5)) {

			value->Boolean = false;

			NOTA_INFO("Boolean [false] loaded");
			break;

		} else {
			NOTA_INFO("Boolean fail to load");
			_fail_value(value);
			break;
		}

	case NOTA_INTEGER:
		value->Integer = nota_string_to_integer(rawvalue);
		NOTA_INFO("Integer loaded");
		break;

	default:
		_fail_value(value);
		break;
	}
}

void nota_data_write(NotaData *data, const NotaRawData *rawdata)
{
	NOTA_WARNING_NULL(data);
	NOTA_WARNING_NULL(rawdata);

	if (data == NULL || rawdata == NULL) {
		return;
	}

	memcpy(data->name, rawdata->name, NOTA_MAX_SYMBOL_LENGTH - 2);
	data->name[NOTA_MAX_SYMBOL_LENGTH - 1] = '\0';

	data->type = nota_data_type(rawdata->type);
	nota_data_value(&data->value, rawdata->value, data->type);

	NOTA_INFO("Data overwritten successfully");
}
