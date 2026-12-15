#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "constants.h"
#include "nota_log.h"
#include "nota_types.h"

static inline bool _raw_type_compare(NotaRawType rawtype, const char *type_lieral)
{
	return strncmp(rawtype, type_lieral, NOTA_MAX_TYPE_LENGTH) == 0;
}

NotaType nota_data_type(NotaRawType rawtype)
{
	if (_raw_type_compare(rawtype, "String")) {
		return NOTA_STRING;
	} else {
		return NOTA_NULL;
	}
}

void nota_data_value(NotaValue value, NotaRawSymbol rawvalue, NotaType type)
{
	NOTA_WARNING_NULL(value);
	NOTA_WARNING_NULL(rawvalue);

	if (value == NULL || rawvalue == NULL) {
		return;
	}

	switch (type) {

	case NOTA_STRING:
		memcpy(value, rawvalue, NOTA_MAX_SYMBOL_LENGTH - 2);
		value[NOTA_MAX_SYMBOL_LENGTH - 1] = '\0';

		NOTA_INFO("String loaded");
		break;

	default:
		memcpy(value, "Corrupted type of null type given.", 34);
		value[35] = '\0';

		NOTA_INFO("Unknown type");
		break;
	}
}

void nota_data_write(NotaData *data, NotaRawData *rawdata)
{
	NOTA_WARNING_NULL(data);
	NOTA_WARNING_NULL(rawdata);

	if (data == NULL || rawdata == NULL) {
		return;
	}

	memcpy(data->name, rawdata->name, NOTA_MAX_SYMBOL_LENGTH - 2);
	data->name[NOTA_MAX_SYMBOL_LENGTH - 1] = '\0';

	data->type = nota_data_type(rawdata->type);
	nota_data_value(data->value, rawdata->value, data->type);

	NOTA_INFO("Data overwritten successfully");
}

void nota_data_writes(NotaData *buffer, size_t max_size, NotaRawData *rawdata, size_t *centences)
{
	NOTA_WARNING_NULL(buffer);
	NOTA_WARNING_NULL(rawdata);
	NOTA_WARNING_NULL(centences);
	NOTA_WARNING_IF(*centences >= 0);
	NOTA_WARNING_IF(max_size <= *centences);

	if (buffer == NULL || rawdata == NULL || centences == NULL || *centences <= 0 || *centences >= max_size) {
		return;
	}

	for (size_t i = 0; i < *centences; i++) {
		nota_data_write(&buffer[i], &rawdata[i]);
	}

	NOTA_INFO("All data was overwritten successfully");
}
