#ifndef NOTA_CONSTANT
#define NOTA_CONSTANT

/**
 * @brief Current vertion of the nota librery.
 */
#define NOTA_VERTION "1.0.0"
#define NOTA_FORMAT_VERTION_LENGTH 6

/**
 * @brief The tag that appears in the heder of the file.
 */
#define NOTA_FORMAT_LIBNAME "nota"
#define NOTA_FORMAT_LIBNAME_LENGTH 5

/**
 * @brief Max length the name of a nota file.
 */
#define NOTA_MAX_ARCHIVE_NAME_LENGTH 255

/**
 * @brief Max length of a symbol.
 *
 * @note A Symbol refers to a neme or a value.
 */
#define NOTA_MAX_SYMBOL_LENGTH 128

/**
 * @brief Max length of a type.
 */
#define NOTA_MAX_TYPE_LENGTH 9

/**
 * @brief Max number of cententences of a nuta file.
 */
#define NOTA_MAX_CENTENCES 64

/**
 * @brief Max Length of a nota centence.
 */
#define NOTA_MAX_CENTENCE_LENGTH (NOTA_MAX_SYMBOL_LENGTH + NOTA_MAX_TYPE_LENGTH + NOTA_MAX_SYMBOL_LENGTH + 10)

/**
 * @brief Max Length of the body of the file.
 */
#define NOTA_BODY_LENGTH (NOTA_MAX_CENTENCE_LENGTH * NOTA_MAX_CENTENCES)

/**
 * @brief Length of the format of the heder and separators.
 */
#define NOTA_FORMAT_SPACE 65

/**
 * @brief A stetic seprartor.
 */
#define NOTA_FORMAT_SEPARATOR "================================================================\n"

/**
 * @brief Length of the path buffer in a load/write function.
 */
#define NOTA_PATH_BUFFER_LENGTH 1024

/**
 * @brief Length of the extention of the file.
 */
#define NOTA_EXTENTION_LENGTH (NOTA_FORMAT_LIBNAME_LENGTH + 1)

/**
 * @brief Length of the path extention of the file.
 */
#define NOTA_MAX_PATH_LENGTH (NOTA_PATH_BUFFER_LENGTH - NOTA_MAX_ARCHIVE_NAME_LENGTH - NOTA_FORMAT_LIBNAME_LENGTH)

/**
 * @brief Size of the log buffer.
 *
 * @note Every type of log has its own buffer.
 */
#define NOTA_LOG_BUFFER_SIZE 255

#endif /* NOTA_CONSTANT */
