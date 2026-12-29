u#include "main.h"

/**
 * _putchar - prints a character to stdout
 * @c: character to print
 *
 * Return: 1 on success, -1 on failure
 */
int _putchar(char c)
{
	return (write(1, &c, 1));
}
