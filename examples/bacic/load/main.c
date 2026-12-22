#include <stddef.h>
#include <stdio.h>

#include "nota.h"

int main(void)
{
	const char *path = "examples/bacic";

	Nota_t nota;

	nota_initialize(&nota, "hello_world");

	nota_load(&nota, path);

	NotaValue *message = nota_value(&nota, "message");
	if (message == NULL) {
		return 1;
	}

	printf("message: %s\n", message->String);

	nota_relese(&nota);

	return 0;
}
