#include "nota_hash.h"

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
