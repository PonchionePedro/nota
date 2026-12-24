#ifndef NOTA_LOGS
#define NOTA_LOGS

#include <stdbool.h>
#include <stdio.h>

typedef enum {
	NOTA_LOG_INFO = 0,
	NOTA_LOG_WARNING = 1,
} NotaLogType;

/**
 * @brief Write the log in stderr.
 *
 * @param type Type of the log.
 * @param cond Thing that the log is informing.
 * @param func name of the function.
 * @param file name of the file.
 * @param line line of the call.
 */
void nota_log_write(NotaLogType type, const char *cond, const char *func, const char *file, int line);

/**
 * Turn on the log system.
 */
void nota_logs_on(void);

/**
 * Turn off the log system.
 */
void nota_logs_off(void);

/**
 * Return the value of the last warning.
 */
char *nota_logs_last_warning(void);

/**
 * Return the value of the last info.
 */
char *nota_logs_last_info(void);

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
#define NOTA_INFO(msg) (NOTA_LOG(NOTA_LOG_INFO, msg))

/**
 * @brief Warning log.
 *
 * @param cond Thing that the log is informing.
 */
#define NOTA_WARNING(cond) (NOTA_LOG(NOTA_LOG_WARNING, #cond))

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

#endif /* NOTA_LOGS */
