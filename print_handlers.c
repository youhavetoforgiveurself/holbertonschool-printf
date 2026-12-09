#include "main.h"

/**
 * print_string - Prints a string
 * @s: String to print
 *
 * Return: Number of characters printed
 */
int print_string(char *s)
{
	int i = 0;

	if (s == NULL)
		s = "(null)";

	while (s[i] != '\0')
	{
		if (_putchar(s[i]) == -1)
			return (-1);
		i++;
	}

	return (i);
}

/**
 * print_specifier - Handles conversion specifiers
 * @specifier: Conversion character
 * @args: Pointer to argument list
 *
 * Return: Number of characters printed
 */
int print_specifier(char specifier, va_list *args)
{
	if (specifier == 'c')
		return (_putchar(va_arg(*args, int)));

	if (specifier == 's')
		return (print_string(va_arg(*args, char *)));

	if (specifier == 'd' || specifier == 'i')
		return (print_integer(va_arg(*args, int)));

	if (specifier == '%')
		return (_putchar('%'));

	if (_putchar('%') == -1)
		return (-1);

	if (_putchar(specifier) == -1)
		return (-1);

	return (2);
}
