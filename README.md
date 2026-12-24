# Nota
**Nota** is a minimal, easy-to-use text format system made to help other programmers with file handling and data saving.

## Basic Format
This is a basic **Nota** file that holds the value `"Hello World!"` under the key `"message"`.

```text
================================================================
                    nota hello_world v 1.0.0
================================================================

* message (String)
"Hello World!"

================================================================

```

For more info on how to use these files, check out [examples](examples).

## Bulid & Usage
- Copy & paste the **nota** folder into your proyect (for example, under `libs/nota/`) and compile `nota.c` whit your source files.

```sh
clang -std=c99 main.c libs/nota/src/nota.c -Ilibs/nota/include -O2 -o app
```

- To compile an example directly from the nota folder you can use.

```sh
clang -std=c99 examples/bacic/load/main.c src/nota.c -Iinclude -O3 -o example_load   
```

- You can disable logs whit the `nota_logs_off` function in the `nota_log.h` file.

```c
#include <stdio.h>

#include "nota.h"
#include "nota_log.h"

int main(void)
{
	const char *path = "examples/bacic";

	Nota_t nota;

	nota_logs_off(); // disable the logs.

	nota_initialize(&nota, "hello_world");

	nota_add_string(&nota, "message", "Hello World!");

	nota_write(&nota, path);

	nota_relese(&nota);

	printf("Flie bulid see the results on `examples/bacic/hello_world.nota`\n");

	return 0;
}
```

Also this heder file has many other founctions related to the log system like `nota_logs_on`, `nota_logs_last_warning` or `nota_logs_last_info`

## License
Nota is licensed under the [MIT License](LICENSE).
