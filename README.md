# printf

A custom implementation of the printf function in C that prints
formatted output to standard output and returns the number of
characters printed.

## Prototype

```c
int _printf(const char *format, ...);
```

## Supported specifiers

| Specifier | Description |
|-----------|-------------|
| `%c` | character |
| `%s` | string |
| `%%` | percent sign |
| `%d` | signed decimal integer |
| `%i` | signed decimal integer |

## Requirements

- Ubuntu 20.04 LTS
- GCC with the GNU89 standard
- Betty coding style
- no global variables
- maximum of 5 functions per file
- authorized functions and macros: `write`, `malloc`, `free`,
  `va_start`, `va_end`, `va_copy` and `va_arg`

## Compilation

Include `main.h` in a test file saved as `/tmp/main.c`, then run:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format -I. *.c /tmp/main.c -o /tmp/printf_test
```

## Usage

```c
#include "main.h"

int main(void)
{
	_printf("Hello %s!\n", "world");
	_printf("Character: %c\n", 'A');
	_printf("Number: %d\n", -42);
	_printf("Progress: 100%%\n");

	return (0);
}
```

Run:

```bash
/tmp/printf_test
```

Output:

```text
Hello world!
Character: A
Number: -42
Progress: 100%
```

The function returns the number of characters printed, or -1
on detected failure.

## Files

| File | Description |
|------|-------------|
| `main.h` | prototypes and specifier structure |
| `_printf.c` | format string parsing |
| `_putchar.c` | character output |
| `print_handlers.c` | conversion handlers and dispatcher |
| `print_integer.c` | integer printing |
| `POST.md` | individual code review |

## Testing

Test cases include mixed specifiers, empty strings, NULL arguments,
negative numbers, INT_MIN, INT_MAX and return values.

Check coding style with:

```bash
betty *.c *.h
```

Keep test files and compiled programs outside the repository.

## Limitations

Flags, field width, precision, length modifiers and output buffering
are not implemented.
