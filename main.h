#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>
#include <stddef.h>
#include <unistd.h>

/**
 * struct specifier - matches specifiers with functions
 * @specifier: format character
 * @handler: function used to print the argument
 */
typedef struct specifier
{
	char specifier;
	int (*handler)(va_list *);
} specifier_t;

int _printf(const char *format, ...);
int _putchar(char c);
int print_char(va_list *args);
int print_string(va_list *args);
int print_percent(va_list *args);
int print_number(va_list *args);
int print_specifier(char specifier, va_list *args);
int print_unsigned(unsigned int n);
int print_integer(int n);

#endif
