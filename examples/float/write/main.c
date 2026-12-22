#include <stdio.h>

#include "nota.h"

int main(void)
{
	const char *path = "examples/float";

	Nota_t nota;

	nota_initialize(&nota, "math_constants");

	nota_add_float(&nota, "PI", 3.141592f);
	nota_add_float(&nota, "PHI", 1.618033f);

	nota_write(&nota, path);

	nota_relese(&nota);

	printf("Flie bulid see the results on `examples/float/math_constants.nota`\n");

	return 0;
}
