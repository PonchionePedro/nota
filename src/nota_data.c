#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include "constants.h"
#include "nota_log.h"
#include "nota_types.h"

static inline bool _raw_type_compare(const NotaRawType rawtype, const char *type_lieral, size_t n)
{
	return strncmp(rawtype, type_lieral, n) == 0;
}

static inline bool _raw_string_compare(const NotaRawSymbol rawvalue, const char *string, size_t n)
{
	return strncmp(rawvalue, string, n) == 0;
}

NotaType nota_data_type(const NotaRawType rawtype)
{
	if (_raw_type_compare(rawtype, "String", 6)) {
		return NOTA_STRING;
	} else if (_raw_type_compare(rawtype, "Boolean", 7)) {
		return NOTA_BOOL;
	} else if (_raw_type_compare(rawtype, "Integer", 7)) {
		return NOTA_INTEGER;
	} else if (_raw_type_compare(rawtype, "Float", 5)) {
		return NOTA_FLOAT;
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

float nota_string_to_float(const char *string)
{
	NOTA_WARNING_NULL(string);

	if (string == NULL) {
		return 0.0f;
	}

	// Up to 9 significant digits are read as an integer and scaled once at the end,
	// later digits only move the decimal point.
	unsigned int digits = 0;
	int digitCount = 0;
	int exponent = 0;
	float sign = 1.0f;

	if (string != NULL) {

		if ((string[0] == '+') || (string[0] == '-')) {
			if (string[0] == '-')
				sign = -1.0f;
			string++;
		}

		int i = 0;
		for (; ((string[i] >= '0') && (string[i] <= '9')); i++) {

			if (digitCount < 9) {

				digits = digits * 10 + (unsigned int)(string[i] - '0');

				if (digits > 0) {
					digitCount++;
				}

			} else {
				exponent++;
			}
		}

		if (string[i] == '.') {

			i++;

			for (; ((string[i] >= '0') && (string[i] <= '9')); i++) {
				if (digitCount < 9) {

					digits = digits * 10 + (unsigned int)(string[i] - '0');

					if (digits > 0) {
						digitCount++;
					}

					exponent--;
				}
			}
		}

		if (((string[i] == 'e') || (string[i] == 'E')) && (i > 0)) {

			int j = i + 1;
			int exponentSign = 1;
			int exponentValue = 0;

			if ((string[j] == '+') || (string[j] == '-')) {

				if (string[j] == '-') {
					exponentSign = -1;
				}

				j++;
			}

			if ((string[j] >= '0') && (string[j] <= '9')) {

				for (; ((string[j] >= '0') && (string[j] <= '9')); j++)

					if (exponentValue < 1000) {
						exponentValue = exponentValue * 10 + (string[j] - '0');
					}

				exponent += exponentSign * exponentValue;
			}
		}
	}

	float value = (float)digits;

	if (value != 0.0f) {
		// Scale in exact steps of 1e10, stopping once the value overflows or underflows.
		while ((exponent > 10) && (value < 3.4e38f)) {
			value *= 1e10f;
			exponent -= 10;
		}
		while ((exponent < -10) && (value > 0.0f)) {
			value /= 1e10f;
			exponent += 10;
		}

		// Powers of ten up to 1e10 are exact in a float.
		int powerCount = (exponent < 0) ? -exponent : exponent;
		float power = 1.0f;
		if (powerCount <= 10) {
			for (int k = 0; k < powerCount; k++) {
				power *= 10.0f;
			}
		}
		if (exponent > 0) {
			value *= power;
		} else if (exponent < 0) {
			value /= power;
		}
	}

	return value * sign;
}

void _fail_value(NotaValue *value)
{
	memcpy(value->String, "Corrupted type or null type given.", 34);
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

	case NOTA_FLOAT:
		value->Float = nota_string_to_float(rawvalue);
		NOTA_INFO("Float loaded");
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
