#include "main.h"

/**
 * print_unsigned - Prints an unsigned integer
 * @n: Number to print
 *
 * Return: Number of characters printed
 */
int print_unsigned(unsigned int n)
{
	int count = 0, result;

	if (n / 10)
	{
		result = print_unsigned(n / 10);
		if (result == -1)
			return (-1);
		count += result;
	}

	if (_putchar((n % 10) + '0') == -1)
		return (-1);

	return (count + 1);
}

/**
 * print_integer - Prints a signed integer
 * @n: Number to print
 *
 * Return: Number of characters printed
 */
int print_integer(int n)
{
	unsigned int num;
	int count = 0, result;

	if (n < 0)
	{
		if (_putchar('-') == -1)
			return (-1);
		count++;
		num = 0U - (unsigned int)n;
	}
	else
		num = (unsigned int)n;

	result = print_unsigned(num);
	if (result == -1)
		return (-1);

	return (count + result);
}
