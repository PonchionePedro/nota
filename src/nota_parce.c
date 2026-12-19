#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include <stdio.h>

#include "constants.h"
#include "nota_data.h"
#include "nota_hash.h"
#include "nota_log.h"
#include "nota_types.h"

size_t nota_count_centences(const char *file)
{
	NOTA_WARNING_NULL(file);

	if (file == NULL) {
		return 0;
	}

	size_t count = 0;

	for (char *c = (char *)file; *c != '\0'; c++) {

		if (*c == '*') {
			count++;
		}
	}

	return count;
}

bool nota_parce_centence(const char *centence, NotaRawData *buffer, size_t *seek)
{
	NOTA_WARNING_NULL(centence);
	NOTA_WARNING_NULL(buffer);
	NOTA_WARNING_NULL(seek);

	if (centence == NULL || buffer == NULL || seek == NULL) {
		return false;
	}

	char *cursor = NULL;
	bool read = false;
	bool string_read = false;
	size_t length = 0;

	for (char *c = (char *)centence; *c != '\0'; c++) {

		(*seek)++;

		if (*c == '*') {
			cursor = c + 2;
			read = true;
			continue;
		}

		if (!read) {
			continue;
		}

		if (*c == '(') {

			if (length > NOTA_MAX_SYMBOL_LENGTH) {
				return false;
			}

			memcpy(buffer->name, cursor, length - 2);
			buffer->name[length - 2] = '\0';

			cursor = c + 1;
			length = 0;

			continue;
		}

		if (*c == ')') {

			if (length > NOTA_MAX_TYPE_LENGTH) {
				return false;
			}

			memcpy(buffer->type, cursor, length);
			buffer->type[length + 1] = '\0';

			c += 2;
			cursor = c;
			length = 0;
		}

		if (*c == '\"') {

			if (!string_read) {
				cursor++;
			}

			length--;
			string_read = !string_read;
		}

		if (*c == '\n') {

			if (length > NOTA_MAX_SYMBOL_LENGTH) {
				return false;
			}

			memcpy(buffer->value, cursor, length);
			buffer->value[length + 1] = '\0';

			length = 0;
			read = false;

			NOTA_INFO("Centence parced succssesfully");

			return true;
		}

		length++;
	}

	return false;
}

void nota_parce_file(Nota_t *nota, const char *file)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(file);

	if (nota == NULL || file == NULL) {
		return;
	}

	bool next = false;
	size_t seek = 0;

	nota->_data_count = nota_count_centences(file);
	NOTA_WARNING_IF(nota->_data_count >= 0);

	if (nota->_data_count <= 0) {
		return;
	}

	NotaRawData temporal_raw_data = { 0 };

	for (size_t i = 0; i < nota->_data_count; i++) {

		next = nota_parce_centence((file + seek), &temporal_raw_data, &seek);

		bool duplicate = nota_name_duplicate(nota, temporal_raw_data.name);

		if (duplicate) {
			NOTA_INFO("Name duplicate, cant parce the data");
			return;
		}

		nota_data_write(&nota->_data[i], &temporal_raw_data);
		nota_hash_set(nota, nota->_data[i].name, i);

		if (!next) {
			break;
		}
	}
	NOTA_INFO("End of parsing");

	return;
}
