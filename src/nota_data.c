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

NotaData *nota_data_alloc(NotaRawData *rawdata, size_t *centences)
{
	NOTA_WARNING_NULL(rawdata);
	NOTA_WARNING_NULL(centences);
	NOTA_WARNING_IF(*centences >= 0);

	if (rawdata == NULL || centences == NULL || *centences <= 0) {
		return NULL;
	}

	NotaData *data = calloc(*centences, sizeof(NotaData));

	NOTA_WARNING_NULL(data);

	if (data == NULL) {
		return NULL;
	}

	NOTA_INFO("Data allocated succssesfully");

	for (size_t i = 0; i < *centences; i++) {

		memcpy(data[i].name, rawdata[i].name, NOTA_MAX_SYMBOL_LENGTH - 2);
		data[i].name[NOTA_MAX_SYMBOL_LENGTH - 1] = '\0';

		data[i].type = (NotaType)nota_data_type(rawdata[i].type);
		nota_data_value(data[i].value, rawdata[i].value, data[i].type);
	}

	return data;
}

void nota_data_free(NotaData **buffer)
{
	NOTA_WARNING_NULL(buffer);
	NOTA_WARNING_NULL(*buffer);

	if (buffer == NULL || *buffer == NULL) {
		return;
	}

	NOTA_INFO("Data freed succssesfully");

	free(*buffer);
	*buffer = NULL;
}

void nota_data_write(NotaData *buffer, size_t max_size, NotaRawData *rawdata, size_t *centences)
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

		memcpy(buffer[i].name, rawdata[i].name, NOTA_MAX_SYMBOL_LENGTH - 2);
		buffer[i].name[NOTA_MAX_SYMBOL_LENGTH - 1] = '\0';

		buffer[i].type = (NotaType)nota_data_type(rawdata[i].type);
		nota_data_value(buffer[i].value, rawdata[i].value, buffer[i].type);
	}

	NOTA_INFO("Data was overwritten successfully");
}
