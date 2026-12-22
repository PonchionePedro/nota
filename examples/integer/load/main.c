#include <stddef.h>
#include <stdio.h>

#include "nota.h"

int main(void)
{
	const char *path = "examples/integer";

	Nota_t nota;

	nota_initialize(&nota, "data");

	nota_load(&nota, path);

	NotaValue *cicada = nota_value(&nota, "cicada");
	if (cicada == NULL) {
		return 1;
	}

	printf("cicada: %d\n", cicada->Integer);

	nota_relese(&nota);

	return 0;
}
