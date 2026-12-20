# Nota
**Nota** is a minimal, easy-to-use text format system made to help other programmers with file handling and data saving.

## Basic Format
This is a basic **Nota** file that holds the value `"Hello World!"` under the key `"message"`.

```text
================================================================
                    nota hello_world v 0.4.1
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

- Also you can disable logs whit the `-DNOTA_DISABLE_LOGS` flag.

```sh
clang -std=c99 examples/bacic/write/main.c src/nota.c -Iinclude -DNOTA_DISABLE_LOGS -O3 -o example_write
```

## Extra Details
- For now, **Nota** is just a small project, so you can compile it from the source code as a library.
- The documentation will grow soon, so feel free to leave comments! *(For now, you can rely on the code comments).*

## License
Nota is licensed under the [MIT License](LICENSE).
