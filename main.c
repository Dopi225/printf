#include <stdio.h>
#include <limits.h>
#include "ft_printf.h"

#define TEST(...) do { \
	int r1, r2; \
	printf("printf   : "); \
	r1 = printf(__VA_ARGS__); \
	printf("| ret=%d\n", r1); \
	printf("ft_printf: "); \
	r2 = ft_printf(__VA_ARGS__); \
	printf("| ret=%d  %s\n\n", r2, (r1 == r2) ? "OK" : "<-- DIFF RET"); \
} while (0)

int	main(void)
{
	int	i = 42;

	setvbuf(stdout, NULL, _IONBF, 0);
	TEST("Salut\n");
	TEST("%c", 'a');
	TEST("%c%c%c", 'a', 0, 'b');
	TEST("%s", "hello");
	TEST("%s", "");
	TEST("%s", NULL);
	TEST("%d", 0);
	TEST("%d", 42);
	TEST("%d", -42);
	TEST("%d", INT_MAX);
	TEST("%d", INT_MIN);
	TEST("%i", -7);
	TEST("%u", 0);
	TEST("%u", UINT_MAX);
	TEST("%u", -1);
	TEST("%x", 0);
	TEST("%x", 255);
	TEST("%X", 255);
	TEST("%x", UINT_MAX);
	TEST("%p", &i);
	TEST("%p", NULL);
	TEST("%p", (void *)-1);
	TEST("%%");
	TEST("100%%");
	TEST("%d %s %c %x", 42, "mix", 'z', 3054);
	TEST("%s %s", "un", "deux");
	TEST("fin avec %");
	return (0);
}
