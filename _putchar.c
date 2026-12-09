#include "main.h"

/**
 * _putchar - Writes a character to stdout
 * @c: Character to print
 *
 * Return: Number of bytes written
 */
int _putchar(char c)
{
	return (write(1, &c, 1));
}
