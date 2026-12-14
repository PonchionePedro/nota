#ifndef NOTA_LOGS
#define NOTA_LOGS

#include <stdbool.h>
#include <stdio.h>

/**
 * @brief Format helperto write an error in the corresponding output.
 *
 * @param type Type of the log.
 * @param cond Thing that the log is informing.
 * @param func name of the function.
 * @param file name of the file.
 * @param line line of the call.
 */
static inline void nota_log_write(const char *type, const char *cond, const char *func, const char *file, int line)
{
	fprintf(stderr, "* %s: %s. Function %s, file %s, line %d.\n", type, cond, func, file, line);
}

#ifdef NOTA_DISABLE_LOGS
	#define NOTA_LOG(type, msg) ((void)0)
	#define NOTA_INFO(msg) ((void)0)
	#define NOTA_WARNING(cond) ((void)0)
	#define NOTA_WARNING_IF(cond) ((void)0)
	#define NOTA_WARNING_NULL(pointer) ((void)0)
#else

	/**
	 * @brief Base log for all the logs.
	 *
	 * @param type String the type of the log.
	 * @param msg Thing that the log is informing.
	 */
	#define NOTA_LOG(type, msg) nota_log_write((type), (msg), __func__, __FILE__, __LINE__)

	/**
	 * @brief Information log.
	 *
	 * @param msg String whit a message.
	 */
	#define NOTA_INFO(msg) (NOTA_LOG("INFO", msg))

	/**
	 * @brief Warning log.
	 *
	 * @param cond Thing that the log is informing.
	 */
	#define NOTA_WARNING(cond) (NOTA_LOG("WARNING", #cond))

	/**
	 * @brief Warn if the condition is false.
	 *
	 * @param cond Condition to evaluate must be a boolean.
	 */
	#define NOTA_WARNING_IF(cond) (((bool)cond) ? ((void)(0)) : NOTA_WARNING(cond))

	/**
	 * @brief Warn if the condition is null.
	 *
	 * @param pointer Pointer to evaluate.
	 */
	#define NOTA_WARNING_NULL(pointer) (((void *)pointer) != NULL ? ((void)(0)) : NOTA_WARNING(pointer == NULL))

#endif /* NOTA_DISABLE_LOGS */

#endif /* NOTA_LOGS */
