#ifndef CONSOLE_H
#define CONSOLE_H

#include <stddef.h>

#define CONSOLE_CAPACITY 4096u

typedef struct {
    char text[CONSOLE_CAPACITY];
    size_t length;
} Console;

void console_init(Console *console);
void console_append(Console *console, const char *text, size_t length);
void console_putc(Console *console, char character);
void console_printf(Console *console, const char *format, ...);
void console_truncate(Console *console, size_t length);

#endif