#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "nota_log.h"
#include "nota_raw_file.h"

size_t nota_raw_file_length(FILE *rawfile)
{
	NOTA_WARNING_NULL(rawfile);

	if (rawfile == NULL) {
		return 0;
	}

	fseek(rawfile, 0, SEEK_END);

	long size = ftell(rawfile);
	NOTA_WARNING_IF(size > 0);

	if (size < 0) {
		return 0;
	}

	rewind(rawfile);

	return (size_t)size;
}

char *nota_raw_file_read_alloc(const char *path, size_t *size)
{
	NOTA_WARNING_NULL(path);
	NOTA_WARNING_NULL(size);

	if (path == NULL || size == NULL) {
		return NULL;
	}

	*size = 0;

	FILE *rawfile = fopen(path, "rb");
	NOTA_WARNING_NULL(rawfile);

	if (rawfile == NULL) {
		return NULL;
	}

	*size = nota_raw_file_length(rawfile);
	char *buffer = malloc(*size + (size_t)1);
	NOTA_WARNING_NULL(buffer);

	if (buffer == NULL) {
		return NULL;
	}
	NOTA_INFO("RawFile alloacted succssesfully");

	size_t length = fread(buffer, 1, *size, rawfile);
	buffer[length] = '\0';

	fclose(rawfile);
	rawfile = NULL;

	return buffer;
}

void nota_raw_file_read_free(char **buffer)
{
	NOTA_WARNING_NULL(buffer);
	NOTA_WARNING_NULL(*buffer);

	if (buffer == NULL || *buffer == NULL) {
		return;
	}

	NOTA_INFO("RawFile freed succssesfully");

	free(*buffer);
	*buffer = NULL;
}

void nota_raw_file_write(const char *path, const char *data, size_t size)
{
	NOTA_WARNING_NULL(path);
	NOTA_WARNING_NULL(data);

	if (path == NULL || data == NULL) {
		return;
	}

	FILE *rawfile = fopen(path, "wb");
	NOTA_WARNING_NULL(rawfile);

	if (rawfile == NULL) {
		return;
	}

	fwrite(data, 1, size, rawfile);

	fclose(rawfile);
}
