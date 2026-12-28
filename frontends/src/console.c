#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "console.h"

void console_init(Console *console)
{
    console->length = 0;
    console->text[0] = '\0'; //NULL terminate console
}

void console_append(Console *console, const char *text, size_t length)
{
    size_t available = CONSOLE_CAPACITY - console->length - 1u;

    if (length > available) length = available;
    memcpy(&console->text[console->length], text, length);
    console->length += length;
    console->text[console->length] = '\0'; // NULL terminate console
}

void console_putc(Console *console, char character)
{
    console_append(console, &character, 1);
}

void console_printf(Console *console, const char *format, ...)
{
    char buffer[256];
    va_list arguments;
    int length;

    va_start(arguments, format);
    length = vsnprintf(buffer, sizeof buffer, format, arguments);
    va_end(arguments);

    if (length > 0)
    {
        size_t written = (size_t)length;
        if (written >= sizeof buffer) written = sizeof buffer - 1u;
        console_append(console, buffer, written);
    }
}

void console_truncate(Console *console, size_t length)
{
    if (length > console->length) return;

    console->length = length;
    console->text[length] = '\0';
}