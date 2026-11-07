*This project has been created as part of the 42 curriculum by boadopo.*

# Sommaire

- [1. Introduction](#1-introduction)
- [2. Description](#2-description)
- [3. Instructions](#3-instructions)
- [4. Algorithm and data structure](#4-algorithm-and-data-structure)
- [5. Resources](#5-resources)

# 1. Introduction

A school project designed to help learn and properly understand variadic functions (`<stdarg.h>`), formatted output, recursion, header files, Makefiles, and more.
This project is implemented in the C programming language.

# 2. Description

ft_printf is a 42 curriculum project. The goal is to recode the `printf` function of the C standard library and to gather it in a static library (`libftprintf.a`) that can be reused in all future 42 projects.

Prototype:

```c
int	ft_printf(const char *format, ...);
```

The function returns the number of characters written, or `-1` if a call to `write` fails, like the original `printf`. As required by the subject, the buffer management of the original `printf` is **not** implemented: everything is written directly with `write`.

#### Handled conversions

| Conversion | Description |
|---|---|
| `%c` | Prints a single character |
| `%s` | Prints a string (`(null)` if the pointer is `NULL`) |
| `%p` | Prints a `void *` pointer in hexadecimal (`0x...`, `(nil)` if `NULL`) |
| `%d` | Prints a decimal (base 10) number |
| `%i` | Prints an integer in base 10 |
| `%u` | Prints an unsigned decimal (base 10) number |
| `%x` | Prints a number in hexadecimal (base 16) lowercase |
| `%X` | Prints a number in hexadecimal (base 16) uppercase |
| `%%` | Prints a percent sign |

#### Files

| File | Content |
|---|---|
| `ft_printf.h` | Prototypes and base macros |
| `ft_printf.c` | `ft_printf`, `ft_conversion`, `ft_converter` |
| `ft_printf_utils.c` | `ft_putchar`, `ft_putstr`, `ft_putnbr`, `ft_putnbr_base`, `ft_putptr` |
| `Makefile` | Builds `libftprintf.a` |

# 3. Instructions

## Requirements

The code follows the 42 Norm and is compiled with `-Wall -Wextra -Werror`.

## Compilation

```bash
make          # builds libftprintf.a
make clean    # removes object files
make fclean   # removes object files and libftprintf.a
make re       # fclean + all
```

## Usage

Include the header in your source file:

```c
#include "ft_printf.h"
```

Then compile your program and link it with the library:

```bash
cc -Wall -Wextra -Werror main.c -L. -lftprintf -I. -o my_program
```

Example:

```c
#include "ft_printf.h"

int	main(void)
{
	int	n;

	n = ft_printf("Hello %s, you are %d years old\n", "Max", 25);
	ft_printf("%d characters written\n", n);
	return (0);
}
```

# 4. Algorithm and data structure

#### Reading the format

`ft_printf` reads the `format` string once, character by character.
- A normal character is written directly with `write`.
- A `%` followed by a valid conversion character (checked by `ft_converter`) calls `ft_conversion`, then the index skips the conversion character.

#### Dispatch

`ft_conversion` receives the conversion character and a pointer to the `va_list`. It reads the next argument with `va_arg` using the type that matches the conversion, then calls the right printing function:

| Conversion | Type read with `va_arg` | Function |
|---|---|---|
| `c` | `int` (type promotion) | `ft_putchar` |
| `s` | `char *` | `ft_putstr` |
| `p` | `void *` | `ft_putptr` |
| `d`, `i` | `int` | `ft_putnbr` |
| `u` | `unsigned int` | `ft_putnbr_base` (base 10) |
| `x`, `X` | `unsigned int` | `ft_putnbr_base` (base 16) |
| `%` | none | `write` |

#### Return value

Every printing function returns the number of characters it wrote. `ft_printf` sums them in a counter, which is its return value. If a `write` returns `-1`, the error is propagated up to `ft_printf`, which returns `-1`.

#### Technical choices

- **One generic function for numbers**: `ft_putnbr_base` is recursive and takes an `unsigned long` and a base given as a string. It is used for `%u`, `%x`, `%X`, `%p` and for the digits of `%d` / `%i`, which avoids duplicating code.
- **`INT_MIN`**: `ft_putnbr` converts the value to `long` before negating it, because `-INT_MIN` does not fit in an `int`.
- **`va_list` passed by pointer**: the standard makes the value of a `va_list` indeterminate after another function used `va_arg` on it.
- **No dynamic allocation**: no `malloc`, so no memory leak is possible.
- **No buffer**: direct calls to `write`, as required by the subject.

# 5. Resources

## References

- man pages: `man 3 stdarg`, `man 3 printf`, `man 2 write`.
- The 42 Norm: coding style rules checked by norminette.
- The 42 subject for ft_printf.

## Tests

- francinette and printfTester (Tripouille).
- A small `main` comparing the output and the return value with the real `printf`.
- Compilation with `-fsanitize=address,undefined`.

## Use of AI

AI was used as a learning and review tool: to understand variadic functions (`va_start`, `va_arg`, `va_copy`, `va_end`, type promotion of `char` to `int`), to review my code and find bugs (return values, Norm issues, `write` errors), to generate a test `main` comparing `ft_printf` with the real `printf`, and to help write this README. I reviewed, tested and can explain every function of the project.
