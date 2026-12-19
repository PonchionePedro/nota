#include <stdio.h>

#include "nota.h"

int main(void)
{
	const char *path = "examples/boolean";

	Nota_t nota;

	nota_initialize(&nota, "flags");

	nota_add_boolean(&nota, "alive", false);
	nota_add_boolean(&nota, "is_on_floor", true);

	nota_write(&nota, path);

	nota_relese(&nota);

	printf("Flie bulid see the results on `examples/boolean/flags.nota`\n");

	return 0;
}
