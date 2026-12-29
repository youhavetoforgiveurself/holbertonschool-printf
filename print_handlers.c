#include "main.h"

/**
 * print_char - prints a character
 * @args: argument list
 *
 * Return: 1 on success, -1 on failure
 */
int print_char(va_list *args)
{
	return (_putchar(va_arg(*args, int)));
}

/**
 * print_string - prints a string
 * @args: argument list
 *
 * Return: number of characters printed, or -1 on failure
 */
int print_string(va_list *args)
{
	char *s = va_arg(*args, char *);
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
 * print_percent - prints a percent sign
 * @args: unused argument list
 *
 * Return: 1 on success, -1 on failure
 */
int print_percent(va_list *args)
{
	(void)args;
	return (_putchar('%'));
}

/**
 * print_number - prints an integer
 * @args: argument list
 *
 * Return: number of characters printed, or -1 on failure
 */
int print_number(va_list *args)
{
	return (print_integer(va_arg(*args, int)));
}

/**
 * print_specifier - finds and calls the right function
 * @specifier: format character
 * @args: argument list
 *
 * Return: number of characters printed, or -1 on failure
 */
int print_specifier(char specifier, va_list *args)
{
	const specifier_t handlers[] = {
		{'c', print_char},
		{'s', print_string},
		{'%', print_percent},
		{'d', print_number},
		{'i', print_number},
		{'\0', NULL}
	};
	int i = 0;

	while (handlers[i].specifier != '\0')
	{
		if (handlers[i].specifier == specifier)
			return (handlers[i].handler(args));
		i++;
	}

	if (_putchar('%') == -1)
		return (-1);
	if (_putchar(specifier) == -1)
		return (-1);

	return (2);
}
