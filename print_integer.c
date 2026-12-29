#include "main.h"

/**
 * print_unsigned - prints an unsigned integer
 * @n: number to print
 *
 * Return: number of characters printed, or -1 on failure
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
 * print_integer - prints a signed integer
 * @n: number to print
 *
 * Return: number of characters printed, or -1 on failure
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

		/* use unsigned arithmetic to avoid overflow with INT_MIN */
		num = 0U - (unsigned int)n;
	}
	else
		num = (unsigned int)n;

	result = print_unsigned(num);
	if (result == -1)
		return (-1);

	return (count + result);
}
