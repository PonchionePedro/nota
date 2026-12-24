#include <stdbool.h>
#include <stdio.h>

#include "constants.h"
#include "nota_log.h"

static bool logs = true;
static char info_buffer[NOTA_LOG_BUFFER_SIZE];
static char warning_buffer[NOTA_LOG_BUFFER_SIZE];

void nota_log_write(NotaLogType type, const char *cond, const char *func, const char *file, int line)
{
	if (!logs) {
		return;
	}

	char *type_literal;
	char *buffer;

	if (type) {
		buffer = (char *)warning_buffer;
		type_literal = "WARNING";
	} else {
		buffer = (char *)info_buffer;
		type_literal = "INFO";
	}

	snprintf(buffer, NOTA_LOG_BUFFER_SIZE, "* %s: %s. Function %s, file %s, line %d.\n", type_literal, cond, func,
		file, line);

	fputs(buffer, stderr);
}

void nota_logs_on(void)
{
	logs = true;
}

void nota_logs_off(void)
{
	logs = false;
}

char *nota_logs_last_warning(void)
{
	return (char *)warning_buffer;
}

char *nota_logs_last_info(void)
{
	return (char *)info_buffer;
}
