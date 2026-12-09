#include "main.h"

/**
 * _printf - Prints output according to a format
 * @format: Format string
 *
 * Return: Number of characters printed or -1 on failure
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i = 0, count = 0, result;

	if (format == NULL)
		return (-1);

	va_start(args, format);

	while (format[i] != '\0')
	{
		if (format[i] == '%')
		{
			i++;
			if (format[i] == '\0')
			{
				va_end(args);
				return (-1);
			}
			result = print_specifier(format[i], &args);
		}
		else
			result = _putchar(format[i]);

		if (result == -1)
		{
			va_end(args);
			return (-1);
		}
		count += result;
		i++;
	}

	va_end(args);
	return (count);
}
