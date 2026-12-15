#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "constants.h"
#include "nota_data.h"
#include "nota_log.h"
#include "nota_types.h"

// Centences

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
			buffer->name[length - 1] = '\0';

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

void nota_parce_file(NotaData *buffer, size_t max_size, const char *file, size_t *centences)
{
	NOTA_WARNING_NULL(buffer);
	NOTA_WARNING_NULL(file);
	NOTA_WARNING_NULL(centences);
	NOTA_WARNING_IF(*centences >= 0);
	NOTA_WARNING_IF(*centences <= max_size);

	if (buffer == NULL || file == NULL || centences == NULL || *centences < 0 || *centences >= max_size) {
		return;
	}

	bool next = false;
	size_t seek = 0;

	*centences = nota_count_centences(file);
	NOTA_WARNING_IF(*centences >= 0);

	if (*centences <= 0) {
		return;
	}

	NotaRawData temporal_raw_data = { 0 };

	for (size_t i = 0; i < *centences; i++) {

		next = nota_parce_centence((file + seek), &temporal_raw_data, &seek);

		nota_data_write(&buffer[i], &temporal_raw_data);

		if (!next) {
			break;
		}
	}
	NOTA_INFO("End of parsing");

	return;
}
