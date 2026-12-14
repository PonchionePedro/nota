#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "constants.h"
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

// Raw Data

NotaRawData *nota_raw_data_alloc(const char *file, size_t *centences)
{
	NOTA_WARNING_NULL(file);
	NOTA_WARNING_NULL(centences);

	if (file == NULL || centences == NULL) {
		return NULL;
	}

	bool next = false;
	size_t seek = 0;

	*centences = nota_count_centences(file);
	NOTA_WARNING_IF(*centences >= 0);

	if (*centences <= 0) {
		return NULL;
	}

	NotaRawData *buffer = calloc(*centences, sizeof(NotaRawData));

	NOTA_WARNING_NULL(buffer);

	if (buffer == NULL) {
		return NULL;
	}

	NOTA_INFO("RawData allocated succssesfully");

	for (size_t i = 0; i < *centences; i++) {

		next = nota_parce_centence((file + seek), &buffer[i], &seek);

		if (!next) {
			break;
		}
	}
	NOTA_INFO("End of parsing");

	return buffer;
}

void nota_raw_data_free(NotaRawData **buffer)
{
	NOTA_WARNING_NULL(buffer);
	NOTA_WARNING_NULL(*buffer);

	if (buffer == NULL || *buffer == NULL) {
		return;
	}

	NOTA_INFO("RawData freed succssesfully");

	free(*buffer);
	*buffer = NULL;
}
