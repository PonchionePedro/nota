#include <stdio.h>

#include "nota.h"

int main(void)
{
	const char *path = "examples/integer";

	Nota_t nota;

	nota_initialize(&nota, "data");

	nota_add_integer(&nota, "cicada", 3301);

	nota_write(&nota, path);

	nota_relese(&nota);

	printf("Flie bulid see the results on `examples/integer/data.nota`\n");

	return 0;
}
