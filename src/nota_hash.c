#include <stdbool.h>
#include <string.h>

#include <stdio.h>

#include "constants.h"
#include "nota_hash.h"
#include "nota_log.h"
#include "nota_types.h"

uint32_t fnv_32a_str(const char *string, uint32_t hash_value)
{
	const unsigned char *u_string = (const unsigned char *)string;

	while (*u_string) {
		hash_value ^= (uint32_t)*u_string++;
		hash_value *= (uint32_t)0x01000193u;
	}

	return hash_value;
}

uint32_t nota_hash(const char *key)
{
	return fnv_32a_str(key, FNV1_32_INIT);
}

bool nota_name_compare(const NotaName a, const NotaName b, size_t n)
{
	NOTA_WARNING_NULL(a);
	NOTA_WARNING_NULL(b);

	if (a == NULL || b == NULL) {
		return false;
	}

	bool equal = false;

	for (size_t i = 0; i < n; i++) {

		char c_a = a[i];
		char c_b = b[i];

		if (c_a == '\0' || c_b == '\0') {
			break;
		}

		equal = c_a == c_b;
	}

	return equal;
}

bool nota_name_duplicate(Nota_t *nota, const char *name)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(name);

	if (nota == NULL || name == NULL) {
		return false;
	}

	NotaName name_buffer = { 0 };
	size_t name_length = strnlen(name, NOTA_MAX_SYMBOL_LENGTH);

	memcpy(name_buffer, name, name_length);
	name_buffer[NOTA_MAX_SYMBOL_LENGTH - 1] = '\0';

	for (size_t i = 0; i < nota->_data_count; i++) {

		if (nota_name_compare(nota->_data[i].name, name_buffer, NOTA_MAX_SYMBOL_LENGTH)) {
			return true;
		}
	}

	return false;
}

void nota_hash_set(Nota_t *nota, const char *key, size_t value_index)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(key);

	if (nota == NULL || key == NULL) {
		return;
	}

	uint32_t hash = nota_hash(key);
	size_t index = hash % NOTA_MAX_CENTENCES;

	while (nota->hash_table[index].used) {

		index++;

		if (index >= NOTA_MAX_CENTENCES) {
			return;
		}
	}

	nota->hash_table[index].index = value_index;
	nota->hash_table[index].used = true;

	NOTA_INFO("Hash index seted successfully");
}

bool nota_hash_get(const Nota_t *nota, const char *key, size_t *index)
{
	NOTA_WARNING_NULL(nota);
	NOTA_WARNING_NULL(key);

	if (nota == NULL || key == NULL) {
		return 0;
	}

	uint32_t hash = nota_hash(key);
	size_t index_hash = hash % NOTA_MAX_CENTENCES;

	NotaName name = { 0 };
	memcpy(name, key, strnlen(key, NOTA_MAX_SYMBOL_LENGTH));

	if (!nota->hash_table[index_hash].used) {
		*index = 0;
		return false;
	}

	while (!nota_name_compare(nota->_data[nota->hash_table[index_hash].index].name, name, NOTA_MAX_SYMBOL_LENGTH)) {

		index_hash++;

		if (index_hash >= NOTA_MAX_CENTENCES) {
			*index = 0;
			return false;
		}
	}

	NOTA_INFO("Hash index got successfully");

	*index = nota->hash_table[index_hash].index;
	return true;
}
