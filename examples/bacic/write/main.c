#include <stdio.h>

#include "nota.h"

int main(void)
{
	const char *path = "examples/bacic";

	Nota_t nota;

	nota_initialize(&nota, "hello_world");

	nota_add_string(&nota, "message", "Hello World!");

	nota_write(&nota, path);

	nota_relese(&nota);

	printf("Flie bulid see the results on `examples/bacic/hello_world.nota`\n");

	return 0;
}
