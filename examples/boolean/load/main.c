#include <stddef.h>
#include <stdio.h>

#include "nota.h"

int main(void)
{
	const char *path = "examples/boolean";

	Nota_t nota;

	nota_initialize(&nota, "flags");

	nota_load(&nota, path);

	NotaValue *message = nota_value(&nota, "alive");
	if (message == NULL) {
		return 1;
	}

	printf("alive: %s\n", message->Boolean ? "true" : "false");

	nota_relese(&nota);

	return 0;
}
