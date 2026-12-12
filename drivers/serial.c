#include <stdint.h>
#include "io.h"
#include "serial.h"

#define COM1 0x3F8

void serialinit(void) {
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xC7);
    outb(COM1 + 4, 0x03);
}

void serialputchar(char c) {
    while ((inb(COM1 + 5) & 0x20) == 0) {
    }
    outb(COM1, (uint8_t)c);
}

void serialwritestring(const char *s) {
    int i = 0;
    while (s[i] != '\0') {
        if (s[i] == '\n') {
            serialputchar('\r');
        }
        serialputchar(s[i]);
        i++;
    }
}
