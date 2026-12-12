#pragma once
#include <stddef.h>
void terminal_initialize(void);
void terminal_writestring(const char *data);
void terminal_putchar(char c);
void terminal_setcolor(uint8_t color);
void terminal_clearscreen(void);
