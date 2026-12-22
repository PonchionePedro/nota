#include <stddef.h>
#include <stdio.h>

#include "nota.h"

int main(void)
{
	const char *path = "examples/float";

	Nota_t nota;

	nota_initialize(&nota, "math_constants");

	nota_load(&nota, path);

	NotaValue *phi = nota_value(&nota, "PHI");
	if (phi == NULL) {
		return 1;
	}

	printf("phi: %f\n", phi->Float);

	nota_relese(&nota);

	return 0;
}
