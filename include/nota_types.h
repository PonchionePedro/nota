#ifndef NOTA_TYPES
#define NOTA_TYPES

#include <stdbool.h>
#include <stddef.h>

#include "constants.h"

/**
 * @brief Buffer that strore the type string representation.
 */
typedef char NotaRawType[NOTA_MAX_TYPE_LENGTH];

/**
 * @brief Buffer to store the user symbols.
 */
typedef char NotaRawSymbol[NOTA_MAX_SYMBOL_LENGTH];

/**
 * @brief Struct that reprecents the pure text of a centence.
 */
typedef struct NotaRawData NotaRawData;

struct NotaRawData {
	NotaRawSymbol name;
	NotaRawType type;
	NotaRawSymbol value;
};

/**
 * @brief Types of data allowed.
 */
typedef enum {
	NOTA_STRING = 0,
	NOTA_BOOL,
	NOTA_INTEGER,
	NOTA_FLOAT,
	NOTA_NULL = -1,
} NotaType;

/**
 * @brief Buffer to hold the name value.
 */
typedef char NotaName[NOTA_MAX_SYMBOL_LENGTH];

/**
 * @brief Buffer to holds the value.
 *
 * @note This may change in the future to suport more types.
 */
typedef union NotaValue NotaValue;

union NotaValue {
	char String[NOTA_MAX_SYMBOL_LENGTH];
	bool Boolean;
	int Integer;
	float Float;
};

/**
 * @brief Struct that reprecents the name-value pair of a centene and his type.
 */
typedef struct NotaData NotaData;

struct NotaData {
	NotaName name;
	NotaType type;
	NotaValue value;
};

/**
 * @brief Buffer to hold a nota file.
 */
union NotaFileBuffer {
	struct {
		char top_separator[NOTA_FORMAT_SPACE]; // A stetic separator above the heder.
		char heder[NOTA_FORMAT_SPACE]; // File name & nota vertion.
		char middle_separator[NOTA_FORMAT_SPACE]; // A stetic separator under the heder.
		char jump; // Maxwell jump!
		char body[NOTA_BODY_LENGTH + NOTA_FORMAT_SPACE]; // Body of the file & the final separator.
	} named; // Named space for all the parts of the file.

	char buffer[NOTA_FORMAT_SPACE * 4 + NOTA_BODY_LENGTH + 1]; // The hole file.
};

/**
 * @brief Helper pair of data.
 */
struct NotaHashValue {
	size_t index;
	bool used;
};

/**
 * @brief User interface to using nota.
 */
typedef struct Nota Nota_t;

struct Nota {
	char name[NOTA_MAX_ARCHIVE_NAME_LENGTH]; // Name of the file
	NotaData _data[NOTA_MAX_CENTENCES]; // Centences translated.
	size_t _data_count; // Count of centences.
	union NotaFileBuffer file; // Buffer to hold the file.
	struct NotaHashValue hash_table[NOTA_MAX_CENTENCES]; // hash table of the NotaData values.
};

#endif /* NOTA_TYPES */
